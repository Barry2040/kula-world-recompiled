"""Extract all files from a PS1 MODE2/2352 .bin into a folder (ISO9660, form-1 data only).
XA/STR files (form-2) are copied raw sector-by-sector with .raw2336 suffix."""
import sys, struct, os

def main(binpath, out):
    f = open(binpath, 'rb')
    def raw(n):
        f.seek(n * 2352); return f.read(2352)
    def sec(n):
        return raw(n)[24:24 + 2048]
    def walk(lba, size, rel):
        d = b''.join(sec(lba + i) for i in range((size + 2047) // 2048))
        i = 0
        while i < len(d):
            l = d[i]
            if l == 0:
                i = (i // 2048 + 1) * 2048; continue
            e = d[i:i + l]; i += l
            name = e[33:33 + e[32]]
            if name in (b'\x00', b'\x01'): continue
            name = name.decode().split(';')[0]
            elba, esize = struct.unpack('<I', e[2:6])[0], struct.unpack('<I', e[10:14])[0]
            p = os.path.join(out, rel, name)
            if e[25] & 2:
                os.makedirs(p, exist_ok=True); walk(elba, esize, os.path.join(rel, name)); continue
            # subheader submode bit 5 = form 2 (XA audio / video)
            form2 = raw(elba)[18] & 0x20
            with open(p + ('.raw2336' if form2 else ''), 'wb') as o:
                if form2:
                    for s in range((esize + 2047) // 2048): o.write(raw(elba + s)[16:])
                else:
                    o.write(b''.join(sec(elba + s) for s in range((esize + 2047) // 2048))[:esize])
            print(f'{elba:6d} {esize:10d} {"F2" if form2 else "  "} {os.path.join(rel, name)}')
    pvd = sec(16)
    if pvd[1:6] != b'CD001':
        raise ValueError('not ISO9660')
    r = pvd[156:190]
    os.makedirs(out, exist_ok=True)
    walk(struct.unpack('<I', r[2:6])[0], struct.unpack('<I', r[10:14])[0], '')

if __name__ == '__main__':
    main(sys.argv[1], sys.argv[2])
