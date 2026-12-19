#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Write the assembly of a link-only stub library from an export list (elfsyms.py's format).

Objects keep their size, which copy relocations take. --skip leaves out libgcc's helpers: imported, a
call could go through another module's PLT stub, which clobbers the r0/r1 they keep."""
import argparse

LINKER_MADE = {'_DYNAMIC', '_GLOBAL_OFFSET_TABLE_', '_PROCEDURE_LINKAGE_TABLE_', '_edata', '_end', 'end',
               '__bss_start', '_etext', 'etext', '_btext', '__dso_handle'}


def read_list(path, skip):
    funcs, objs = [], []

    for line in open(path):
        f = line.split()
        if not f or f[0] == '#' or f[0] in skip:
            continue

        entry = (f[0], f[1], int(f[2]))
        if f[1] == 'object':
            objs.append(entry)
        else:
            funcs.append(entry)

    return funcs, objs


def stub_text(funcs):
    out = ['\t.text']

    for name, typ, _ in funcs:
        kind = '@function' if typ == 'func' else '@notype'
        out.append(f'\t.globl\t{name}')
        out.append(f'\t.type\t{name}, {kind}')
        out.append(f'{name}:')
        out.append('\trts')
        out.append('\t nop')

    return out


def data_text(objs):
    out = ['\t.data']

    for name, _, size in objs:
        out.append(f'\t.globl\t{name}')
        out.append(f'\t.type\t{name}, @object')
        out.append(f'\t.size\t{name}, {size}')
        out.append('\t.p2align\t2')
        out.append(f'{name}:')
        out.append(f'\t.zero\t{max(size, 1)}')

    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('list')
    ap.add_argument('--skip')
    args = ap.parse_args()

    skip = set(LINKER_MADE)
    if args.skip:
        skip |= set(open(args.skip).read().split())

    funcs, objs = read_list(args.list, skip)
    print('\n'.join(stub_text(funcs) + data_text(objs)))


if __name__ == '__main__':
    main()
