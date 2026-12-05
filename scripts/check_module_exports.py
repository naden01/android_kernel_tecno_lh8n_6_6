#!/usr/bin/env python3
"""Reject duplicate kernel exports before an image reaches Android init.

Ordinary local/global definitions may repeat across modules. Only kernel export
markers (__ksymtab_*) conflict at load time. No module code is executed.
"""
import argparse
import json
from pathlib import Path
import subprocess
import sys


def exported_symbols(module, nm):
    result = subprocess.run([nm, '--defined-only', str(module)],
                            capture_output=True, text=True, check=True)
    prefix = '__ksymtab_'
    # Section names are not exports (some nm implementations print them).
    sections = {'__ksymtab_strings', '__ksymtab_gpl', '__ksymtab_unused',
                '__ksymtab_unused_gpl', '__ksymtab_gpl_future'}
    exports = set()
    for line in result.stdout.splitlines():
        fields = line.split()
        if len(fields) < 3:
            continue
        name = fields[-1]
        if name.startswith(prefix) and name not in sections:
            exports.add(name[len(prefix):])
    return exports


def _read_load_list(load_list):
    names = []
    for line in load_list.read_text().splitlines():
        line = line.strip()
        if line and not line.startswith('#'):
            names.append(Path(line).name)
    return names


def _parse_aliases(values):
    aliases = {}
    for value in values or []:
        src, sep, dst = value.partition('=')
        if not sep or not src or not dst:
            raise ValueError(f'Bad alias (expected src=dst): {value}')
        aliases[Path(src).name] = Path(dst).name
    return aliases


def _resolve_module_name(name, directory, aliases):
    module = directory / name
    if module.exists():
        return module, name
    alias = aliases.get(name)
    if alias and (directory / alias).exists():
        return directory / alias, name
    return None, name


def check_modules(directory, nm, kernel_symvers=None, load_list=None, aliases=None):
    providers = {}
    aliases = aliases or {}
    if load_list is not None:
        modules = []
        missing = []
        seen = set()
        for name in _read_load_list(load_list):
            module, requested = _resolve_module_name(name, directory, aliases)
            if module is None:
                missing.append(requested)
                continue
            if module.name in seen:
                continue
            seen.add(module.name)
            modules.append(module)
        # Missing modules cannot create runtime export conflicts. Report them so
        # the caller can see coverage, but do not fail the export check.
        missing = sorted(set(missing))
    else:
        modules = sorted(directory.glob('*.ko'))
    if not modules:
        raise ValueError(f'No modules found in {directory}')
    if kernel_symvers is not None:
        for line in kernel_symvers.read_text().splitlines():
            fields = line.split()
            if len(fields) >= 3 and fields[2] == 'vmlinux':
                providers.setdefault(fields[1], set()).add('vmlinux')
    for module in modules:
        for symbol in exported_symbols(module, nm):
            providers.setdefault(symbol, set()).add(module.name)
    duplicates = {name: sorted(owners) for name, owners in sorted(providers.items())
                  if len(owners) > 1}
    return {'modules': len(modules), 'symbols': len(providers),
            'duplicates': duplicates, 'missing': missing if load_list is not None else []}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('directory', type=Path)
    parser.add_argument('--nm', default='llvm-nm')
    parser.add_argument('--kernel-symvers', type=Path)
    parser.add_argument('--load-list', type=Path,
                        help='Only check modules named by this load-order file')
    parser.add_argument('--alias', action='append', default=[],
                        help='Resolve a load-list name via src=dst when src is absent')
    parser.add_argument('--json', action='store_true')
    args = parser.parse_args()
    try:
        result = check_modules(args.directory, args.nm, args.kernel_symvers,
                               args.load_list, _parse_aliases(args.alias))
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        print(f'ERROR: module export check failed: {error}', file=sys.stderr)
        return 2
    if args.json:
        print(json.dumps(result, sort_keys=True))
    else:
        print(f'Module exports: {result["modules"]} modules, '
              f'{len(result["duplicates"])} duplicate symbols')
        if result.get('missing'):
            print('Missing load-listed modules (skipped): ' + ', '.join(result['missing']))
        for name, owners in result['duplicates'].items():
            print(f'ERROR: duplicate export {name}: {", ".join(owners)}')
    return int(bool(result['duplicates']))


if __name__ == '__main__':
    sys.exit(main())
