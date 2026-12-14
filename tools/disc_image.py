"""PS1 MODE2/2352 disc image helpers: locate a file in the ISO9660 tree and overwrite it
in place with correct Mode 2 Form 1 EDC/ECC, so emulators accept the patched image."""
import struct

SECTOR = 2352
DATA_OFS = 24  # sync(12) + header(4) + subheader(8)

# --- EDC/ECC tables (CD-ROM, as in ECMA-130) ---
_ECC_F = [0] * 256
_ECC_B = [0] * 256
_EDC = [0] * 256
for _i in range(256):
    _j = ((_i << 1) ^ (0x11D if _i & 0x80 else 0)) & 0xFF
    _ECC_F[_i] = _j
    _ECC_B[_i ^ _j] = _i
    _e = _i
    for _ in range(8):
        _e = (_e >> 1) ^ (0xD8018001 if _e & 1 else 0)
    _EDC[_i] = _e


def _edc(data):
    e = 0
    for b in data:
        e = (e >> 8) ^ _EDC[(e ^ b) & 0xFF]
    return e


def _ecc_block(sec, major_count, minor_count, major_mult, minor_inc, dest):
    size = major_count * minor_count
    for major in range(major_count):
        index = (major >> 1) * major_mult + (major & 1)
        a = b = 0
        for _ in range(minor_count):
            t = sec[0xC + index]
            index += minor_inc
            if index >= size:
                index -= size
            a ^= t
            b ^= t
            a = _ECC_F[a]
        a = _ECC_B[_ECC_F[a] ^ b]
        sec[dest + major] = a
        sec[dest + major + major_count] = a ^ b


def fix_form1(sec):
    """Recompute EDC + ECC of a Mode 2 Form 1 sector (bytearray of 2352) in place."""
    sec[0x818:0x81C] = struct.pack('<I', _edc(sec[0x10:0x818]))
    addr = bytes(sec[12:16])
    sec[12:16] = b'\0\0\0\0'  # mode 2: header is excluded from ECC
    _ecc_block(sec, 86, 24, 2, 86, 0x81C)
    _ecc_block(sec, 52, 43, 86, 88, 0x8C8)
    sec[12:16] = addr


def find_file(f, path):
    """Return (lba, size) of an ISO9660 file, path like 'SCES_010.00' or 'XA/MUSIC_0.XA'."""
    def sec(n):
        f.seek(n * SECTOR + DATA_OFS)
        return f.read(2048)

    pvd = sec(16)
    if pvd[1:6] != b'CD001':
        raise ValueError('kein ISO9660-Dateisystem (MODE2/2352 erwartet)')
    rec = pvd[156:190]
    lba, size = struct.unpack('<I', rec[2:6])[0], struct.unpack('<I', rec[10:14])[0]
    parts = path.upper().split('/')
    for depth, part in enumerate(parts):
        d = b''.join(sec(lba + i) for i in range((size + 2047) // 2048))
        i, found = 0, None
        while i < len(d):
            n = d[i]
            if n == 0:
                i = (i // 2048 + 1) * 2048
                continue
            e = d[i:i + n]
            i += n
            name = e[33:33 + e[32]].decode('ascii', 'replace').split(';')[0]
            if name == part:
                found = (struct.unpack('<I', e[2:6])[0], struct.unpack('<I', e[10:14])[0])
                break
        if not found:
            raise FileNotFoundError(path)
        lba, size = found
    return lba, size


def patch_file(image_path, path, new_data):
    """Overwrite an existing file on the image (same or smaller sector count)."""
    with open(image_path, 'r+b') as f:
        lba, size = find_file(f, path)
        if (len(new_data) + 2047) // 2048 > (size + 2047) // 2048:
            raise ValueError(f'{path}: neue Datei ({len(new_data)} B) passt nicht in {size} B auf der Disc')
        # shortcut: the ISO directory size field is not updated, fine while the size is unchanged
        data = new_data.ljust(((size + 2047) // 2048) * 2048, b'\0')
        for s in range(len(data) // 2048):
            f.seek((lba + s) * SECTOR)
            sec = bytearray(f.read(SECTOR))
            sec[DATA_OFS:DATA_OFS + 2048] = data[s * 2048:(s + 1) * 2048]
            fix_form1(sec)
            f.seek((lba + s) * SECTOR)
            f.write(sec)


def read_file(image_path, path):
    with open(image_path, 'rb') as f:
        lba, size = find_file(f, path)
        out = bytearray()
        for s in range((size + 2047) // 2048):
            f.seek((lba + s) * SECTOR + DATA_OFS)
            out += f.read(2048)
        return bytes(out[:size])


if __name__ == '__main__':
    # self-check: recomputed EDC/ECC must equal what the original image stores
    import sys
    with open(sys.argv[1], 'rb') as f:
        lba, _ = find_file(f, 'SCES_010.00')
        for n in (16, lba, lba + 1):
            f.seek(n * SECTOR)
            orig = f.read(SECTOR)
            sec = bytearray(orig)
            sec[0x818:SECTOR] = bytes(SECTOR - 0x818)
            fix_form1(sec)
            assert sec == bytearray(orig), f'EDC/ECC mismatch in sector {n}'
    print('EDC/ECC self-check OK')
