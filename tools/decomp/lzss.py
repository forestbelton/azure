import struct
def decomp(src, limit=1<<22):
    """Faithful port of func_8004068C (csrc/unk_12DEC.c:876)."""
    i = 0; out = bytearray(); c = 0; n = 1
    def bit():
        nonlocal c, n, i
        n -= 1
        if n == 0:
            if i >= len(src): raise EOFError
            c = src[i]; i += 1; n = 8
        b = c & 1; c >>= 1
        return b
    while True:
        if len(out) > limit: raise OverflowError
        if bit() == 0:
            if i >= len(src): raise EOFError
            out.append(src[i]); i += 1
            continue
        if bit() == 0:                          # long form
            if i + 1 >= len(src): raise EOFError
            off = (src[i] << 8) | src[i+1]
            if off == 0: break                  # end marker
            ln = off & 0xF; i += 2
            if ln != 0: ln += 2
            else:
                if i >= len(src): raise EOFError
                ln = src[i] + 1; i += 1
            off >>= 4
        else:                                   # short form
            ln = bit() << 1
            ln += 2 + bit()
            if i >= len(src): raise EOFError
            off = src[i]; i += 1
            if off == 0: off = 0x100
        if off > len(out): raise ValueError('offset past output start')
        p = len(out) - off
        for _ in range(ln):
            out.append(out[p]); p += 1
    return bytes(out)

JR = 0x03E00008
def classify(b):
    n = len(b)//4
    if n < 32: return None
    w = struct.unpack('<%dI' % n, b[:n*4])
    pro = {i: 0x10000-(x & 0xFFFF) for i, x in enumerate(w)
           if (x >> 16) == 0x27BD and (x & 0xFFFF) >= 0x8000}
    paired = 0
    for i, sz in pro.items():
        for j in range(i+1, min(i+4000, n-1)):
            x = w[j]
            if (x >> 16) == 0x27BD and (x & 0xFFFF) == sz and w[j+1] == JR:
                paired += 1; break
            if (x >> 16) == 0x27BD and (x & 0xFFFF) < 0x8000 and w[j+1] == JR:
                break
    bt = bi = 0
    for i, x in enumerate(w):
        if (x >> 26) in (1,4,5,6,7):
            o = x & 0xFFFF
            if o >= 0x8000: o -= 0x10000
            t = i+1+o; bt += 1
            if 0 <= t < n: bi += 1
    jr = sum(1 for x in w if x == JR)
    return (len(b), jr, len(pro), paired,
            100.0*paired/len(pro) if pro else 0.0,
            100.0*bi/bt if bt else 0.0)


# ---------------------------------------------------------------------------
# CLI: extract a decompressed object from a container.
#
#   uv run python tools/decomp/lzss.py data/dungeon/dungeon.bin 0x4a3014 0x4a7014
#
# Concatenates the decompressed output of each stream offset in order and
# writes it to stdout as raw bytes (redirect it), printing a classification
# line to stderr. The 0x80016000 object is the two offsets above, in that
# order: 30096 + 30096 = 60192 bytes, 431 `jr $ra`, 99.4% frame-paired,
# 96.6% branch closure.
# ---------------------------------------------------------------------------
if __name__ == '__main__':
    import sys
    if len(sys.argv) < 3:
        sys.stderr.write(__doc__ or '')
        sys.stderr.write('usage: lzss.py <container> <stream-offset> [more...]\n')
        raise SystemExit(2)
    blob = open(sys.argv[1], 'rb').read()
    out = b''
    for a in sys.argv[2:]:
        off = int(a, 0)
        piece = decomp(blob[off:])
        sys.stderr.write('  0x%07X -> %d bytes\n' % (off, len(piece)))
        out += piece
    c = classify(out)
    if c:
        sys.stderr.write('  TOTAL %d bytes  jr=%d  prologues=%d  paired=%d (%.1f%%)'
                         '  branch-closure=%.1f%%\n' % c)
    sys.stdout.buffer.write(out)
