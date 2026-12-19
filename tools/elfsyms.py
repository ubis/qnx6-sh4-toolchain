#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""List the dynamic exports of an SH4 ELF shared library, read from its dynamic segment.

QNX's own libraries on a target are often shipped without section headers, so readelf cannot list them.
The output is one export per line, "name type size", sorted; mkstub.py turns such a list into a link stub.
"""
import argparse
import hashlib
import struct

STT = {0: 'notype', 1: 'object', 2: 'func', 6: 'tls'}


def segments(d):
    if d[:4] != b'\x7fELF' or d[4] != 1 or d[5] != 1:
        raise SystemExit('not a 32-bit little-endian ELF')

    phoff, = struct.unpack_from('<I', d, 28)
    phnum, = struct.unpack_from('<H', d, 44)

    return [struct.unpack_from('<8I', d, phoff + 32 * i) for i in range(phnum)]


def file_offset(loads, vaddr):
    for p in loads:
        if p[2] <= vaddr < p[2] + p[4]:
            return vaddr - p[2] + p[1]

    raise SystemExit(f'address 0x{vaddr:x} is in no loaded segment')


def dynamic_tags(d, dyn):
    tags = {}

    for i in range(0, dyn[4], 8):
        tag, val = struct.unpack_from('<iI', d, dyn[1] + i)
        if tag == 0:
            break

        tags.setdefault(tag, val)

    return tags


def exports(d):
    ph = segments(d)
    loads = [p for p in ph if p[0] == 1]
    tags = dynamic_tags(d, next(p for p in ph if p[0] == 2))
    strtab = file_offset(loads, tags[5])
    symtab = file_offset(loads, tags[6])
    nsyms, = struct.unpack_from('<I', d, file_offset(loads, tags[4]) + 4)   # DT_HASH nchain

    def name(o):
        return d[strtab + o:d.index(b'\0', strtab + o)].decode('latin-1')

    out = set()
    for i in range(1, nsyms):
        st_name, _, size, info, _, shndx = struct.unpack_from('<IIIBBH', d, symtab + 16 * i)
        if shndx == 0 or info >> 4 not in (1, 2) or not st_name:
            continue

        out.add((name(st_name), STT.get(info & 15, 'notype'), size))

    soname = None
    if 14 in tags:
        soname = name(tags[14])

    return soname, sorted(out)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('lib')
    ap.add_argument('label', nargs='?', help='what to name as the source (default: LIB)')
    args = ap.parse_args()

    d = open(args.lib, 'rb').read()
    soname, syms = exports(d)
    print(f'# soname {soname}')
    print(f'# from {args.label or args.lib}, sha256 {hashlib.sha256(d).hexdigest()}')
    for n, t, s in syms:
        print(n, t, s)


if __name__ == '__main__':
    main()
