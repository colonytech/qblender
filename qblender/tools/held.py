"""held.py: every law held against blender itself.

    held.py record WORLD     ask blender for its answer to every case of held/WORLD.py, and write held/WORLD.json.
                             run it in blender itself: blender --background --python tools/held.py -- record WORLD
    held.py FAMILY.LAW       one law: sealed, every slot blender gives its operator covered, and every case the same as blender
    held.py FAMILY           the family: how many of its laws are held
    held.py machine          all that is held so far
    held.py all              every family and every law, one to a line

a gate asks qblender and reads blender's answers from the record. whoever has blender can make the record again and see
that it is the same."""
import hashlib, json, re, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import machine as M

HERE, TREE = M.HERE, M.HERE.parent
snake = lambda s: re.sub(r'[^a-z0-9]+', '_', s.lower()).strip('_')
digest = lambda x: hashlib.sha256(json.dumps(x, sort_keys=True, separators=(',', ':')).encode()).hexdigest()[:16]

def slots_of(world):
    """what blender's own source says each operator is handed and hands back"""
    if world == 'bmesh':
        text = (TREE / 'source/blender/bmesh/intern/bmesh_opdefines.cc').read_text()
        return {m.group(1): set(re.findall(r'\{"([\w.]+)",\s*BMO_OP_SLOT', m.group(2))) for m in re.finditer(r'static BMOpDefine bmo_(\w+)_def = \{(.*?)\n\};', text, re.S)}
    return {}

def answers(world, law):
    """qblender's answer to every case of a law, as digests"""
    m = M.held_module(world); out = []
    for k in range(m.LAWS[law]['cases']):
        c = m.case(law, k); more = []
        for name, first, count in m.reads(c): more += ['--read', name, first, count]
        lines = M.run(m.program(c), *more)
        out.append(digest(m.said(c, [[int(x, 16) for x in line.split(':', 1)[1].split()] for line in lines[1:]])))
    return out

def one(world, law, sealed, slots):
    """(held, what is said of it)"""
    if law not in sealed: return False, f'{law}: not written'
    mod = HERE / 'held' / (world + '.py'); rec = HERE / 'held' / (world + '.json')
    if not mod.exists() or law not in M.held_module(world).LAWS: return False, f'{law}: sealed, not yet held against blender'
    covers, gives = set(M.held_module(world).LAWS[law]['covers']), slots.get(law, set())
    if covers != gives: return False, f"{law}: sealed, {len(covers & gives)} of {len(gives)} slots covered, {' '.join(sorted(gives - covers)) or 'none'} to come"
    record = json.loads(rec.read_text()) if rec.exists() else {'laws': {}}
    want = record['laws'].get(law, {}).get('answers')
    if not want: return False, f'{law}: sealed, every slot covered, blender not yet asked'
    got = answers(world, law)
    differ = sum(a != b for a, b in zip(got, want)) + abs(len(got) - len(want))
    return differ == 0, f'{law}: sealed, every slot blender gives it covered, held against blender on {len(got)} cases, {differ} differ'

def family(key, inv):
    items = inv['families'][key]; law = HERE / items[0]['law']; world = '_'.join(Path(items[0]['law']).relative_to('law').with_suffix('').parts)
    if not law.exists(): return world, {}, {i['named']: (False, f"{i['named']}: not written") for i in items}
    kept = M.B / 'held' / (world + '.json')
    key_now = M.sha(law.relative_to(HERE), *M.LANGUAGE, *M.CORE, *[p for p in (f'held/{world}.py', f'held/{world}.json') if (HERE / p).exists()])
    if kept.exists():
        k = json.loads(kept.read_text())
        if k['key'] == key_now: return world, k, {n: tuple(v) for n, v in k['said'].items()}
    s = M.sealed(law)
    if 'refused' in s: return world, {}, {i['named']: (False, f"{i['named']}: refused: {s['refused'][:120]}") for i in items}
    sealed, slots = {l['name'] for l in s['laws']}, slots_of(world)
    said = {i['named']: one(world, i['named'], sealed, slots) for i in items}
    kept.parent.mkdir(parents=True, exist_ok=True); kept.write_text(json.dumps({'key': key_now, 'said': said}))
    return world, {}, said

def main():
    inv = json.loads((HERE / 'inventory.json').read_text())
    by = {snake(k): k for k in inv['families']}
    argv = sys.argv[sys.argv.index('--') + 1:] if '--' in sys.argv else sys.argv[1:]      # blender hands on what follows --
    arg = argv[0] if argv else ''
    if arg == 'record':
        world = argv[1]; m = M.held_module(world)
        import bpy
        rec = {'blender': bpy.app.version_string, 'laws': {}}
        for law, d in m.LAWS.items():
            rec['laws'][law] = {'cases': d['cases'], 'answers': [digest(m.blender(m.case(law, k))) for k in range(d['cases'])]}
            print(f"{law}: blender {rec['blender']} asked {d['cases']} cases")
        (HERE / 'held' / (world + '.json')).write_text(json.dumps(rec, indent=1) + '\n')
    elif arg == 'machine':
        laws = cases = differ = 0; version = '0'
        for f in sorted((HERE / 'held').glob('*.json')):
            rec = json.loads(f.read_text()); version = rec['blender']
            key = next(k for k, x in inv['families'].items() if x and '_'.join(Path(x[0]['law']).relative_to('law').with_suffix('').parts) == f.stem)
            for name, (ok, text) in family(key, inv)[2].items():
                m = re.search(r'held against blender on (\d+) cases, (\d+) differ', text)
                if m: laws += ok; cases += int(m.group(1)) * ok; differ += int(m.group(2))
        print(f'machine: {laws} laws held against blender {version} on {cases} cases, {differ} differ')
    elif arg == 'all':
        for key in inv['families']:
            said = family(key, inv)[2]
            differ = sum(int(m.group(1)) for _, t in said.values() for m in [re.search(r'(\d+) differ', t)] if m)
            print(f"{snake(key)}\t{key}: {sum(ok for ok, _ in said.values())} of {len(said)} held against blender, {differ} differ")
            for name, (ok, text) in said.items(): print(f'{snake(key)}.{name}\t{text}')
    elif '.' in arg:
        fam, law = arg.split('.', 1)
        if fam not in by: raise SystemExit(f'{law}: no family {fam}')
        print(family(by[fam], inv)[2].get(law, (False, f'{law}: not an item of {by[fam]}'))[1])
    elif arg in by:
        said = family(by[arg], inv)[2]
        differ = sum(int(m.group(1)) for _, t in said.values() for m in [re.search(r'(\d+) differ', t)] if m)
        print(f'{by[arg]}: {sum(ok for ok, _ in said.values())} of {len(said)} held against blender, {differ} differ')
    else: raise SystemExit(__doc__)

if __name__ == '__main__': main()
