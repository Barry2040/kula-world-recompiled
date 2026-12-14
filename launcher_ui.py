"""Animated launcher window (tkinter only, no extra packages).

All artwork is generated here at runtime (sphere, floating platform); no game assets are used.
The workflow logic lives in launcher.py; this module only draws and calls it.
"""
import base64
import contextlib
import math
import os
import queue
import struct
import threading
import zlib

W, H = 980, 600
BG_TOP, BG_BOTTOM = (12, 16, 40), (18, 22, 52)
CARD, CARD_HI, CARD_LINE = '#161d3b', '#1d2650', '#2b3768'
TEXT, MUTED, ACCENT, OK, WARN, ERR = '#f2f4ff', '#8f9bc8', '#2ad0bd', '#5cc98e', '#e8b05a', '#ef7a72'
BTN_IDLE, BTN_IDLE_TEXT = '#242d58', '#c9d0f0'
SPHERE_PALETTE = [(255, 110, 96), (255, 236, 200), (40, 200, 188), (96, 92, 226)]
SPHERE_SIZE = 168
SPHERE_FRAMES = 32


# ---------------------------------------------------------------- image helpers

def png_bytes(w, h, rgba):
    raw = b''.join(b'\0' + bytes(rgba[y * w * 4:(y + 1) * w * 4]) for y in range(h))

    def chunk(tag, data):
        return struct.pack('>I', len(data)) + tag + data + struct.pack('>I', zlib.crc32(tag + data) & 0xFFFFFFFF)

    return (b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 6, 0, 0, 0))
            + chunk(b'IDAT', zlib.compress(raw, 6)) + chunk(b'IEND', b''))


def photo(tk, w, h, rgba):
    return tk.PhotoImage(data=base64.b64encode(png_bytes(w, h, rgba)))


class SphereRenderer:
    """Glossy striped sphere; geometry is precomputed once, each frame only re-colours."""

    def __init__(self, size):
        self.size = size
        r = size / 2 - 1
        c = (size - 1) / 2
        lx, ly, lz = -0.45, -0.62, 0.64
        n = math.sqrt(lx * lx + ly * ly + lz * lz)
        lx, ly, lz = lx / n, ly / n, lz / n
        tilt = math.radians(-22)
        ct, st = math.cos(tilt), math.sin(tilt)
        self.pix = []
        for py in range(size):
            y = (py - c) / r
            for px in range(size):
                x = (px - c) / r
                d2 = x * x + y * y
                d = math.sqrt(d2)
                cov = min(1.0, max(0.0, (1 - d) * r + 0.5))
                if cov <= 0:
                    continue
                z = math.sqrt(max(0.0, 1 - min(d2, 1.0)))
                tx, ty = x * ct - y * st, x * st + y * ct
                ndl = x * lx + y * ly + z * lz
                shade = 0.34 + 0.74 * max(0.0, ndl)
                spec = max(0.0, 2 * ndl * z - lz) ** 28
                rim = (1 - z) ** 3 * 0.55
                lon0 = math.atan2(tx, max(z, 1e-6))
                self.pix.append(((py * size + px) * 4, cov, ty, lon0, shade, spec, rim))

    def frame(self, phase):
        out = bytearray(self.size * self.size * 4)
        pal = SPHERE_PALETTE
        for ofs, cov, lat, lon0, shade, spec, rim in self.pix:
            v = lat * 2.4 + 0.42 * math.sin(2 * (lon0 + phase))
            f = v % 1.0
            base = pal[int(math.floor(v)) % 4]
            if f < 0.05 or f > 0.95:  # thin bright seam between bands
                base = (250, 250, 255)
            out[ofs] = min(255, int(base[0] * shade + spec * 240 + rim * 60))
            out[ofs + 1] = min(255, int(base[1] * shade + spec * 240 + rim * 200))
            out[ofs + 2] = min(255, int(base[2] * shade + spec * 240 + rim * 255))
            out[ofs + 3] = int(255 * cov)
        return out


def shadow(w, h):
    out = bytearray(w * h * 4)
    cx, cy = (w - 1) / 2, (h - 1) / 2
    for y in range(h):
        for x in range(w):
            d = math.hypot((x - cx) / cx, (y - cy) / cy)
            a = max(0.0, 1 - d) ** 1.6 * 0.55
            out[(y * w + x) * 4 + 3] = int(255 * a)
    return out


def write_ico(path, sizes=(16, 32, 48, 64, 128, 256)):
    """ICO with embedded PNGs of the sphere (used as the exe icon)."""
    images = []
    for s in sizes:
        images.append(png_bytes(s, s, SphereRenderer(s).frame(0.3)))
    header = struct.pack('<HHH', 0, 1, len(images))
    offset = 6 + 16 * len(images)
    entries = b''
    for s, data in zip(sizes, images):
        entries += struct.pack('<BBBBHHII', s % 256, s % 256, 0, 0, 1, 32, len(data), offset)
        offset += len(data)
    with open(path, 'wb') as f:
        f.write(header + entries + b''.join(images))


# ---------------------------------------------------------------- canvas helpers

def rrect(c, x1, y1, x2, y2, r, **kw):
    pts = [x1 + r, y1, x2 - r, y1, x2, y1, x2, y1 + r, x2, y2 - r, x2, y2,
           x2 - r, y2, x1 + r, y2, x1, y2, x1, y2 - r, x1, y1 + r, x1, y1]
    return c.create_polygon(pts, smooth=True, **kw)


def mix(a, b, t):
    return '#%02x%02x%02x' % tuple(int(a[i] + (b[i] - a[i]) * t) for i in range(3))


class LogWriter:
    """print() from extract_iso -> launcher log (windowed exe has no stdout)."""

    def __init__(self, log):
        self.log = log

    def write(self, s):
        if s.strip():
            self.log(s.rstrip())

    def flush(self):
        pass


# ---------------------------------------------------------------- the window

class LauncherUI:
    def __init__(self, L):
        import tkinter as tk
        from tkinter import filedialog, messagebox
        self.L, self.tk, self.filedialog, self.messagebox = L, tk, filedialog, messagebox
        self.root = root = tk.Tk()
        root.title('Kula World Recompiled')
        root.resizable(False, False)
        sw, sh = root.winfo_screenwidth(), root.winfo_screenheight()
        root.geometry(f'{W}x{H}+{(sw - W) // 2}+{max(0, (sh - H) // 2 - 30)}')
        root.configure(bg='#0a0e26')
        self.c = c = tk.Canvas(root, width=W, height=H, highlightthickness=0, bd=0, bg='#0a0e26')
        c.pack()

        self.q = queue.Queue()
        self.busy = False
        self.t = 0.0
        self.status = ('Bereit', MUTED)
        self.log_lines = []
        self.log_win = None
        self.focus = None  # keyboard focus (card index); shown only after Tab, like :focus-visible
        root.bind('<Tab>', lambda e: self._move_focus(1))
        root.bind('<Shift-Tab>', lambda e: self._move_focus(-1))
        for key in ('<Return>', '<space>'):
            root.bind(key, lambda e: self._activate())

        self._background()
        self._hero()
        self._cards()
        self._bottom_bar()
        root.iconphoto(True, photo(tk, 64, 64, SphereRenderer(64).frame(0.3)))
        self._tick()
        self._pump()

    # ----- static scenery
    def _background(self):
        c = self.c
        for i in range(0, H, 3):
            c.create_rectangle(0, i, W, i + 3, outline='', fill=mix(BG_TOP, BG_BOTTOM, i / H))

    def _hero(self):
        c = self.c
        cx, top = 215, 360
        tw, th = 54, 27  # iso tile half-size
        self.platform = []
        for gy in range(3):
            for gx in range(3):
                x = cx + (gx - gy) * tw
                y = top + (gx + gy - 2) * th
                top_pts = [x, y - th, x + tw, y, x, y + th, x - tw, y]
                checker = (gx + gy) % 2
                c.create_polygon(x - tw, y, x, y + th, x, y + th + 16, x - tw, y + 16,
                                 fill='#1a2a5c' if checker else '#162250', outline='#0d1433')
                c.create_polygon(x, y + th, x + tw, y, x + tw, y + 16, x, y + th + 16,
                                 fill='#12204a' if checker else '#0f1a3e', outline='#0d1433')
                c.create_polygon(top_pts, fill='#2a3f86' if checker else '#24357a', outline='#4a62b8', width=1)
        self.shadow_img = photo(self.tk, 150, 46, shadow(150, 46))
        self.shadow_item = c.create_image(cx, top - 2, image=self.shadow_img)
        self.sphere = SphereRenderer(SPHERE_SIZE)
        self.frames = []
        self.sphere_item = c.create_image(cx, 264, image='')
        c.create_text(215, 472, text='KULA WORLD', fill=TEXT, font=('Bahnschrift SemiBold', 30))
        c.create_text(215, 504, text='Recompiled', fill=ACCENT, font=('Bahnschrift', 13))
        c.create_text(215, 532, text='PAL · SCES-01000 · dein eigenes Disc-Image', fill=MUTED, font=('Segoe UI', 9))

    def _cards(self):
        L = self.L
        self.cards = []
        specs = [
            ('Disc-Image', 'Die .cue deines eigenen Dumps', 'Auswählen', self.choose_image),
            ('Bauen', 'Übersetzt den Spielcode in eine Windows-exe', 'Bauen', lambda: self.task(L.step_build_native)),
            ('Spielen', 'Startet nativ, ohne Emulator', 'Spielen', lambda: self.task(L.step_play)),
        ]
        x1, x2 = 430, W - 40
        c = self.c
        c.create_text(x1, 56, text='In drei Schritten zum Spiel', anchor='w', fill=TEXT,
                      font=('Segoe UI Semibold', 17))
        c.create_text(x1, 84, text='Keine Spieldaten dabei: alles entsteht aus deiner eigenen Disc',
                      anchor='w', fill=MUTED, font=('Segoe UI', 10))
        for i, (title, desc, label, cmd) in enumerate(specs):
            y1 = 120 + i * 120
            y2 = y1 + 104
            card = {'bg': rrect(c, x1, y1, x2, y2, 16, fill=CARD, outline=CARD_LINE, width=1),
                    'badge': c.create_oval(x1 + 22, y1 + 30, x1 + 66, y1 + 74, fill='#222c58', outline=CARD_LINE),
                    'num': c.create_text(x1 + 44, y1 + 52, text=str(i + 1), fill=TEXT, font=('Bahnschrift SemiBold', 16)),
                    'title': c.create_text(x1 + 86, y1 + 36, text=title, anchor='w', fill=TEXT,
                                           font=('Segoe UI Semibold', 14)),
                    'desc': c.create_text(x1 + 86, y1 + 62, text=desc, anchor='w', fill=MUTED,
                                          font=('Segoe UI', 10), width=300),
                    'chip': c.create_text(x1 + 86, y1 + 84, text='', anchor='w', fill=MUTED, font=('Segoe UI', 9)),
                    'cmd': cmd, 'enabled': False}
            bx2, bx1 = x2 - 22, x2 - 152
            card['btn'] = rrect(c, bx1, y1 + 32, bx2, y1 + 72, 10, fill=ACCENT, outline='')
            card['btn_text'] = c.create_text((bx1 + bx2) / 2, y1 + 52, text=label, fill='#06221f',
                                             font=('Segoe UI Semibold', 11))
            for item in (card['btn'], card['btn_text']):
                c.tag_bind(item, '<Button-1>', lambda e, cd=card: self._click(cd))
                c.tag_bind(item, '<Enter>', lambda e, cd=card: self._hover(cd, True))
                c.tag_bind(item, '<Leave>', lambda e, cd=card: self._hover(cd, False))
            self.cards.append(card)

    def _bottom_bar(self):
        c = self.c
        x1, x2, y = 430, W - 40, 504
        self.status_item = c.create_text(x1, y, text='', anchor='w', fill=MUTED, font=('Segoe UI', 10), width=x2 - x1)
        rrect(c, x1, y + 20, x2, y + 30, 5, fill='#161d3b', outline='')
        self.bar = rrect(c, x1, y + 20, x1, y + 30, 5, fill=ACCENT, outline='')
        self.bar_span = (x1, x2, y + 20, y + 30)
        self.links = {}
        for i, (text, cmd) in enumerate((('Protokoll', self.show_log),)):
            item = c.create_text(x1 + i * 110, y + 56, text=text, anchor='w', fill=MUTED,
                                 font=('Segoe UI', 10, 'underline'))
            c.tag_bind(item, '<Button-1>', lambda e, f=cmd: f())
            c.tag_bind(item, '<Enter>', lambda e, it=item: (c.itemconfig(it, fill=TEXT), c.config(cursor='hand2')))
            c.tag_bind(item, '<Leave>', lambda e, it=item: (c.itemconfig(it, fill=MUTED), c.config(cursor='')))
        c.create_text(x2, y + 56, text='Tab wählt, Enter startet', anchor='e', fill=MUTED, font=('Segoe UI', 9))

    # ----- interaction
    def _hover(self, card, on):
        card['hover'] = on
        if card['enabled'] and not self.busy:
            fill = ('#5fe3d3' if on else ACCENT) if card.get('primary') else ('#2e3866' if on else BTN_IDLE)
            self.c.itemconfig(card['btn'], fill=fill)
            self.c.itemconfig(card['bg'], fill=CARD_HI if on else CARD)
            self.c.config(cursor='hand2' if on else '')
        else:
            self.c.config(cursor='')

    def _move_focus(self, step):
        usable = [i for i, cd in enumerate(self.cards) if cd['enabled']]
        if usable:
            cur = usable.index(self.focus) if self.focus in usable else (-1 if step > 0 else 0)
            self.focus = usable[(cur + step) % len(usable)]
        return 'break'

    def _activate(self):
        idx = self.focus if self.focus is not None else next(
            (i for i, cd in enumerate(self.cards) if cd.get('primary')), None)
        if idx is not None:
            self._click(self.cards[idx])

    def _click(self, card):
        if card['enabled'] and not self.busy:
            card['cmd']()

    def log(self, msg):
        self.q.put(msg)

    def task(self, fn):
        if self.busy:
            return
        self.busy = True
        self.status = ('Läuft …', TEXT)

        def worker():
            try:
                with contextlib.redirect_stdout(LogWriter(self.log)):
                    fn(self.log)
                self.status = ('Fertig ✓', OK)
            except self.L.LauncherError as e:
                msg = str(e)  # e is unbound once the except block ends; the dialog runs later
                self.log('FEHLER: ' + msg)
                self.status = (msg.split('\n')[0], ERR)
                self.root.after(0, lambda: self.messagebox.showerror('Kula World Launcher', msg))
            except Exception as e:  # unexpected: show instead of dying silently
                msg = f'{type(e).__name__}: {e}'
                self.log('FEHLER: ' + msg)
                self.status = (msg, ERR)
                self.root.after(0, lambda: self.messagebox.showerror('Kula World Launcher', msg))
            finally:
                self.busy = False

        threading.Thread(target=worker, daemon=True).start()

    def choose_image(self):
        p = self.filedialog.askopenfilename(title='Eigenes Kula-World-Disc-Image wählen',
                                            filetypes=[('Cue-Datei', '*.cue'), ('Alle Dateien', '*.*')])
        if p:
            self.task(lambda lg: self.L.step_select_image(p, lg))

    def show_log(self):
        tk = self.tk
        if self.log_win and self.log_win.winfo_exists():
            self.log_win.lift()
            return
        w = self.log_win = tk.Toplevel(self.root)
        w.title('Protokoll')
        w.geometry('820x420')
        w.configure(bg='#0a0e26')
        txt = tk.Text(w, bg='#0d1230', fg='#cdd5ff', insertbackground=TEXT, relief='flat',
                      font=('Consolas', 9), padx=10, pady=8, wrap='none')
        sb = tk.Scrollbar(w, command=txt.yview)
        txt.config(yscrollcommand=sb.set)
        sb.pack(side='right', fill='y')
        txt.pack(fill='both', expand=True)
        txt.insert('end', '\n'.join(self.log_lines) + '\n')
        txt.see('end')
        w.txt = txt

    # ----- loops
    def _pump(self):
        while not self.q.empty():
            line = self.q.get()
            self.log_lines = (self.log_lines + [line])[-3000:]
            if self.busy and line and not line.startswith(('>', ' ', 'FEHLER')) and len(line) < 140:
                self.status = (line, TEXT)
            if self.log_win and self.log_win.winfo_exists():
                self.log_win.txt.insert('end', line + '\n')
                self.log_win.txt.see('end')
        self._refresh()
        self.root.after(120, self._pump)

    def _refresh(self):
        L, c = self.L, self.c
        image = L.verified_image()
        have_disc = bool(image)
        have_exe = os.path.isfile(L.native_exe())
        states = [
            (True, have_disc, 'Kula World (Europe) erkannt' if have_disc else 'noch kein Image',
             os.path.basename(image) if have_disc else ''),
            (have_disc, have_exe, 'native exe gebaut' if have_exe else
             ('bereit' if have_disc else 'erst Disc-Image wählen'), ''),
            (have_exe, False, 'bereit' if have_exe else 'erst bauen', ''),
        ]
        # only the next step to take gets the accent; the others stay quiet
        primary = next((i for i, st in enumerate(states) if st[0] and not st[1]), len(states) - 1)
        for i, (card, (enabled, done, chip, extra)) in enumerate(zip(self.cards, states)):
            card['enabled'] = enabled
            card['primary'] = i == primary
            active = enabled and not self.busy
            if not active:
                btn, txt = '#1c2448', '#4f5885'
            elif card['primary']:
                btn, txt = ACCENT, '#06221f'
            else:
                btn, txt = BTN_IDLE, BTN_IDLE_TEXT
            if not (active and card.get('hover')):  # _hover owns the colour while the pointer is on it
                c.itemconfig(card['btn'], fill=btn)
            c.itemconfig(card['btn_text'], fill=txt)
            c.itemconfig(card['btn'], outline=TEXT if i == self.focus else '', width=2)
            c.itemconfig(card['badge'], fill='#123d3a' if done else '#222c58', outline=OK if done else CARD_LINE)
            c.itemconfig(card['num'], text='✓' if done else str(self.cards.index(card) + 1),
                         fill=OK if done else TEXT)
            c.itemconfig(card['chip'], text=chip + (f'  ·  {extra}' if extra else ''),
                         fill=OK if done else (WARN if 'fehlt' in chip else MUTED))
        c.itemconfig(self.status_item, text=self.status[0], fill=self.status[1])

    def _tick(self):
        c = self.c
        self.t += 0.033
        # sphere frames are rendered lazily, one per tick, so the window shows up at once
        if len(self.frames) < SPHERE_FRAMES:
            self.frames.append(photo(self.tk, SPHERE_SIZE, SPHERE_SIZE,
                                     self.sphere.frame(len(self.frames) * math.pi / SPHERE_FRAMES)))
        idx = int(self.t * 12) % len(self.frames)
        c.itemconfig(self.sphere_item, image=self.frames[idx])
        x1, x2, y1, y2 = self.bar_span
        if self.busy:
            seg = (x2 - x1) * 0.28
            p = (self.t * 0.6) % 1.0
            a = x1 + (x2 - x1 + seg) * p - seg
            c.coords(self.bar, *self._bar_pts(max(x1, a), min(x2, a + seg), y1, y2))
        else:
            done = sum(1 for cd in self.cards if c.itemcget(cd['num'], 'text') == '✓')
            c.coords(self.bar, *self._bar_pts(x1, x1 + (x2 - x1) * done / 3, y1, y2))
        self.root.after(33, self._tick)

    @staticmethod
    def _bar_pts(a, b, y1, y2):
        b = max(b, a + 0.1)
        r = min(5, (b - a) / 2)
        return [a + r, y1, b - r, y1, b, y1, b, y1 + r, b, y2 - r, b, y2,
                b - r, y2, a + r, y2, a, y2, a, y2 - r, a, y1 + r, a, y1]

    def run(self):
        self.root.mainloop()


def run(launcher_module):
    LauncherUI(launcher_module).run()


if __name__ == '__main__':
    import sys
    if len(sys.argv) == 3 and sys.argv[1] == '--ico':
        write_ico(sys.argv[2])
