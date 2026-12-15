"""Render the desert artwork of both launchers. Developer tool: needs numpy + Pillow.

    python tools/make_art.py

Everything is computed here (dunes, rocks, sandstone slab, ball); no game graphics are used.
Writes assets/scene.png, theme/kula.ico and theme/assets/img/*.
"""
import math
import os
import sys
from concurrent.futures import ProcessPoolExecutor

import numpy as np
from PIL import Image, ImageDraw, ImageFilter

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT)
from launcher_ui import PANEL, PAPER, SphereRenderer, write_ico  # noqa: E402

SUN = np.array([-0.62, 0.50, -0.60])
SUN /= np.linalg.norm(SUN)
SUN_COL, SKY_COL = np.array([1.0, 0.86, 0.66]) * 1.12, np.array([0.50, 0.60, 0.74]) * 0.62
SAND, SAND_DEEP = np.array([0.93, 0.72, 0.45]), np.array([0.86, 0.60, 0.34])
STRATA = np.array([[0.80, 0.47, 0.28], [0.90, 0.66, 0.42], [0.72, 0.38, 0.23], [0.86, 0.57, 0.35]])
FOG = np.array([0.95, 0.87, 0.74])

rng = np.random.default_rng(7)
LATTICE = rng.random((256, 256))


def smooth(a, b, x):
    t = np.clip((x - a) / (b - a), 0, 1)
    return t * t * (3 - 2 * t)


def noise(x, y):
    xi, yi = np.floor(x).astype(int), np.floor(y).astype(int)
    fx, fy = x - xi, y - yi
    fx, fy = fx * fx * (3 - 2 * fx), fy * fy * (3 - 2 * fy)
    g = lambda a, b: LATTICE[a & 255, b & 255]  # noqa: E731
    return ((g(xi, yi) * (1 - fx) + g(xi + 1, yi) * fx) * (1 - fy)
            + (g(xi, yi + 1) * (1 - fx) + g(xi + 1, yi + 1) * fx) * fy)


def fbm(x, y, octaves=4):
    return sum(noise(x * 2 ** i + 17 * i, y * 2 ** i + 9 * i) / 2 ** (i + 1) for i in range(octaves))


def dune(u):
    """Asymmetric ridge, 0..1: long windward slope, short slip face."""
    f = u - np.floor(u)
    return np.where(f < 0.72, smooth(0, 0.72, f), 1 - smooth(0.72, 1.0, f))


def ground(x, z):
    near = 0.16 * noise(x * 0.35, z * 0.35)
    grow = smooth(3, 26, z)
    d1 = dune((x * 0.55 + z) * 0.052 + 0.9 * noise(x * 0.06, z * 0.06))
    d2 = dune((z - x * 0.35) * 0.085 + 0.8 * noise(x * 0.09 + 5, z * 0.09))
    return near + grow * (2.5 * d1 + 0.8 * d2) - 0.35


def rocks(x, z, buttes):
    h = np.full_like(x, -9.0)
    for cx, cz, rad, top in buttes:
        ang = np.arctan2(z - cz, x - cx)
        r = np.hypot(x - cx, z - cz) + rad * 0.5 * (noise(ang * 2.2 + cx, x * 0.15) - 0.5)
        cliff = top * (1 - smooth(rad * 0.82, rad, r)) + 0.35 * top * (1 - smooth(rad * 0.8, rad * 1.7, r))
        h = np.maximum(h, cliff * 0.78 - 0.5)
    return h


class Scene:
    def __init__(self, w, h, horizon, focal, slab=None, radius=0.8, show_ball=True, buttes=(), ss=2):
        self.w, self.h, self.ss = w * ss, h * ss, ss
        self.horizon, self.focal, self.slab, self.radius = horizon, focal, slab, radius
        self.show_ball, self.buttes = show_ball, buttes
        self.cam = np.array([0.0, 1.55, -7.0])
        if slab is not None:  # corner rotation
            self.c, self.s = math.cos(0.62), math.sin(0.62)

    def slab_sdf(self, p):
        cx, cz, hx, hy, hz, y = self.slab
        dx, dz = p[..., 0] - cx, p[..., 2] - cz
        qx = np.abs(dx * self.c - dz * self.s) - hx
        qz = np.abs(dx * self.s + dz * self.c) - hz
        qy = np.abs(p[..., 1] - y) - hy
        rough = 0.05 * fbm(p[..., 0] * 3 + p[..., 1] * 4, p[..., 2] * 3 - p[..., 1] * 3) - 0.02
        r = 0.05
        out = np.sqrt(np.maximum(qx + r, 0) ** 2 + np.maximum(qy + r, 0) ** 2 + np.maximum(qz + r, 0) ** 2)
        return out + np.minimum(np.maximum(qx, np.maximum(qy, qz)) + r, 0) - r + rough

    def ball_center(self):
        cx, cz, _, hy, _, y = self.slab
        return np.array([cx, y + hy + self.radius - 0.02, cz])

    def sdf(self, p, ball):
        x, y, z = p[..., 0], p[..., 1], p[..., 2]
        g = ground(x, z)
        if self.slab is not None:  # sand drifted against the slab
            cx, cz, hx = self.slab[:3]
            g = g + 0.16 * np.exp(-((x - cx - 0.5) ** 2 + (z - cz) ** 2) / (hx * 1.5) ** 2)
        d, mat = (y - g) * 0.62, np.zeros(x.shape, int)
        if self.buttes:
            b = (y - rocks(x, z, self.buttes)) * 0.28
            mat, d = np.where(b < d, 1, mat), np.minimum(d, b)
        if self.slab is not None:
            b = self.slab_sdf(p)
            mat, d = np.where(b < d, 2, mat), np.minimum(d, b)
            if ball:
                b = np.linalg.norm(p - self.ball_center(), axis=-1) - self.radius
                mat, d = np.where(b < d, 3, mat), np.minimum(d, b)
        return d, mat

    def march(self, o, d, ball, steps, far, eps):
        n = len(d)
        t, done, mat = np.full(n, 0.02), np.zeros(n, bool), np.full(n, -1)
        near = np.full(n, 1.0)
        for _ in range(steps):
            idx = np.flatnonzero(~done & (t < far))
            if not len(idx):
                break
            dist, m = self.sdf(o[idx] + d[idx] * t[idx, None], ball)
            near[idx] = np.minimum(near[idx], 14 * np.maximum(dist, 0) / np.maximum(t[idx], 0.05))
            hit = dist < eps * np.maximum(1, t[idx])
            mat[idx[hit]], done[idx[hit]] = m[hit], True
            t[idx[~hit]] += np.maximum(dist[~hit], eps)
        return t, mat, near

    def normal(self, p, t):
        e = np.maximum(0.004, t * 0.0012)
        out = np.zeros_like(p)
        for k in range(3):
            q = np.zeros_like(p)
            q[:, k] = e
            out[:, k] = self.sdf(p + q, False)[0] - self.sdf(p - q, False)[0]
        return out / np.maximum(np.linalg.norm(out, axis=1, keepdims=True), 1e-9)

    def sky(self, d):
        up = np.clip(d[:, 1] / 0.62, 0, 1)[:, None] ** 0.62
        base = np.array([0.97, 0.88, 0.73]) * (1 - up) + np.array([0.36, 0.62, 0.80]) * up
        v = np.maximum(d[:, 1], 0.02)
        cloud = smooth(0.50, 0.78, fbm(d[:, 0] / v * 0.35 + 3, d[:, 2] / v * 1.5, 5)) * smooth(0.04, 0.2, d[:, 1])
        return base + (np.array([1.0, 0.97, 0.91]) - base) * (0.5 * cloud)[:, None]

    def band(self, rows):
        yy, xx = np.mgrid[rows[0]:rows[1], 0:self.w]
        d = np.stack([(xx - self.w / 2) / self.h, self.horizon - (yy + .5) / self.h,
                      np.full(xx.shape, self.focal)], -1).reshape(-1, 3).astype(float)
        d /= np.linalg.norm(d, axis=1, keepdims=True)
        o = np.broadcast_to(self.cam, d.shape)
        col = self.sky(d)
        t, mat, _ = self.march(o, d, False, 260, 150, 0.0009)
        hit = np.flatnonzero(mat >= 0)
        p, th, m = o[hit] + d[hit] * t[hit, None], t[hit], mat[hit]
        n = self.normal(p, th)
        # wind ripples: bump only, fading with distance
        fade = np.exp(-th / 13) * (m == 0)
        phase = (p[:, 2] * 1.0 + p[:, 0] * 0.35) * 21 + 7 * noise(p[:, 0] * 0.9, p[:, 2] * 0.9)
        n[:, 2] += 0.13 * fade * np.cos(phase)
        n[:, 0] += 0.05 * fade * np.cos(phase)
        n /= np.linalg.norm(n, axis=1, keepdims=True)

        tone = fbm(p[:, 0] * 0.4, p[:, 2] * 0.4)[:, None]
        albedo = SAND * tone + SAND_DEEP * (1 - tone)
        grain = 0.5 * fbm(p[:, 0] * 9 + p[:, 1] * 7, p[:, 2] * 9 - p[:, 1] * 5) + 0.5 * noise(p[:, 0] * 60 + p[:, 1] * 41, p[:, 2] * 60)
        layer = np.where(m == 1, p[:, 1] * 1.5, p[:, 1] * 11.0) + 0.9 * fbm(p[:, 0] * 0.9, p[:, 2] * 0.9)
        k = np.floor(layer).astype(int)
        blend = smooth(0.7, 1.0, layer - k)[:, None]
        rock = STRATA[k % 4] * (1 - blend) + STRATA[(k + 1) % 4] * blend
        rock = rock * (0.74 + 0.52 * grain[:, None])
        top = (smooth(0.6, 0.9, n[:, 1]) * 0.9)[:, None]  # sand dust on flat tops
        rock = rock * (1 - top) + np.array([0.95, 0.80, 0.58]) * (0.80 + 0.36 * grain[:, None]) * top
        albedo = np.where((m > 0)[:, None], rock, albedo)

        lit = np.clip(n @ SUN, 0, 1)
        start = p + n * np.maximum(0.012, th * 0.003)[:, None]
        _, smat, near = self.march(start, np.broadcast_to(SUN, start.shape), True, 90, 40, 0.002)
        # far rocks are too coarse a height field to shadow themselves cleanly: slope shading only
        shade = np.where(m == 1, 1, np.where(smat >= 0, 0, smooth(0, 1, near))) * lit
        ao = np.ones(len(p))
        if self.slab is not None:
            ball = self.ball_center() - p
            dist = np.linalg.norm(ball, axis=1)
            ao -= np.clip((n * ball).sum(1) / dist, 0, 1) * np.clip(self.radius / dist, 0, 1) ** 2 * 0.95
        light = SUN_COL * shade[:, None] + SKY_COL * ((0.55 + 0.45 * n[:, 1]) * ao)[:, None]
        light += np.array([0.20, 0.12, 0.06]) * (ao * np.clip(0.6 - 0.4 * n[:, 1], 0, 1))[:, None]  # sand bounce
        c = albedo * light
        fog = (1 - np.exp(-np.maximum(th - 9, 0) / 62))[:, None]
        col[hit] = c * (1 - fog) + FOG * fog

        return np.clip(col, 0, 1).reshape(-1, self.w, 3)

    def render(self):
        rows = [(y, min(y + 16, self.h)) for y in range(0, self.h, 16)]
        with ProcessPoolExecutor() as pool:
            img = np.concatenate(list(pool.map(self.band, rows)))
        img = Image.fromarray((img * 255 + 0.5).astype(np.uint8))
        img = img.resize((self.w // self.ss, self.h // self.ss), Image.LANCZOS)
        if self.slab is not None:
            x, y, r = self.ball_on_image()
            print(f'ball: center {x:.1f},{y:.1f} radius {r:.1f}')
            if self.show_ball:
                size = round(2 * r)
                ball = Image.frombytes('RGBA', (2 * size,) * 2, bytes(SphereRenderer(2 * size).frame(0.3)))
                ball = ball.resize((size, size), Image.LANCZOS)
                img.paste(ball, (round(x - r), round(y - r)), ball)
        return img

    def ball_on_image(self):
        v = self.ball_center() - self.cam
        w, h = self.w / self.ss, self.h / self.ss
        return (w / 2 + v[0] / v[2] * self.focal * h, (self.horizon - v[1] / v[2] * self.focal) * h,
                self.radius / v[2] * self.focal * h)


def paper_panel(img, box, radius):
    """Rounded panel with a soft shadow, drawn 4x and scaled down for clean corners."""
    mask = Image.new('L', (img.width * 4, img.height * 4))
    ImageDraw.Draw(mask).rounded_rectangle([v * 4 for v in box], radius * 4, fill=255)
    mask = mask.resize(img.size, Image.LANCZOS)
    blur = Image.new('L', img.size)
    blur.paste(mask, (0, 8))
    blur = blur.filter(ImageFilter.GaussianBlur(14)).point(lambda v: int(v * 0.35))
    img.paste((74, 40, 16), (0, 0), blur)
    img.paste(PAPER, (0, 0), mask)
    return img


def main():
    img_dir = os.path.join(ROOT, 'theme', 'assets', 'img')
    os.makedirs(img_dir, exist_ok=True)
    buttes = [(-19, 52, 7, 8.5), (-7, 70, 5, 6.5), (27, 60, 10, 10)]
    # own launcher: ball bottom left, the steps panel covers the right side
    scene = Scene(980, 600, 0.56, 1.25, slab=(-2.35, -0.2, 1.15, 0.26, 0.95, 0.02), radius=0.74,
          show_ball=False, buttes=buttes).render()
    paper_panel(scene, PANEL, 16).save(os.path.join(ROOT, 'assets', 'scene.png'), optimize=True)
    # game launcher: cover picture and the window backdrop
    Scene(1056, 744, 0.58, 1.35, slab=(0.0, -0.6, 1.3, 0.28, 1.05, 0.02), radius=0.95,
          buttes=[(-13, 52, 7, 9), (15, 64, 8, 8)]).render().save(
              os.path.join(img_dir, 'boxart.tga'), format='PNG')  # the engine wants this name, it reads any format
    backdrop = Scene(1600, 1200, 0.34, 1.0, buttes=[(-30, 62, 9, 9), (5, 80, 6, 7), (36, 66, 11, 11)]).render()
    # text sits on it directly: bleach it, the sky most
    haze = Image.linear_gradient('L').resize(backdrop.size).point(lambda v: 140 - v * 70 // 255)
    backdrop.paste(PAPER, (0, 0), haze)
    backdrop.save(os.path.join(img_dir, 'backdrop_game.png'), optimize=True)
    brand = Image.frombytes('RGBA', (192, 192), bytes(SphereRenderer(192).frame(0.3)))
    brand.resize((96, 96), Image.LANCZOS).save(os.path.join(img_dir, 'brand_game.tga'))
    write_ico(os.path.join(ROOT, 'theme', 'kula.ico'))


if __name__ == '__main__':
    main()
