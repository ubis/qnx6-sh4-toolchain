#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Check that SH4 executables and shared libraries suit ldqnx.so.2: SH4 flags, its interpreter, a SysV
hash, none of the GNU segments or tags it does not know, no TEXTREL, no imported libgcc helper, and every
import exported by a NEEDED library (abi/*.syms, --lib lists or --stubs libraries)."""
import argparse
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from elfdyn import load  # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))
BAD_PT = {0x6474e550: 'PT_GNU_EH_FRAME', 0x6474e551: 'PT_GNU_STACK', 0x6474e552: 'PT_GNU_RELRO'}
BAD_TAGS = {25: 'DT_INIT_ARRAY', 26: 'DT_FINI_ARRAY', 32: 'DT_PREINIT_ARRAY', 22: 'DT_TEXTREL',
            0x6ffffef5: 'DT_GNU_HASH', 0x6ffffff0: 'DT_VERSYM', 0x6ffffffe: 'DT_VERNEED'}
LIBGCC_HELPERS = ('__sdivsi3', '__udivsi3', '__movstr', '__movmem', '__ashrsi3', '__ashlsi3', '__lshrsi3',
                  '__ic_invalidate', '__set_fpscr', '__divdi3', '__udivdi3', '__moddi3', '__umoddi3',
                  '__fixdfdi', '__floatdidf', '__fixunsdfdi')


def read_list(path):
    if path.endswith('.json'):
        data = json.load(open(path))
        if isinstance(data, dict):
            data = data['symbols']

        return set(data)

    return {line.split()[0] for line in open(path) if line.strip() and not line.startswith('#')}


def check_headers(path, e):
    errs = []

    if e['flags'] != 9:
        errs.append(f'e_flags {e["flags"]:#x}, not 0x9 (SH4)')

    d = open(path, 'rb').read()
    for p in e['ph']:
        if p[0] in BAD_PT:
            errs.append(BAD_PT[p[0]])

        if p[0] == 3:
            interp = d[p[1]:p[1] + p[4]].rstrip(b'\0').decode()
            if interp != '/usr/lib/ldqnx.so.2':
                errs.append(f'interpreter {interp}')

    if e['type'] == 2 and not any(p[0] == 3 for p in e['ph']):
        errs.append('executable without PT_INTERP')

    tags = {k for k, _ in e['tags']}
    errs += [BAD_TAGS[t] for t in sorted(tags & set(BAD_TAGS))]
    if 4 not in tags:
        errs.append('no DT_HASH')

    return errs


def check_imports(e, lists):
    errs = []
    needed = [v for k, v in e['tags'] if k == 1]
    known = set()

    for n in needed:
        if n not in lists:
            errs.append(f'NEEDED {n}: no export list for it')
            continue

        known |= lists[n]

    for name, typ, _ in e['imports']:
        if name.startswith(LIBGCC_HELPERS):
            errs.append(f'imports libgcc helper {name}')
        elif name not in known and typ != 'notype':
            errs.append(f'import {name} is in none of {needed}')

    return errs


def check(path, lists):
    e = load(path)

    return check_headers(path, e) + check_imports(e, lists)


def stub_lists(d):
    lists = {}

    for f in sorted(os.listdir(d)):
        if '.so' not in f or f.endswith(('.s', '.o')):
            continue

        e = load(os.path.join(d, f))
        soname = next((v for k, v in e['tags'] if k == 14), f)
        lists[soname] = {n for n, _, _ in e['exports']}

    return lists


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--abi', default=os.path.join(HERE, '..', 'abi'))
    ap.add_argument('--lib', action='append', default=[])
    ap.add_argument('--stubs', action='append', default=[])
    ap.add_argument('files', nargs='+')
    args = ap.parse_args()

    lists = {}
    for f in os.listdir(args.abi):
        if f.endswith('.syms'):
            lists[f[:-5]] = read_list(os.path.join(args.abi, f))

    for spec in args.lib:
        soname, path = spec.split('=', 1)
        lists[soname] = read_list(path)

    for d in args.stubs:
        lists.update(stub_lists(d))

    bad = 0
    for f in args.files:
        errs = check(f, lists)
        status = 'FAIL' if errs else 'ok  '
        print(f'{status} {f}' + ''.join(f'\n       {x}' for x in errs))
        bad |= bool(errs)

    return bad


if __name__ == '__main__':
    sys.exit(main())
