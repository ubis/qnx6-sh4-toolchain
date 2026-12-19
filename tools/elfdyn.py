#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Print the dynamic linking of an SH4 ELF from its program headers: type, flags, segments, dynamic
tags, imports and exports. load() is shared with elfcheck.py."""
import argparse
import struct

TAGS = {1: 'NEEDED', 12: 'INIT', 13: 'FINI', 14: 'SONAME', 16: 'SYMBOLIC', 24: 'BIND_NOW', 25: 'INIT_ARRAY',
        26: 'FINI_ARRAY', 30: 'FLAGS', 0x6ffffffb: 'FLAGS_1', 0x6ffffef5: 'GNU_HASH', 22: 'TEXTREL'}
PT = {1: 'LOAD', 2: 'DYNAMIC', 3: 'INTERP', 4: 'NOTE', 6: 'PHDR', 0x6474e550: 'GNU_EH_FRAME',
      0x6474e551: 'GNU_STACK', 0x6474e552: 'GNU_RELRO'}


def segments(d):
    phoff, = struct.unpack_from('<I', d, 28)
    phnum, = struct.unpack_from('<H', d, 44)

    return [struct.unpack_from('<8I', d, phoff + 32 * i) for i in range(phnum)]


def dynamic_tags(d, dyn):
    tags = []

    for i in range(0, dyn[4], 8):
        tag, val = struct.unpack_from('<iI', d, dyn[1] + i)
        if tag == 0:
            break

        tags.append((tag & 0xffffffff, val))

    return tags


def load(path):
    d = open(path, 'rb').read()
    etype, = struct.unpack_from('<H', d, 16)
    flags, = struct.unpack_from('<I', d, 36)
    ph = segments(d)
    loads = [p for p in ph if p[0] == 1]

    def off(v):
        return next(v - p[2] + p[1] for p in loads if p[2] <= v < p[2] + p[4])

    tags = dynamic_tags(d, next(p for p in ph if p[0] == 2))
    first = dict(reversed(tags))
    strtab = off(first[5])

    def name(o):
        return d[strtab + o:d.index(b'\0', strtab + o)].decode('latin-1')

    n, = struct.unpack_from('<I', d, off(first[4]) + 4)
    imports, exports = [], []
    for i in range(1, n):
        nm, _, size, info, _, shndx = struct.unpack_from('<IIIBBH', d, off(first[6]) + 16 * i)
        if not nm or info >> 4 not in (1, 2):
            continue

        sym = (name(nm), {1: 'object', 2: 'func'}.get(info & 15, 'notype'), size)
        if shndx == 0:
            imports.append(sym)
        else:
            exports.append(sym)

    named = []
    for k, v in tags:
        if k in (1, 14):
            v = name(v)

        named.append((k, v))

    return {'type': etype, 'flags': flags, 'ph': ph, 'tags': named, 'imports': sorted(imports),
            'exports': sorted(exports)}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('file')
    ap.add_argument('--imports', action='store_true')
    ap.add_argument('--exports', action='store_true')
    args = ap.parse_args()

    e = load(args.file)
    print('type', {2: 'EXEC', 3: 'DYN'}.get(e['type'], e['type']), 'flags', hex(e['flags']))
    for p in e['ph']:
        print('  %-8s off 0x%06x vaddr 0x%08x filesz 0x%06x memsz 0x%06x flags %d align 0x%x'
              % (PT.get(p[0], hex(p[0])), p[1], p[2], p[4], p[5], p[6], p[7]))

    for k, v in e['tags']:
        if k in TAGS:
            print('  ', TAGS[k], v if isinstance(v, str) else hex(v))

    if args.imports:
        for n, t, sz in e['imports']:
            print('import', n, t, sz if t == 'object' else '')

    if args.exports:
        for n, t, sz in e['exports']:
            print('export', n, t, sz)


if __name__ == '__main__':
    main()
