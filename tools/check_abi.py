#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Check the headers against abi/: every value in layout.txt, and every declared function and object
exported by a target library (*.syms). Prints how much of each library the headers declare."""
import argparse
import os
import re
import subprocess
import sys
import tempfile

TOP = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TARGET = os.environ.get('TARGET', 'sh-unknown-nto-qnx6.3.0')
CC = [TARGET + '-gcc', '--sysroot=' + os.environ.get('SYSROOT', os.path.join(TOP, 'build', 'sysroot'))]
HEADERS = sorted(os.path.relpath(os.path.join(d, f), os.path.join(TOP, 'include'))
                 for d, _, fs in os.walk(os.path.join(TOP, 'include')) for f in fs
                 if f.endswith('.h') and not f.startswith('_') and os.path.basename(d) != 'bits')

OWN = {'sincos', 'sincosf', 'stpcpy', 'popen', 'pclose'}
TYPE_WORDS = {'void', 'int', 'char', 'unsigned', 'long', 'short', 'double', 'float', 'const', 'struct', 'extern'}


def compile_values(items):
    """Compile every layout expression; also return the declarations (-aux-info) and the preprocessed text."""
    src = ''.join(f'#include <{h}>\n' for h in HEADERS) + '#include <stddef.h>\n'
    src += ''.join(f'const unsigned __v{i} = (unsigned)({e});\n' for i, (e, _) in enumerate(items))

    with tempfile.TemporaryDirectory() as tmp:
        c = os.path.join(tmp, 'v.c')
        open(c, 'w').write(src)
        asm = subprocess.run(CC + ['-S', '-O0', '-o', '-', c], capture_output=True, text=True)
        if asm.returncode:
            sys.exit(asm.stderr)

        aux = os.path.join(tmp, 'aux.txt')
        subprocess.run(CC + ['-c', '-o', os.devnull, '-aux-info', aux, c], check=True)
        decls = open(aux).read()
        pre = subprocess.run(CC + ['-E', '-P', c], capture_output=True, text=True, check=True).stdout

    return asm_values(asm.stdout), decls, pre


def asm_values(asm):
    vals, cur = {}, None

    for line in asm.splitlines():
        m = re.match(r'__v(\d+):', line)
        if m:
            cur = int(m[1])

        m = re.match(r'\s+\.(long|zero)\s+(-?\d+)', line)
        if not m or cur is None:
            continue

        if m[1] == 'zero':
            vals[cur] = 0
        else:
            vals[cur] = int(m[2]) & 0xffffffff

        cur = None

    return vals


def read_layout():
    items = []

    for line in open(os.path.join(TOP, 'abi', 'layout.txt')):
        if not line.strip() or line.startswith('#'):
            continue

        m = re.match(r'(.+?)\s+(0x[0-9a-fA-F]+|\d+)$', line.rstrip())
        items.append((m[1], int(m[2], 0)))

    return items


def read_libs():
    libs = {}

    for f in sorted(os.listdir(os.path.join(TOP, 'abi'))):
        if not f.endswith('.syms'):
            continue

        syms = {}
        for line in open(os.path.join(TOP, 'abi', f)):
            if line[:1] not in ('#', '\n'):
                name, kind = line.split()[:2]
                syms[name] = kind

        libs[f[:-5]] = syms

    return libs


def declared_functions(decls):
    funcs = set()

    for line in decls.splitlines():
        if '/include/' not in line or ' static ' in f' {line} ':
            continue

        # the first word before '(' that is not a type: signal() returns a function pointer
        for w in re.findall(r'(\w+)\s*\(', line.split('*/', 1)[-1]):
            if w not in TYPE_WORDS:
                funcs.add(w)
                break

    return funcs


def declared_objects(pre):
    # "extern TYPE NAME;" or "extern TYPE NAME[...];", no parameter list
    return {m[1] for m in re.finditer(r'\bextern\b[^;(){}]*?\b(\w+)\s*(?:\[[^\]]*\])?\s*;', pre)}


def check_layout(items, vals):
    bad = 0

    for i, (expr, want) in enumerate(items):
        if vals.get(i) != want:
            print(f'FAIL {expr} = {vals.get(i)!r:>10}, want {want:#x}')
            bad += 1

    print(f'abi/layout.txt: {len(items) - bad} of {len(items)} match')

    return bad


def check_declarations(names, nfuncs, nobjs, libs):
    exported = set().union(*libs.values())
    missing = sorted(names - exported - OWN)

    for n in missing:
        print(f'FAIL {n} is declared but no target library exports it')

    print(f'declarations: {len(names) - len(missing)} of {len(names)} exported by the target libraries '
          f'({nfuncs} functions, {nobjs} objects)')

    return len(missing)


def print_coverage(names, libs):
    for lib, syms in libs.items():
        funcs = {n for n, k in syms.items() if k == 'func' and not n.startswith('_')}
        objs = {n for n, k in syms.items() if k == 'object' and not n.startswith('_')}
        print(f'coverage {lib:18} functions {len(names & funcs):4} of {len(funcs):4}   '
              f'objects {len(names & objs):3} of {len(objs):3}')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--undeclared', metavar='LIB', help='list what LIB exports that no header declares')
    args = ap.parse_args()

    items = read_layout()
    vals, decls, pre = compile_values(items)
    bad = check_layout(items, vals)

    libs = read_libs()
    funcs = declared_functions(decls)
    objs = declared_objects(pre)
    names = funcs | objs
    bad += check_declarations(names, len(funcs), len(objs), libs)
    print_coverage(names, libs)

    if args.undeclared:
        syms = libs[args.undeclared]
        for n in sorted(n for n in syms if not n.startswith('_') and n not in names):
            print(f'{syms[n]:6} {n}')

    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
