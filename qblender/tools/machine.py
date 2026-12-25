"""machine.py: the machine, built from what glean prints, and its gates.

    machine.py build         every world in law/ sealed and printed to native/, and the machine built around them
    machine.py cursor        every world is a cursor within 4,096 bytes
    machine.py store         equal worlds kept once, a world at rest kept nowhere
    machine.py instruction   programs out and back through one bank and one page
    machine.py undo          operators undone to the byte, and nothing kept that the state does not reach
    machine.py alone         how much of blender stands as printed laws, with none of the original built in
    machine.py run PROGRAM   a program of instructions, as `qblender run` takes it

a world is one file of law/: law/a/b.lean holds the world a_b, and what glean prints of it stands in native/a_b.inc. nothing
of the machine is a law: machine/qblender.c carries instructions to what glean printed."""
import hashlib, importlib.util, json, os, re, subprocess as sp, sys
from pathlib import Path

HERE = Path(__file__).resolve().parents[1]
B = HERE / '.build'
GLEAN = str(HERE / 'tools/glean')
LANGUAGE = ['stack/glean/step.lean', 'stack/glean/protocol.lean', 'stack/glean/speak.lean']
CORE = ['machine/qblender.c', 'stack/glean/nest.h', 'stack/qbit/nested/boundary.c', 'stack/qbit/nested/boundary.h',
        'stack/qbit/nested/native/pbit/pbit_core.c', 'stack/qbit/nested/native/pbit/pbit_core.h', 'stack/qbit/nested/native/pbit/pbit_window.h']

def sha(*paths):
    h = hashlib.sha256()
    for p in paths: h.update(Path(HERE / p).read_bytes())
    return h.hexdigest()
def laws(): return sorted(p for p in (HERE / 'law').rglob('*.lean'))
def world_of(law): return '_'.join(law.relative_to(HERE / 'law').with_suffix('').parts)

def sealed(law):
    """the seal of a world and the c glean prints of it, asked of glean once for each state of the law and the language"""
    name = world_of(law); key = sha(law.relative_to(HERE), *LANGUAGE)
    kept = B / 'seal' / (name + '.json')
    if kept.exists():
        s = json.loads(kept.read_text())
        if s.get('key') == key: return s
    kept.parent.mkdir(parents=True, exist_ok=True)
    p = sp.run([GLEAN, '--seal', str(law)], capture_output=True, text=True, cwd=HERE)
    if p.returncode != 0 or not p.stdout.strip():
        s = {'key': key, 'refused': ((p.stdout + p.stderr).strip().splitlines() or ['nothing said'])[-1][:300]}
    else:
        s = json.loads(p.stdout); s['key'] = key
        c = sp.run([GLEAN, '--law', str(law)], capture_output=True, text=True, cwd=HERE)
        if c.returncode != 0: s = {'key': key, 'refused': c.stderr.strip().splitlines()[-1][:300]}
        else: s['c'] = c.stdout
    kept.write_text(json.dumps(s))
    return s

def families():
    """the family each world stands for, and the names blender gives its items there"""
    inv = json.loads((HERE / 'inventory.json').read_text())
    return {x[0]['law']: (key, {i['named'] for i in x}) for key, x in inv['families'].items() if x}

def build(quiet=True):
    """native/*.inc as glean prints them, the instructions' table, and the machine"""
    fam = families(); worlds = []
    for law in laws():
        s = sealed(law); name = world_of(law)
        if 'refused' in s: raise SystemExit(f'machine: {law.relative_to(HERE)} is refused: {s["refused"]}')
        if s['world'] != name: raise SystemExit(f'machine: {law.relative_to(HERE)} holds the world {s["world"]}. it is to be {name}')
        inc = HERE / 'native' / (name + '.inc')
        if not inc.exists() or inc.read_text() != s['c']: inc.write_text(s['c'])
        if name != 'machine': worlds.append((name, s, fam.get(str(law.relative_to(HERE)), ('', set()))[1]))
    gen = B / 'gen'; gen.mkdir(parents=True, exist_ok=True)
    ops, files = [], []
    for k, (name, s, blenders) in enumerate(worlds):
        body = [f'#include "../../native/{name}.inc"', f'static {name} cursor;', f'void *qb_{name}_cursor(void) {{ return &cursor; }}',
                f'unsigned qb_{name}_bytes(void) {{ return sizeof cursor; }}', f'void qb_{name}_call(unsigned k, int back, const int64_t *a) {{', '    switch (k) {']
        for j, l in enumerate(s['laws']):
            n = l['given'].count('int64_t'); args = ''.join(f', a[{i}]' for i in range(n))
            if n > 7: raise SystemExit(f'machine: {name}.{l["name"]} takes {n} numbers. an instruction gives seven')
            body.append(f'    case {j}: if (back) {l["name"]}_back(&cursor{args}); else {l["name"]}(&cursor{args}); break;')
            ops.append((f'{name}.{l["name"]}', k, j, n, int(l['name'] in blenders)))
        body += ['    default: break;', '    }', '    (void)a;', '}', '']
        f = gen / (name + '.c')
        if not f.exists() or f.read_text() != '\n'.join(body): f.write_text('\n'.join(body))
        files.append(f)
    t = ['#include <stdint.h>', 'typedef struct { const char *name; unsigned world, law, given, blender; } qb_op;']
    for name, _, _ in worlds: t += [f'void *qb_{name}_cursor(void); unsigned qb_{name}_bytes(void); void qb_{name}_call(unsigned, int, const int64_t *);']
    t += ['const qb_op qb_ops[] = {'] + [f'    {{"{n}", {w}, {l}, {g}, {b}}},' for n, w, l, g, b in ops] + ['};',
          f'const unsigned qb_nops = {len(ops)}, qb_nworlds = {len(worlds)};',
          'void *(*const qb_cursor[])(void) = {' + ', '.join(f'qb_{n}_cursor' for n, _, _ in worlds) + '};',
          'unsigned (*const qb_bytes[])(void) = {' + ', '.join(f'qb_{n}_bytes' for n, _, _ in worlds) + '};',
          'void (*const qb_call[])(unsigned, int, const int64_t *) = {' + ', '.join(f'qb_{n}_call' for n, _, _ in worlds) + '};', '']
    f = gen / 'ops.c'
    if not f.exists() or f.read_text() != '\n'.join(t): f.write_text('\n'.join(t))
    files.append(f)
    key = sha(*CORE, 'native/machine.inc', *[x.relative_to(HERE) for x in files], *[f'native/{n}.inc' for n, _, _ in worlds])
    exe, stamp = B / 'qblender', B / 'qblender.key'
    if not exe.exists() or not stamp.exists() or stamp.read_text() != key:
        cc = os.environ.get('CC', 'cc')
        cmd = [cc, '-std=c11', '-O2', '-Wall', '-Wextra', '-Werror', '-ffp-contract=off', '-I', str(HERE / 'stack/qbit/nested'), str(HERE / 'machine/qblender.c'),
               *map(str, files), str(HERE / 'stack/qbit/nested/boundary.c'), str(HERE / 'stack/qbit/nested/native/pbit/pbit_core.c'), '-lm', '-o', str(exe)]
        p = sp.run(cmd, capture_output=True, text=True)
        if p.returncode != 0: raise SystemExit('machine: the machine did not build\n' + p.stderr[-1500:])
        stamp.write_text(key)
    if not quiet: print(f'machine: built from {len(ops)} printed laws of {len(worlds)} worlds and the machine')
    return exe, worlds, ops

def run(lines, *more):
    """a program through the machine: what it said going out, what it read, and what it said coming back"""
    exe = build()[0]
    p = sp.run([str(exe), 'run', '-', *map(str, more)], input='\n'.join(lines) + '\n', capture_output=True, text=True)
    if p.returncode != 0: raise SystemExit(f'machine: {(p.stderr or p.stdout).strip()[-300:]}')
    return p.stdout.splitlines()

def held_module(name):
    spec = importlib.util.spec_from_file_location('held_' + name, HERE / 'held' / (name + '.py'))
    m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
    return m
def programs():
    """every case of every hold, as the programs they are"""
    for f in sorted((HERE / 'held').glob('*.py')):
        m = held_module(f.stem)
        for law, d in m.LAWS.items():
            for k in range(d['cases']): yield m.program(m.case(law, k))

def main():
    what = sys.argv[1] if len(sys.argv) > 1 else ''
    if what == 'build': build(quiet=False)
    elif what == 'run': print('\n'.join(run(Path(sys.argv[2]).read_text().splitlines(), *sys.argv[3:])))
    elif what == 'cursor':
        n = 0
        for law in laws():
            s = sealed(law)
            if 'refused' in s or s.get('nested') is not True or not 0 < s.get('cursor_bytes', 0) <= 4096 or s['foreign'] != []:
                raise SystemExit(f'machine: {law.relative_to(HERE)} is not a cursor within 4096 bytes')
            n += 1
        print(f'machine: every world is a cursor within 4096 bytes, {n} worlds')
    elif what == 'store':
        m = held_module('bmesh'); c = m.case('rotate_colors', 5); lines = []
        for copy in range(64): lines += m.program(c, m=1 + copy, layer0=1 + 16 * copy)[:-1]
        out, back = run(lines, '--back')
        asked, kept = re.search(r'(\d+) halves asked for, (\d+) kept', out).groups()
        if 'returned, 0 halves kept' not in back: raise SystemExit('machine: ' + back)
        print(f'machine: {asked} halves asked for, {kept} kept, a world at rest kept nowhere')
    elif what in ('instruction', 'undo'):
        instructions = operators = history = 0
        for lines in programs():
            out, back = run(lines, '--back')
            a, b, h = re.search(r'out: (\d+) instructions, (\d+) of them operators.* (\d+) of them history', out).groups()
            if not re.search(r'the root, the clock and the page returned, 0 halves kept', back): raise SystemExit('machine: ' + back)
            instructions += int(a); operators += int(b); history += int(h)
        if what == 'instruction': print(f'machine: {instructions} instructions out and back, the root, the clock and the page returned')
        else: print(f'machine: {operators} operators undone to the byte with {history} bytes of history kept')
    elif what == 'alone':
        inv = json.loads((HERE / 'inventory.json').read_text()); ops = build()[2]
        stand = sum(b for _, _, _, _, b in ops)
        said = f'all {inv["total"]}' if stand == inv['total'] else f'{stand} of {inv["total"]}'
        print(f'machine: {said} items of blender stand as printed laws, built with 0 files of the original')
    else: raise SystemExit(__doc__)

if __name__ == '__main__': main()
