"""whole.py: read what blender is made of from its own source, and designate all of it.

it scans the tree this folder stands in and writes two files beside it:
  inventory.json  every component and feature blender registers, by family, under the name blender gives it
  graph.json      one node for each, with the law or world that is to stand for it and the gate that will say so
nothing here says that a node is done. make graph takes every gate against the files as they stand."""
import glob, json, os, re, subprocess as sp, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent.parent          # qblender/
TREE = HERE.parent                                       # blender's tree
WORDS = set('''auto break case char const continue default do double else enum extern float for goto if inline int long register restrict return short
signed sizeof static struct switch typedef union unsigned void volatile while at from of by as is all makes where each once with when let undo rungs borrow
turn trade law part world closed nested registers fns tables looks lent struck boot date cross back touch band line plan step apply commit main'''.split())

def read(f):
    try: return open(f, errors='ignore').read()
    except OSError: return ''
def files(*pats):
    return sorted(f for p in pats for f in glob.glob(str(TREE / p), recursive=True))
def found(pat, *pats, flags=0):
    return sorted({m for f in files(*pats) for m in re.findall(pat, read(f), flags)})
def snake(s):
    s = re.sub(r'(?<=[a-z0-9])(?=[A-Z])', '_', s).lower()
    return re.sub(r'[^a-z0-9]+', '_', s).strip('_')
def law(name, family):
    n = snake(name)
    return f'{snake(family)}_{n}' if n in WORDS or not n or n[0].isdigit() else n
def stems(*pats, cut=''):
    return sorted({Path(f).stem.replace(cut, '') for f in files(*pats)})

F = {}   # family -> list of (name blender gives it, what it does, path of the law, name of the law)
def family(key, items, where, what=None):
    out = []
    for it in items:
        name, does = (it, '') if isinstance(it, str) else it
        l = law(name.split('_OT_')[-1].split('.')[-1], key.split('.')[-1])
        out.append((name, does, f'law/{where}.lean', l))
    F[key] = out

# operators: every one blender registers, with the line blender shows for it
ops = {}
for f in files('source/blender/**/*.cc'):
    t = read(f)
    for m in re.finditer(r'ot->idname\s*=\s*"([A-Z0-9_]+)_OT_([a-z0-9_]+)"', t):
        near = t[max(0, m.start() - 900):m.end() + 900]
        d = re.search(r'ot->description\s*=\s*(?:TIP_\()?\s*"([^"]*)"', near)
        ops.setdefault(m.group(1).lower(), {})[m.group(1) + '_OT_' + m.group(2)] = d.group(1) if d else ''
for f in files('scripts/**/*.py'):
    for m in re.finditer(r'bl_idname\s*=\s*"([a-z_0-9]+)\.([a-z_0-9]+)"', read(f)):
        ops.setdefault(m.group(1), {}).setdefault(m.group(1).upper() + '_OT_' + m.group(2), '')
for mod, d in sorted(ops.items()):
    family(f'operators.{mod}', sorted(d.items()), f'ops/{mod}')
# nodes, by the tree they belong to
nodes = found(r'_node_type_base\(\s*&ntype,\s*"([A-Za-z0-9_]+)"', 'source/blender/nodes/**/*.cc')
for kind, pre in (('geometry', 'GeometryNode'), ('shader', 'ShaderNode'), ('compositor', 'CompositorNode'), ('function', 'FunctionNode'), ('texture', 'TextureNode')):
    family(f'nodes.{kind}', [n for n in nodes if n.startswith(pre)], f'nodes/{kind}')
family('nodes.common', [n for n in nodes if not re.match('Geometry|Shader|Compositor|Function|Texture', n)], 'nodes/common')
family('modifiers', found(r'ModifierTypeInfo\s+modifierType_(\w+)', 'source/blender/modifiers/intern/*.cc'), 'modifiers')
family('constraints', found(r'static\s+bConstraintTypeInfo\s+CTI_(\w+)', 'source/blender/blenkernel/intern/constraint.cc'), 'constraints')
family('fcurve modifiers', found(r'static\s+FModifierTypeInfo\s+FMI_(\w+)', 'source/blender/blenkernel/intern/fmodifier.cc'), 'fmodifiers')
family('shader effects', found(r'ShaderFxTypeInfo\s+shaderfx_Type_(\w+)', 'source/blender/shader_fx/intern/*.cc'), 'shaderfx')
family('mesh operators', found(r'static\s+BMOpDefine\s+bmo_(\w+)_def', 'source/blender/bmesh/intern/bmesh_opdefines.cc'), 'bmesh')
family('brushes', [s.lower() for s in found(r'SCULPT_BRUSH_TYPE_([A-Z_0-9]+)', 'source/blender/makesdna/DNA_brush_enums.h')], 'brushes')
family('datablocks', found(r'IDTypeInfo\s+IDType_ID_(\w+)', 'source/blender/**/*.cc'), 'id')
family('structs', found(r'^(?:typedef\s+)?struct\s+(\w+)\s*\{', 'source/blender/makesdna/DNA_*.h', flags=re.M), 'dna')
family('editors', sorted(Path(d).name.replace('space_', '') for d in glob.glob(str(TREE / 'source/blender/editors/space_*'))), 'editors')
family('strips', [s.lower() for s in found(r'STRIP_TYPE_([A-Z_0-9]+)', 'source/blender/makesdna/DNA_sequence_types.h')], 'sequencer/strips')
family('strip effects', stems('source/blender/sequencer/intern/effects/*.cc'), 'sequencer/effects')
family('image formats', stems('source/blender/imbuf/intern/format_*.cc', cut='format_'), 'imbuf')
family('file formats', sorted(Path(d).name for d in glob.glob(str(TREE / 'source/blender/io/*')) if os.path.isdir(d) and Path(d).name != 'common'), 'io')
family('cycles.shading', stems('intern/cycles/kernel/svm/*.h'), 'cycles/svm')
family('cycles.closures', stems('intern/cycles/kernel/closure/*.h'), 'cycles/closure')
family('cycles.integrator', stems('intern/cycles/kernel/integrator/*.h'), 'cycles/integrator')
family('cycles.passes', [s.lower() for s in found(r'\bPASS_([A-Z_0-9]+)', 'intern/cycles/kernel/types.h')], 'cycles/passes')
family('eevee', stems('source/blender/draw/engines/eevee/*.cc'), 'eevee')
family('kernel', stems('source/blender/blenkernel/intern/*.cc'), 'kernel')
family('library', stems('source/blender/blenlib/BLI_*.h', 'source/blender/blenlib/BLI_*.hh', cut='BLI_'), 'lib')
family('geometry', stems('source/blender/geometry/intern/*.cc'), 'geometry')
family('dependency graph', stems('source/blender/depsgraph/intern/**/*.cc'), 'depsgraph')
family('interface', stems('source/blender/editors/interface/**/*.cc'), 'interface')
family('window manager', stems('source/blender/windowmanager/intern/*.cc'), 'wm')
family('platforms', stems('intern/ghost/intern/GHOST_System*.cc', cut='GHOST_System'), 'ghost')
family('python', stems('source/blender/python/intern/*.cc', 'source/blender/python/generic/*.cc', 'source/blender/python/mathutils/*.cc'), 'python')
family('carried libraries', sorted({Path(d).name for d in glob.glob(str(TREE / 'extern/*')) + glob.glob(str(TREE / 'intern/*')) if os.path.isdir(d) and Path(d).name != 'qblender'}), 'carried')

ver = re.search(r'#define\s+BLENDER_VERSION\s+(\d+)', read(TREE / 'source/blender/blenkernel/BKE_blender_version.h'))
lines = sum(read(f).count('\n') for f in files('source/**/*', 'intern/**/*', 'scripts/**/*') if re.search(r'\.(cc|c|h|hh|cpp|py|glsl|mm|osl)$', f) and '/qblender/' not in f)
inv = {'blender': f'{int(ver.group(1)) // 100}.{int(ver.group(1)) % 100}' if ver else '?', 'lines of source': lines,
       'counts': {k: len(v) for k, v in F.items()}, 'total': sum(len(v) for v in F.values()),
       'families': {k: [{'blender': n, 'does': d, 'law': p, 'named': l} for n, d, p, l in v] for k, v in F.items()}}
said = f"whole: {inv['total']} items of blender {inv['blender']} in {len(F)} families, each with a node"
if '--check' in sys.argv:
    print(said if json.loads(read(HERE / 'inventory.json') or '{}') == inv else 'whole: the inventory kept here is not what the source says')
    sys.exit(0)
(HERE / 'inventory.json').write_text(json.dumps(inv, indent=1, ensure_ascii=False) + '\n')

# ---------------------------------------------------------------- the graph
T = {'glean.returns': 'every law has one way back, printed from it: out and back is where it began (glean, step.lean, returns)',
     'glean.cursor': 'a nested world is a cursor of scalars and pairs within 4,096 bytes (glean, step.lean, cursor_bound)',
     'glean.nest': 'worlds within worlds: a law run in every one of them is a gate on those coordinates, and its way back is the inverse gate (glean, protocol.lean, nest)',
     'glean.ladder': 'where a quiet tick lifts, n ticks are crossed in as many steps as n has ones (glean, protocol.lean, ladder)',
     'glean.sight': 'an observer moves only what he keeps: the whole need not be moved to know what he will keep of it (glean, protocol.lean, sight)',
     'qbit.program': 'at every depth, any finite list of operations with two-sided inverses reads the same at every address as the flat run, and the program then its adjoint returns the state (qbit, nested/proofs/universal.lean)',
     'qbit.state': 'any state of any type is split and joined exactly at every depth (qbit, proofs/lean/state.lean)',
     'pbit.window': 'a stream of any length passes through one bank a window at a time and unwinds from its end (pbit, proofs/lean/pbit_window.lean)',
     'revertere': 'a word and its way back make a sentence that leaves every place as it was: theorems r0 to r14 (revertere harmonia 1.4.0, zenodo 25633004)',
     'revertere.r14': 'a reversible classical program of polynomial length lifts into fixed-boundary flux-bounded quantum polynomial time at unit flux, with nothing erased inside: p = fqp (revertere harmonia 1.4.0, r14, p_eq_fqp)',
     'glean.phi': 'where each rung is the two before it, crossing along the rungs is walking their sum (glean, protocol.lean, fib_ladder)',
     'glean.orbit': 'a sight that tells the points of an orbit from its origin tells every one of them apart (glean, protocol.lean, sight_orbit_injective)',
     'ledger': 'no theorem: a measured or counted figure, stated as such'}
N = []
def node(id, of, does, gate, by, erases='0 bits', needs=(), measures=None):
    n = {'id': id, 'of': of, 'does': does}
    if needs: n['needs'] = list(needs)
    n['by'] = list(by); n['erases'] = erases
    if measures: n['measures'] = measures
    n['gate'] = gate; N.append(n)
run = lambda t, says: {'run': ['make', '-s', t], 'says': says}
M = 'machine'
node('m.whole', M, 'what blender is made of is read from its own source, and every item of it has a node here', run('whole', r'^whole: [0-9]+ items of blender [0-9.]+ in [0-9]+ families, each with a node$'), ['ledger'], needs=(), measures='items')
node('m.cursor', M, 'everything a tool holds while it works is one cursor of scalars and pairs within 4,096 bytes', run('machine.cursor', r'^machine: every world is a cursor within 4096 bytes, [1-9][0-9]* worlds$'), ['glean.cursor'], needs=['m.whole'])
node('m.store', M, 'everything blender keeps, datablocks, meshes, images and their arrays, is of the nest: a place at every address, equal halves kept once, a world at rest kept nowhere', run('machine.store', r'^machine: [1-9][0-9]* halves asked for, [1-9][0-9]* kept, a world at rest kept nowhere$'), ['qbit.state', 'glean.nest'], needs=['m.cursor'], measures='worlds kept')
node('m.instruction', M, 'every operator comes in as an instruction through one pbit bank and one qbit page, and the same instruction read from its end takes it back', run('machine.instruction', r'^machine: [1-9][0-9]* instructions out and back, the root, the clock and the page returned$'), ['qbit.program', 'pbit.window', 'revertere.r14'], 'one instruction in', ['m.store'])
node('m.undo', M, 'undo is the law read from its end. no copy of the scene and no history is kept for it, at any depth of undo', run('machine.undo', r'^machine: [1-9][0-9]* operators undone to the byte with 0 bytes of history kept$'), ['glean.returns', 'revertere'], needs=['m.instruction'], measures='operators undone')
node('m.timeline', M, 'the timeline is crossed on its rungs: any frame is as near as any other, forward or back, and no cache is baked', run('machine.timeline', r'^machine: frame 10\^18 and back in [0-9]+ bytes, returned to the byte$'), ['glean.ladder', 'glean.phi'], needs=['m.instruction'])
node('m.sight', M, 'everything seen is a contact particle with an address. a pixel is an observer whose ray ends on particles: no shader, no mesh of triangles and no graphics card is asked', run('machine.sight', r'^machine: [0-9]+ observers met [0-9,]+ particles and 0 met none$'), ['glean.sight', 'glean.orbit'], 'one band of pixels out', ['m.store'])
node('m.touch', M, 'keys, pointers and tablets come in as they happen, and what they mean is a law', run('machine.touch', r'^machine: a touch in is [0-9]+ bytes, laid by a law and taken back$'), ['glean.returns'], 'one touch record in', ['m.instruction'])
node('m.files', M, 'a file read is laid into the nest by laws and a file written is read out of it: every byte of a .blend comes back as it went in', run('machine.files', r'^machine: [0-9]+ files read and written again, 0 bytes differ$'), ['glean.returns', 'qbit.state'], 'the file, at the boundary', ['m.store'])
node('m.held', M, 'a law is held against blender itself, case for case and slot for slot: blender is asked, what it answers is recorded, and the machine is asked again', run('machine.held', r'^machine: [1-9][0-9]* laws held against blender [0-9.]+ on [1-9][0-9]* cases, 0 differ$'), ['ledger'], needs=['m.whole'], measures='laws held')
node('m.alone', M, 'qblender stands alone: it is built from what glean printed and the machine, and nothing of the original c and c++ is compiled or linked', run('machine.alone', r'^machine: all [1-9][0-9]* items of blender stand as printed laws, built with 0 files of the original$'), ['glean.returns'], needs=['m.held'], measures='files of the original')
import hashlib
sha = lambda p: hashlib.sha256((HERE / p).read_bytes()).hexdigest()
pin = lambda *ps: {'pinned': {p: sha(p) for p in ps}}
Q = 'stack/qbit/nested'
if (HERE / 'stack.lock').exists():
    node('l.kernel', 'language', 'one theorem for every law: out and back is where it began. and one for every nested world: its cursor fits',
         [pin('stack/glean/step.lean'), {'theorem': 'stack/glean/step.lean', 'names': ['glean.cursor_bound', 'glean.returns', 'glean.back_back', 'glean.run_fits', 'glean.handed_still', 'glean.rests_return', 'glean.strung_nothing']}], ['glean.returns', 'glean.cursor', 'revertere'])
    node('l.speak', 'language', 'the language itself, held at its commit: worlds, the nest they reach, fns, laws that name what they are given, rungs, and the seal', pin('stack/glean/protocol.lean', 'stack/glean/speak.lean', 'stack/glean/graph.py', 'stack/glean/nest.h', 'stack/qbit/state.lean'), ['glean.returns', 'glean.nest', 'qbit.state'], needs=['l.kernel'])
    node('l.protocol', 'language', 'what a nest, a ladder and a sight are, each proved: a law in every world of a nest is a gate, ticks are crossed on rungs two ways, and an observer moves only what he keeps',
         {'theorem': 'stack/glean/protocol.lean', 'names': ['glean.nest', 'glean.ladder', 'glean.sight', 'glean.fib_ladder', 'glean.sight_orbit_injective']}, ['glean.nest', 'glean.ladder', 'glean.phi', 'glean.sight', 'glean.orbit'], needs=['l.kernel'])
    node('k.lock', 'stack', 'every file of the stack is the file its lock names, byte for byte, at the commit beside it', run('stack', r'^stack: [0-9]+ files, each the one its lock names$'), ['ledger'], measures='files')
    node('k.program', 'stack', 'the program theorem of qbit: any finite list of operations with inverses, at any depth, reads the same at every address and returns',
         {'theorem': f'{Q}/proofs/universal.lean', 'names': ['Universal.nested_program', 'Universal.read_run', 'Universal.run_rewind', 'Universal.run_restore', 'Universal.adjoint_twice']}, ['qbit.program'], needs=['l.speak'])
    node('k.window', 'stack', 'the window of pbit: progress, absolute addresses, order and rewind, for a stream of any length',
         {'theorem': 'stack/pbit/pbit_window.lean', 'names': ['pbit.window.window_progress', 'pbit.window.window_addresses', 'pbit.window.window_order', 'pbit.window.window_rewind']}, ['pbit.window'])
    node('k.runs', 'stack', "qbit's own runner, built here from the locked files, takes its programs out and back through one page and one bank",
         run('stack.journey', r'^stack: [0-9]+ programs out and back through one page of 4096 bytes and one bank of 237600, each returned$'), ['qbit.program', 'pbit.window'], 'what crosses the page is all that is ever erased', ['k.lock'], 'programs returned')
for key, items in F.items():
    fid = 'f.' + snake(key)
    node(fid, key, f'{key}: all {len(items)} that blender {inv["blender"]} has, each a law or a world of glean, and each held against blender itself',
         run('held.' + snake(key), '^' + re.escape(key) + f': {len(items)} of {len(items)} held against blender, 0 differ$'), ['ledger', 'glean.returns'], needs=['m.held'], measures='held of ' + str(len(items)))
    seen = set()
    for name, does, path, l in items:
        nid = fid + '.' + snake(name.split('_OT_')[-1] if '_OT_' in name else name)
        if nid in seen: continue
        seen.add(nid)
        if key in ('structs', 'datablocks'):
            node(nid, key, (does or name).rstrip('.').lower() if does else name, run(f'laid.{snake(key)}.{l}', '^' + re.escape(l) + r': [1-9][0-9]* of [1-9][0-9]* members that blender lays, each a register of the nest, 0 missing$'),
                 ['glean.cursor', 'qbit.state'], needs=['m.store'])
        else:
            node(nid, key, (does or name).rstrip('.').lower() if does else name, run(f'held.{snake(key)}.{l}', '^' + re.escape(l) + r': sealed, every slot blender gives it covered, held against blender on [1-9][0-9]* cases, 0 differ$'),
                 ['glean.returns'], needs=['m.held'])
g = {'schema': 'glean.graph.v1', 'name': 'qblender: blender, whole, written in glean',
     'says': ('qblender is a standalone blender written in glean. this graph is the whole of it and nothing less: every operator, node, modifier, constraint, datablock, struct, '
              'editor, format, render kernel and module that blender ' + inv['blender'] + ' registers in its own source has a node here, under the name blender gives it, with the law or world that is to '
              'stand for it. an operator is a law and undo is that law read from its end. the timeline is crossed on its rungs. what blender keeps is a nest of worlds. everything seen is '
              'a contact particle. each law is held against blender itself, on every slot blender gives its operator, until blender is no longer beneath it. no node says that it is done: the tool works that out from the files as they stand.'),
     'theorems': T, 'nodes': N}
(HERE / 'graph.json').write_text(json.dumps(g, indent=1, ensure_ascii=False) + '\n')
print(said)
if '--table' in sys.argv:
    for k, v in sorted(inv['counts'].items(), key=lambda kv: -kv[1]): print(f'| {k} | {v} |')
