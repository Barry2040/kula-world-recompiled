"""Launcher window (tkinter only, no extra packages).

The desert (assets/scene.png) comes from tools/make_art.py, the ball is rendered here; no game assets are used.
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
# daylight desert: sandstone paper, dark umber text, terracotta as the only accent
PAPER, RAISED, RAISED_HI, LINE = '#fbf3e4', '#efe2ca', '#e6d4b4', '#e4d4b8'
TEXT, MUTED, ACCENT, ACCENT_HI = '#33200f', '#75593c', '#b4441f', '#9a3717'
OK, WARN, ERR = '#2c7349', '#85560a', '#b3261e'
PANEL = (424, 32, 948, 568)  # drawn into scene.png, see tools/make_art.py
BALL_POS = (231, 397)        # where the slab in scene.png carries the ball
SPHERE_PALETTE = [(226, 92, 52), (255, 238, 204), (22, 150, 150), (247, 178, 62)]
SPHERE_SIZE = 164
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
                spec = 0.55 * max(0.0, 2 * ndl * z - lz) ** 28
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
                base = (255, 248, 232)
            out[ofs] = min(255, int(base[0] * (shade + 0.05) + spec * 240 + rim * 120))
            out[ofs + 1] = min(255, int(base[1] * shade + spec * 240 + rim * 84))
            out[ofs + 2] = min(255, int(base[2] * (shade - 0.05) + spec * 240 + rim * 48))
            out[ofs + 3] = int(255 * cov)
        return out


def rrect_rgba(w, h, r, fill, line=None, lw=1):
    """Anti-aliased rounded rectangle (tk's canvas polygons are jagged)."""
    rgb = lambda c: tuple(int(c[i:i + 2], 16) for i in (1, 3, 5))  # noqa: E731
    fill, line, out = rgb(fill), rgb(line or fill), bytearray(w * h * 4)
    for y in range(h):
        for x in range(w):
            qx, qy = abs(x + 0.5 - w / 2) - w / 2 + r, abs(y + 0.5 - h / 2) - h / 2 + r
            d = math.hypot(max(qx, 0), max(qy, 0)) + min(max(qx, qy), 0) - r
            edge = min(1.0, max(0.0, d + lw + 0.5))
            ofs = (y * w + x) * 4
            out[ofs:ofs + 3] = bytes(int(a + (b - a) * edge) for a, b in zip(fill, line))
            out[ofs + 3] = int(255 * min(1.0, max(0.0, 0.5 - d)))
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

def shorten(s, n):
    return s if len(s) <= n else s[:n - 1] + '…'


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
        root.configure(bg=PAPER)
        self.c = c = tk.Canvas(root, width=W, height=H, highlightthickness=0, bd=0, bg=PAPER)
        c.pack()

        self.q = queue.Queue()
        self.busy = False
        self.t = 0.0
        self.images = {}
        self.status = ('Bereit', MUTED)
        self.log_lines = []
        self.log_win = None
        self.focus = None  # keyboard focus (card index); shown only after Tab, like :focus-visible
        root.bind('<Tab>', lambda e: self._move_focus(1))
        root.bind('<Shift-Tab>', lambda e: self._move_focus(-1))
        for key in ('<Return>', '<space>'):
            root.bind(key, lambda e: self._activate())

        self.scene_img = tk.PhotoImage(file=os.path.join(L.RES_DIR, 'assets', 'scene.png'))
        c.create_image(0, 0, image=self.scene_img, anchor='nw')
        self._hero()
        self._cards()
        self._bottom_bar()
        root.iconphoto(True, photo(tk, 64, 64, SphereRenderer(64).frame(0.3)))
        self._tick()
        self._pump()

    def _shape(self, w, h, r, fill, line=None, lw=1):
        key = (w, h, r, fill, line, lw)
        if key not in self.images:
            self.images[key] = photo(self.tk, w, h, rrect_rgba(*key))
        return self.images[key]

    def _hero(self):
        c = self.c
        self.sphere = SphereRenderer(SPHERE_SIZE)
        self.frames = []
        self.frame_no = 0.0
        self.sphere_item = c.create_image(*BALL_POS, image='')
        c.create_text(40, 64, text='Kula World', anchor='w', fill=TEXT, font=('Bahnschrift SemiBold', 34))
        c.create_text(42, 104, text='Recompiled, PAL-Version SCES-01000', anchor='w', fill=TEXT, font=('Segoe UI', 11))

    def _cards(self):
        L, c = self.L, self.c
        self.cards = []
        specs = [
            ('Disc-Image', 'Die .cue deines eigenen Dumps', 'Auswählen', self.choose_image),
            ('Bauen', 'Übersetzt den Spielcode in eine Windows-exe', 'Bauen', lambda: self.task(L.step_build_native)),
            ('Spielen', 'Startet nativ, ohne Emulator', 'Spielen', lambda: self.task(L.step_play)),
        ]
        x1, x2 = PANEL[0] + 32, PANEL[2] - 32
        c.create_text(x1, 72, text='In drei Schritten zum Spiel', anchor='w', fill=TEXT,
                      font=('Segoe UI Semibold', 17))
        c.create_text(x1, 100, text='Ohne Spieldaten: alles entsteht aus deiner eigenen Disc',
                      anchor='w', fill=MUTED, font=('Segoe UI', 10))
        for i, (title, desc, label, cmd) in enumerate(specs):
            y1 = 128 + i * 112
            mid = y1 + 56
            c.create_line(x1, y1, x2, y1, fill=LINE)
            bx = x2 - 64
            card = {'badge': c.create_image(x1 + 16, mid),
                    'num': c.create_text(x1 + 16, mid, text=str(i + 1), fill=TEXT, font=('Segoe UI Semibold', 11)),
                    'title': c.create_text(x1 + 48, mid - 24, text=title, anchor='w', fill=TEXT,
                                           font=('Segoe UI Semibold', 13)),
                    'desc': c.create_text(x1 + 48, mid, text=desc, anchor='w', fill=MUTED, font=('Segoe UI', 10)),
                    'chip': c.create_text(x1 + 48, mid + 24, text='', anchor='w', fill=MUTED, font=('Segoe UI', 10)),
                    'ring': c.create_image(bx, mid, state='hidden', image=self._shape(136, 48, 12, PAPER, TEXT, 2)),
                    'btn': c.create_image(bx, mid),
                    'btn_text': c.create_text(bx, mid, text=label, font=('Segoe UI Semibold', 11)),
                    'cmd': cmd, 'enabled': False}
            for item in (card['btn'], card['btn_text']):
                c.tag_bind(item, '<Button-1>', lambda e, cd=card: self._click(cd))
                c.tag_bind(item, '<Enter>', lambda e, cd=card: self._hover(cd, True))
                c.tag_bind(item, '<Leave>', lambda e, cd=card: self._hover(cd, False))
            self.cards.append(card)

    def _bottom_bar(self):
        c = self.c
        x1, x2, y = PANEL[0] + 32, PANEL[2] - 32, 488
        c.create_line(x1, 464, x2, 464, fill=LINE)
        self.status_item = c.create_text(x1, y, text='', anchor='w', fill=MUTED, font=('Segoe UI', 10))
        # one segment per step; while something runs, a highlight walks over them
        seg = (x2 - x1 - 16) // 3
        self.bar = [c.create_image(x1 + i * (seg + 8), y + 20, anchor='nw') for i in range(3)]
        self.seg = seg
        link = c.create_text(x1, y + 48, text='Protokoll', anchor='w', fill=MUTED, font=('Segoe UI', 10, 'underline'))
        c.tag_bind(link, '<Button-1>', lambda e: self.show_log())
        c.tag_bind(link, '<Enter>', lambda e: (c.itemconfig(link, fill=TEXT), c.config(cursor='hand2')))
        c.tag_bind(link, '<Leave>', lambda e: (c.itemconfig(link, fill=MUTED), c.config(cursor='')))
        c.create_text(x2, y + 48, text='Tab wählt, Enter startet', anchor='e', fill=MUTED, font=('Segoe UI', 10))

    # ----- interaction
    def _hover(self, card, on):
        card['hover'] = on
        self._paint_button(card)
        self.c.config(cursor='hand2' if on and card['enabled'] and not self.busy else '')

    def _paint_button(self, card):
        active, hover = card['enabled'] and not self.busy, card.get('hover')
        if active and card.get('primary'):
            fill, line, text = ACCENT_HI if hover else ACCENT, None, '#ffffff'
        elif active:
            fill, line, text = RAISED_HI if hover else RAISED, '#d9c5a2', TEXT
        else:
            fill, line, text = PAPER, LINE, '#9c8465'
        self.c.itemconfig(card['btn'], image=self._shape(128, 40, 8, fill, line))
        self.c.itemconfig(card['btn_text'], fill=text)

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
                self.status = ('Fertig', OK)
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
        w.configure(bg=PAPER)
        txt = tk.Text(w, bg=PAPER, fg=TEXT, insertbackground=TEXT, relief='flat',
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
            (True, have_disc, 'erkannt' if have_disc else 'noch kein Image',
             shorten(os.path.basename(image), 32) if have_disc else ''),
            (have_disc, have_exe, 'native exe gebaut' if have_exe else
             ('bereit' if have_disc else 'erst Disc-Image wählen'), ''),
            (have_exe, False, 'bereit' if have_exe else 'erst bauen', ''),
        ]
        # only the next step to take gets the accent; the others stay quiet
        primary = next((i for i, st in enumerate(states) if st[0] and not st[1]), len(states) - 1)
        for i, (card, (enabled, done, chip, extra)) in enumerate(zip(self.cards, states)):
            card['enabled'] = enabled
            card['primary'] = i == primary
            self._paint_button(card)
            c.itemconfig(card['ring'], state='normal' if i == self.focus else 'hidden')
            c.itemconfig(card['badge'], image=self._shape(32, 32, 16, OK if done else RAISED, None if done else '#d9c5a2'))
            c.itemconfig(card['num'], text='✓' if done else str(i + 1), fill='#ffffff' if done else TEXT)
            c.itemconfig(card['chip'], text=chip + (f' · {extra}' if extra else ''),
                         fill=OK if done else MUTED)
            lit = int(self.t * 2.5) % 3 == i if self.busy else done
            c.itemconfig(self.bar[i], image=self._shape(self.seg, 6, 3, ACCENT if lit else RAISED_HI))
        c.itemconfig(self.status_item, text=shorten(self.status[0], 66), fill=self.status[1])

    def _tick(self):
        self.t += 0.033
        # sphere frames are rendered lazily, one per tick, so the window shows up at once
        if len(self.frames) < SPHERE_FRAMES:
            self.frames.append(photo(self.tk, SPHERE_SIZE, SPHERE_SIZE,
                                     self.sphere.frame(0.3 + len(self.frames) * math.pi / SPHERE_FRAMES)))
        if self.busy:  # the ball rolls only while the launcher is working
            self.frame_no += 0.4
        self.c.itemconfig(self.sphere_item, image=self.frames[int(self.frame_no) % len(self.frames)])
        self.root.after(33, self._tick)

    def run(self):
        self.root.mainloop()


def run(launcher_module):
    LauncherUI(launcher_module).run()
