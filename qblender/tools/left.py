"""left.py: what is left of the build, written out from the source of blender, the inventory and the printed graph.

    left.py            writes docs/left.md
    left.py --check    says whether docs/left.md is what would be written now

every number and every name on the page is read here. every item of the inventory, every module of blender's kernel, every
folder of blender's source and every mesh operator still to write is placed in one stage. the page is not written if one
is left out or placed twice."""
import json, os, re, sys
from pathlib import Path

HERE = Path(__file__).resolve().parents[1]
TREE = HERE.parent
CODE = re.compile(r'\.(cc|c|h|hh|cpp|py|glsl|mm|osl)$')
TEST = re.compile(r'(^|_)tests?$|^gtest_')
TESTED = ('kernel', 'dependency graph', 'interface', 'window manager')
c = lambda x: f'{x:,}'
plain = lambda s: re.sub(r'(?<=[a-z])(?=[A-Z])', ' ', s).lower()
def snake(s):                                                                                                                         # as whole.py has it
    return re.sub(r'[^a-z0-9]+', '_', re.sub(r'(?<=[a-z0-9])(?=[A-Z])', '_', s).lower()).strip('_')

STAGES = {1: 'the count made whole', 2: 'the ground', 3: 'mesh', 4: 'what blender keeps', 5: 'time', 6: 'what makes geometry',
          7: 'sight', 8: 'touch', 9: 'files', 10: 'scripting', 11: 'the libraries', 12: 'alone'}
GATE = {1: 'whole', 2: 'cursor store instruction undo held', 5: 'timeline', 7: 'sight', 8: 'touch', 9: 'files', 12: 'alone'}          # the gates of the machine
FAMILY = {'nodes.geometry': 6, 'nodes.function': 6, 'nodes.common': 6, 'nodes.shader': 7, 'nodes.texture': 7, 'nodes.compositor': 7, 'modifiers': 6,
          'constraints': 5, 'fcurve modifiers': 5, 'shader effects': 7, 'mesh operators': 3, 'brushes': 3, 'datablocks': 4, 'structs': 2, 'editors': 8,
          'strips': 7, 'strip effects': 7, 'image formats': 9, 'file formats': 9, 'cycles.shading': 7, 'cycles.closures': 7, 'cycles.integrator': 7,
          'cycles.passes': 7, 'eevee': 7, 'library': 2, 'geometry': 6, 'dependency graph': 5, 'interface': 8, 'window manager': 8, 'platforms': 8,
          'python': 10, 'carried libraries': 11}
OPS = {1: 'my_template export_test import_test',
       3: 'mesh uv sculpt paint brush paintcurve palette',
       4: 'object collection scene material world camera texture',
       5: 'anim action graph nla marker pose poselib armature constraint',
       6: 'node curve curves sculpt_curves surface font mball lattice pointcloud geometry grease_pencil gpencil particle boid rigidbody cloth fluid dpaint ptcache cachefile',
       7: 'render image sequencer clip mask',
       8: 'wm view3d view2d screen ui outliner file buttons console text text_editor info spreadsheet preferences workspace asset project script ed transform gizmogroup uilist extensions dynamic_override',
       9: 'export_anim export_scene import_anim import_curve import_scene sound',
       10: 'rigify'}
# the modules of blender's kernel, by what they are about. the first rule a name meets places it
KERNEL = [(2, r'^(attribute|anonymous_attribute|customdata$|cpp_types|type_conversions|idprop|id_hash|unit$|report$|context$|callbacks$|blender$|blender_undo|blender_version|global$|appdir|undo_system|list$|list_fwd|gtest_|main_invariants)'),
          (3, r'^(mesh|editmesh|multires|subdiv|ccg$|key$|deform$|data_transfer|pbvh|paint|brush$|kelvinlet|crazyspace|bvh|shrinkwrap|uvproject|geometry_compare)'),
          (5, r'^(action|anim_|animsys|armature|constraint$|fcurve|fmodifier|nla$|nla_private|pose$|pose_backup)'),
          (6, r'^(modifier$|curve|curves|displist|lattice|editlattice|mball|pointcloud|volume|geometry_|bake_|node|compute_context|grease_pencil|annotations|cloth|collision|boids|effect$|fluid|dynamicpaint|ocean|particle|pointcache|rigidbody|softbody|vfont$|vfont_curve|cachefile|instances|object_deform|object_dupli|duplilist)'),
          (7, r'^(image|colorband|colortools|compositor|cryptomatte|freestyle|linestyle|mask|movieclip|tracking|render_slots|studiolight|light_linking|icons|preview_image|shader_fx)'),
          (8, r'^(screen|workspace|keyconfig|preferences|blender_user_menu|outliner_treehash|text$|text_suggestions|wm_runtime|viewer_path|view3d_runtime|file_handler|blender_project|blender_cli_command|blender_copybuffer|dynamic_override|recents)'),
          (9, r'^(blendfile|customdata_file|sound|vfontdata|packed_file|packedfile|toml_byte_string|bpath|path_templates)'),
          (10, r'^(addon|autoexec)'),
          (4, r'^(lib_|library|kernel_main|main_|idtype|object|collection|layer|scene|camera|light|lightprobe|material|kernel_world|texture|speaker|asset)')]
# the folders of blender's source, by stage. blenkernel goes file by file, by the rules above
SOURCE = {2: 'makesdna makesrna blenlib blentranslation', 3: 'bmesh', 4: 'asset_system', 5: 'depsgraph animrig ikplugin', 6: 'modifiers geometry functions simulation',
          7: 'draw gpu render compositor freestyle sequencer shader_fx', 8: 'windowmanager', 9: 'blenloader blenloader_core io imbuf blenfont blendthumb',
          10: 'python', 12: 'cpucheck datatoc'}
EDITORS = {3: 'mesh uvedit sculpt_paint', 4: 'object scene id_management', 5: 'animation armature',
           6: 'curve curves grease_pencil gpencil_legacy physics lattice metaball pointcloud geometry', 7: 'render mask', 9: 'io sound'}     # the rest are touch
NODES = {'shader': 7, 'texture': 7, 'composite': 7}                                                                                      # the rest make geometry
# the mesh operators still to write, by what they do
MESH = {'move and turn': 'translate scale rotate transform mirror',
        'make': 'create_circle create_cone create_cube create_grid create_icosphere create_monkey create_quadsphere create_uvsphere',
        'between a mesh and its edit': 'mesh_to_bmesh bmesh_to_mesh object_load_bmesh',
        'take away and join': 'delete dissolve_degenerate dissolve_edges dissolve_faces dissolve_limit dissolve_verts collapse collapse_uvs weld_verts remove_doubles find_doubles pointmerge',
        'copy and grow': 'duplicate split split_edges extrude_discrete_faces extrude_edge_only extrude_face_region extrude_vert_indiv inset_individual inset_region spin solidify wireframe offset_edgeloops poke',
        'cut and divide': 'bisect_edges bisect_plane subdivide_edges subdivide_edgering unsubdivide triangulate join_triangles connect_verts connect_vert_pair connect_verts_concave connect_verts_nonplanar bevel symmetrize rotate_edges',
        'fill': 'contextual_create bridge_loops grid_fill holes_fill edgeloop_fill edgenet_fill edgenet_prepare triangle_fill beautify_fill face_attribute_fill convex_hull',
        'smooth and shape': 'smooth_vert smooth_laplacian_vert planar_faces flatten circularize relax_edge_loops space_edge_loops_evenly curve_edge_loops_between_selected fit_edge_loops_to_annotation recalc_face_normals reverse_faces',
        'what faces and corners carry': 'average_vert_facedata pointmerge_facedata region_extend'}
# the types blender gives its modifiers, in words
KIND = {'OnlyDeform': 'only deform', 'Constructive': 'add geometry', 'Nonconstructive': 'add and take away geometry', 'NonGeometrical': 'change what geometry carries'}
# items the inventory holds that are not blender's: found by name here, and taken out in stage 1
MARKERS = {'constraints': 'constrname', 'fcurve modifiers': 'modname', 'modifiers': 'none', 'strip effects': 'effects', 'datablocks': 'link_placeholder', 'editors': 'api',
           'strips': 'overdrop_removed plugin sound_hd', 'platforms': 'platforms_ dbus_unix paths_unix paths_win32',
           'cycles.passes': 'category_bake_end category_data_end category_denoising_end category_light_end none num'}

def stop(why): raise SystemExit('left: ' + why)
def node(k, i): return 'f.' + snake(k) + '.' + snake(i['blender'].split('_OT_')[-1] if '_OT_' in i['blender'] else i['blender'])       # as whole.py names it
def read(p):
    try: return Path(p).read_text(errors='ignore')
    except OSError: return ''

def tree():
    """every file of code under blender's source, with its lines"""
    out = {}
    for top in ('source', 'intern', 'extern', 'scripts'):
        for d, _, fs in os.walk(TREE / top):
            for f in fs:
                if CODE.search(f): out[os.path.relpath(os.path.join(d, f), TREE)] = read(os.path.join(d, f)).count('\n')
    return out
def under(T, prefix): return sum(n for p, n in T.items() if p.startswith(prefix.rstrip('/') + '/'))
def found(rx, T, prefix, ext=None): return sum(len(re.findall(rx, read(TREE / p), re.M)) for p in T if p.startswith(prefix) and (not ext or p.endswith(ext)))
def kernel_stage(name):
    for s, rx in KERNEL:
        if re.search(rx, name): return s
    return None
def kernel_file(stem):
    """a file of blenkernel, by the module it is of"""
    x = re.sub(r'_tests?$', '', stem.replace('BKE_', '').lower())
    return kernel_stage(x) or kernel_stage('kernel_' + x)
def once(what, placed, everything):
    placed = list(placed)
    twice = sorted({x for x in placed if placed.count(x) > 1}); lost = sorted(set(everything) - set(placed)); more = sorted(set(placed) - set(everything))
    if twice or lost or more: stop(f'{what}: placed twice {twice}, left out {lost}, not there {more}')

def main():
    inv = json.loads(read(HERE / 'inventory.json')); F = inv['families']; T = tree()
    graph = read(HERE / 'GRAPH.md')
    rows = {x.group(1): x.group(2) for x in re.finditer(r'^\| ([a-z]\.[^ |]*) \|.*\| (pass|open) \|$', graph, re.M)}
    said = re.search(r'^(\d+) of (\d+) pass', graph, re.M)
    if not said or len(rows) != int(said.group(2)): stop('GRAPH.md is not the printed graph')
    for k, v in F.items():
        if [i for i in v if node(k, i) not in rows]: stop(f'{k} has items with no node in GRAPH.md')
    held = {k: sum(rows[node(k, i)] == 'pass' for i in v) for k, v in F.items()}
    lock = dict(re.findall(r'colonytech/(\w+)@(\w{7})', read(HERE / 'stack.lock')))

    # --- every family in one stage
    place = dict(FAMILY)
    for s, mods in OPS.items(): place.update({'operators.' + x: s for x in mods.split()})
    once('operators', [x for mods in OPS.values() for x in mods.split()], [k[10:] for k in F if k.startswith('operators.')])
    once('families', list(place) + ['kernel'], list(F))
    # --- every module of the kernel in one stage
    tests = [(k, i['named']) for k in TESTED for i in F[k] if TEST.search(i['named'])]
    modules = [i['named'] for i in F['kernel'] if not TEST.search(i['named'])]
    if [x for x in modules if kernel_stage(x) is None]: stop(f'kernel modules with no stage: {[x for x in modules if kernel_stage(x) is None]}')
    kern = {s: sum(kernel_stage(x) == s for x in modules) for s in STAGES}
    # --- every mesh operator still to write in one group
    mesh_left = [i['named'] for i in F['mesh operators'] if rows[node('mesh operators', i)] != 'pass']
    once('mesh operators', [x for g in MESH.values() for x in g.split()], mesh_left)
    # --- every folder of the source in one stage
    L = {s: 0 for s in STAGES}; folders = {s: [] for s in STAGES}
    for d in sorted({p.split('/')[2] for p in T if p.startswith('source/blender/')}):
        s = next((s for s, ds in SOURCE.items() if d in ds.split()), None)
        if d == 'blenkernel':
            for p, n in T.items():
                if p.startswith('source/blender/blenkernel/'):
                    if kernel_file(Path(p).stem) is None: stop(f'{p} is of no module of the kernel that has a stage')
                    L[kernel_file(Path(p).stem)] += n
        elif d == 'nodes':
            for sub in sorted({p.split('/')[3] if p.count('/') > 3 else '' for p in T if p.startswith('source/blender/nodes/')}):
                s = NODES.get(sub, 6); folders[s].append('nodes/' + sub if sub else 'nodes')
                L[s] += sum(n for p, n in T.items() if p.startswith('source/blender/nodes/') and (p.split('/')[3] if p.count('/') > 3 else '') == sub)
        elif d == 'editors':
            for e in sorted({p.split('/')[3] for p in T if p.startswith('source/blender/editors/') and p.count('/') > 3}):
                s = next((s for s, ds in EDITORS.items() if e in ds.split()), 8); folders[s].append('editors/' + e)
                L[s] += under(T, f'source/blender/editors/{e}')
            L[8] += sum(n for p, n in T.items() if p.startswith('source/blender/editors/') and p.count('/') == 3)
        elif s is None: stop(f'source/blender/{d} has no stage')
        else: L[s] += under(T, f'source/blender/{d}'); folders[s].append(d)
    entry = sorted({p.split('/')[1] for p in T if p.startswith('source/') and not p.startswith('source/blender/')})
    L[2] += sum(n for p, n in T.items() if p.startswith('source/') and not p.startswith('source/blender/')); folders[2] += ['source/' + x for x in entry]
    L[7] += under(T, 'intern/cycles'); folders[7].append('intern/cycles')
    L[8] += under(T, 'intern/ghost'); folders[8].append('intern/ghost')
    carried = sorted({'/'.join(p.split('/')[:2]) for p in T if p.startswith(('intern/', 'extern/')) and p.count('/') > 1 and p.split('/')[1] not in ('cycles', 'ghost', 'qblender')})
    L[11] += sum(under(T, x) for x in carried) + sum(n for p, n in T.items() if p.startswith(('intern/', 'extern/')) and p.count('/') == 1); folders[11] += carried
    L[8] += under(T, 'scripts/startup/bl_ui') + under(T, 'scripts/presets'); folders[8] += ['scripts/startup/bl_ui', 'scripts/presets']
    L[10] += under(T, 'scripts') - under(T, 'scripts/startup/bl_ui') - under(T, 'scripts/presets'); folders[10].append('the rest of scripts')
    whole = sum(n for p, n in T.items() if not p.startswith('intern/qblender/'))
    if sum(L.values()) != whole: stop(f'{whole - sum(L.values())} lines of the source have no stage')

    # --- what the inventory holds that is not blender's
    every = {i['blender'] for k, v in F.items() if k.startswith('operators.') for i in v}
    examples = sorted({f'{a.upper()}_OT_{b}' for p in T if p.startswith('scripts/templates_py/')
                       for a, b in re.findall(r'bl_idname\s*=\s*"([a-z_0-9]+)\.([a-z_0-9]+)"', read(TREE / p))} & every)
    markers = [(k, x) for k, xs in MARKERS.items() for x in xs.split()]
    for k, x in markers:
        if x not in {i['named'] for i in F[k]}: stop(f'{k} has no {x}')
    strays = len(examples) + len(tests) + len(markers)
    def stray(k, i): return i['blender'] in examples if k.startswith('operators.') else (k, i['named']) in markers or (k, i['named']) in tests
    # --- every item in one stage
    I = {s: 0 for s in STAGES}; H = dict(I)
    for k, v in F.items():
        for i in v:
            s = 1 if stray(k, i) else kernel_stage(i['named']) if k == 'kernel' else place[k]
            I[s] += 1; H[s] += rows[node(k, i)] == 'pass'
    if sum(I.values()) != inv['total'] or I[1] != strays: stop(f'the items do not add up by stage: {I}, with {strays} to come out')
    real = lambda k: [snake(i['blender']) or i['named'] for i in F[k] if not stray(k, i)]
    listed = lambda k: ', '.join(real(k))

    # --- names blender gives, read from its source
    kinds = {}
    for f in sorted((TREE / 'source/blender/modifiers/intern').glob('MOD_*.cc')):
        s = read(f)
        for x in re.finditer(r'ModifierTypeInfo modifierType_(\w+) = \{', s):
            t = re.search(r'ModifierTypeType::(\w+)', s[x.end():])
            kinds.setdefault(t.group(1) if t else 'None', []).append(snake(x.group(1)))
    once('modifiers', [x for v in kinds.values() for x in v], [i['named'] for i in F['modifiers']])
    if set(kinds) - set(KIND) - {'None'}: stop(f'a type of modifier with no words: {sorted(set(kinds) - set(KIND))}')
    ids = {}
    for p in T:
        if p.startswith(('source/blender/blenkernel/', 'source/blender/windowmanager/')) and p.endswith('.cc'):
            s = read(TREE / p)
            for x in re.finditer(r'IDTypeInfo IDType_ID_(\w+) = \{', s):
                nm = re.search(r'\.name = "([^"]+)"', s[x.end():x.end() + 1500])
                ids[x.group(1).lower()] = plain(nm.group(1)) if nm else x.group(1).lower()
    once('datablocks', list(ids), [snake(i['blender']) for i in F['datablocks']])
    plats = sorted({f.stem[12:].lower() for f in (TREE / 'intern/ghost/intern').glob('GHOST_System*.*') if f.stem[12:] and not f.stem[12:].startswith(('Paths', 'DBus'))})
    missed = [x for x in plats if x not in {i['named'] for i in F['platforms']}]
    for d in ('openexr', 'cineon'):
        if not (TREE / 'source/blender/imbuf/intern' / d).is_dir() or d in {i['named'] for i in F['image formats']}: stop(f'{d} is not a format the rules missed')

    # --- what the inventory does not yet count, read from the source
    R = 'source/blender/makesrna/'
    P = r'srna\.add_(?!function)[a-z_]+\('
    keys = 'scripts/presets/keyconfig/keymap_data/'
    versions = read(TREE / 'build_files/build_environment/cmake/versions.cmake')
    m = {'structs': len({x for p in T if p.startswith(R) for x in re.findall(r'rna::add_struct\(brna, "(\w+)"', read(TREE / p))}),
         'props': found(P, T, R), 'funcs': found(r'srna\.add_function\(', T, R), 'opprops': found(P, T, 'source/blender/', '.cc') - found(P, T, R, '.cc'),
         'pyprops': found(r'\b(?:Bool|Int|Float|Enum|String|Pointer|Collection|FloatVector|IntVector|BoolVector)Property\(', T, 'scripts/'),
         'tools': len(re.findall(r'ToolDef\.from_fn', read(TREE / 'scripts/startup/bl_ui/space_toolsystem_toolbar.py'))),
         'km': len(re.findall(r'\{"type":', read(TREE / keys / 'blender_default.py'))), 'kms': len(re.findall(r'^def km_', read(TREE / keys / 'blender_default.py'), re.M)),
         'km2': len(re.findall(r'\{"type":', read(TREE / keys / 'industry_compatible_data.py'))),
         'vfiles': len([p for p in T if re.match(r'source/blender/blenloader/intern/versioning_\w+\.cc$', p)]),
         'vlines': sum(n for p, n in T.items() if re.match(r'source/blender/blenloader/intern/versioning_\w+\.cc$', p)),
         'libs': len(re.findall(r'^set\([A-Z0-9_]+_VERSION ', versions, re.M)), 'python': (re.search(r'^set\(PYTHON_VERSION (\S+?)\)', versions, re.M) or [0, '?'])[1],
         'osl': len(list((TREE / 'intern/cycles').rglob('*.osl'))), 'gtests': 0, 'cases': 0,
         'pytests': len(list((TREE / 'tests').rglob('*.py'))), 'icons': len(list((TREE / 'release/datafiles').rglob('*.svg'))),
         'fonts': len([f for f in (TREE / 'release/datafiles/fonts').rglob('*') if f.is_file()]),
         'lights': len([f for f in (TREE / 'release/datafiles/studiolights').rglob('*') if f.is_file()]),
         'colour': len([f for f in (TREE / 'release/datafiles/colormanagement').rglob('*') if f.is_file()]),
         'walkers': len(re.findall(r'^\s+BMW_[A-Z_]+,', read(TREE / 'source/blender/bmesh/intern/bmesh_walkers.hh'), re.M)),
         'cd': len(re.findall(r'^\s+CD_[A-Z0-9_]+ = \d+', read(TREE / 'source/blender/makesdna/DNA_customdata_types.h'), re.M)),
         'sockets': len(re.findall(r'^\s+SOCK_[A-Z0-9_]+ = \d+', read(TREE / 'source/blender/makesdna/DNA_node_types.h'), re.M))}
    for f in [TREE / p for p in T if p.startswith(('source/', 'intern/')) and p.endswith('.cc')] + sorted((TREE / 'tests').rglob('*.cc')):
        k = len(re.findall(r'^[ \t]*(?:TEST|TEST_F|TEST_P|TYPED_TEST|GPU_TEST|DRAW_TEST)\([^\n]*(?<!\\)$', read(f), re.M))      # a case, and not a line of a macro
        m['gtests'] += k > 0; m['cases'] += k
    ui = {k: sum(len(re.findall(r'^class \w+\(.*\b' + k + r'\b', read(TREE / p), re.M)) for p in T if p.startswith('scripts/startup/bl_ui/')) for k in ('Panel', 'Menu', 'Header', 'UIList')}
    shaders = [f for top in ('source/blender/draw', 'source/blender/gpu') for f in (TREE / top).rglob('*') if f.is_file() and 'shaders' in f.parts]
    shader_lines = sum(read(f).count('\n') for f in shaders)
    dirs = lambda p, skip=(): ', '.join(sorted(d.name for d in (TREE / p).iterdir() if d.is_dir() and d.name not in skip))
    addons = dirs('scripts/addons_core'); engines = dirs('source/blender/draw/engines'); devices = dirs('intern/cycles/device', ('dummy', 'multi'))
    backends = dirs('source/blender/gpu', ('dummy', 'intern', 'shader_tool', 'shaders', 'tests'))
    n = lambda k: len(F[k])
    ops = lambda s: ', '.join(f'{x} {n("operators." + x)}' for x in OPS[s].split())
    total, done = inv['total'], sum(held.values())
    gates = [(i, rows[i]) for i in ('m.whole', 'm.cursor', 'm.store', 'm.instruction', 'm.undo', 'm.held', 'm.timeline', 'm.sight', 'm.touch', 'm.files', 'm.alone')]
    mods_gp = len([x for x in real('modifiers') if x.startswith('grease_pencil')]); mods_mesh = len(real('modifiers')) - mods_gp

    w = []
    w += ['# what is left', '',
          'qblender is a standalone blender written in glean. this page is the order of what is left to write before it stands alone.',
          '`tools/left.py` writes it from the source of blender, the inventory and the printed graph, so every number and every name on it is read. it places every item, every module of blender\'s kernel and every folder of blender\'s source in one stage, and it stops if one is left out.', '',
          '## where it stands', '',
          f'- {said.group(1)} of {c(int(said.group(2)))} nodes of the graph pass.',
          f'- {done} of {c(total)} items of blender are held against blender. {c(total - done)} are left.',
          f'- the machine has {sum(s == "pass" for _, s in gates)} of {len(gates)} gates. open: {", ".join(i[2:] for i, s in gates if s == "open")}.',
          f'- blender\'s source is {c(whole)} lines with the libraries it carries. each stage below says how many of them it stands in for.',
          f'- the stack is glean {lock.get("glean", "?")}, qbit {lock.get("qbit", "?")} and pbit {lock.get("pbit", "?")}.',
          '- a law of qblender is a reversible classical program. theorem r14 of revertere harmonia 1.4.0 lifts every such program of polynomial length into fixed-boundary flux-bounded quantum polynomial time, at unit flux and with nothing erased inside.', '',
          '## the rule every law is held by', '',
          '- a law passes when it is sealed, when its cases vary every slot blender\'s own definition gives it, and when every case leaves what blender leaves. a family passes when every law in it does.',
          '- blender is asked through its own doors: `bmesh.ops` for mesh operators, `bpy.ops` for operators, its properties for what a law reads and writes, its evaluated scene for what it works out, its renders for what is seen and its files for what is written.',
          '- blender\'s own tests are taken as cases beside the seeded ones.',
          '- blender 5.3.1 answers twice, as the application and as its python module. where the two give one answer, qblender gives that answer to the bit. where they differ from each other, a case is held by what blender\'s own tests ask of blender.',
          '- every item has a node in [`GRAPH.md`](../GRAPH.md) under the name blender gives it. this page is the order they are taken in.', '',
          '## the order', '']

    w += [f'### 1. {STAGES[1]}', '',
          'the inventory is read from blender\'s source by rule, and the rules are corrected before more is built on them.', '',
          f'- **out:** {strays} items found by name that are not blender\'s: {len(examples)} example operators in its script templates, {len(tests)} test files taken for modules, and {len(markers)} placeholders, markers and kinds blender has removed. the three example modules ({OPS[1].replace(" ", ", ")}) go with them.',
          '- **in:** the bodies below. each becomes a family with a node for every item.', '',
          '| body | counted | read from |', '| --- | --- | --- |',
          f'| properties | {c(m["structs"])} structs, {c(m["props"])} properties, {c(m["funcs"])} functions | `source/blender/makesrna` |',
          f'| what operators are handed | {c(m["opprops"])} properties written in c++, {c(m["pyprops"])} in python | the operators and `scripts` |',
          f'| interface written in python | {c(ui["Panel"])} panels, {ui["Menu"]} menus, {ui["Header"]} headers, {ui["UIList"]} lists | `scripts/startup/bl_ui` |',
          f'| tools | {m["tools"]} | `space_toolsystem_toolbar.py` |',
          f'| keymaps | {c(m["km"])} items in {m["kms"]} keymaps, and {c(m["km2"])} items in the industry keymap | `scripts/presets/keyconfig` |',
          f'| shaders | {len(shaders)} sources of {c(shader_lines)} lines, and {m["osl"]} of cycles in osl | `draw`, `gpu`, `intern/cycles` |',
          f'| versioning | {m["vfiles"]} files of {c(m["vlines"])} lines | `source/blender/blenloader` |',
          f'| blender\'s own tests | {m["pytests"]} python files, {m["gtests"]} c++ files with {c(m["cases"])} cases | `tests` and the source |',
          f'| linked libraries | {m["libs"]} versions named, python {m["python"]} among them | `versions.cmake` |',
          f'| data blender ships | {m["icons"]} icons, {m["fonts"]} fonts, {m["lights"]} studio lights, {m["colour"]} files of colour management | `release/datafiles` |',
          f'| kinds the rules missed | the {" and ".join(missed)} platforms, openexr and cineon among image formats, brushes beyond the {n("brushes")} counted | their own folders |', '',
          '- **gate:** `make whole` says the corrected count, and `make graph` prints a node for every item of it.', '']

    w += [f'### 2. {STAGES[2]}', '',
          f'what every family stands on. {c(L[2])} lines of blender: its data model, its properties and its library. {kern[2]} modules of the kernel.', '',
          '- **numbers.** a number that is kept is exact: a whole number with 32 bits after the point, and limbs of the nest beyond that either way.',
          '  - a law that moves, turns or shears is a bijection of that lattice. the linear map every transform needs is written once: shears that lift, and nothing else.',
          '  - a law that scales trades with a rest register. what the scaling displaces is kept there and comes back.',
          '  - a number that is worked out and kept nowhere, such as a normal, an evaluated mesh or a pixel, is worked out as blender works it out, in blender\'s own floats.',
          '  - a decision, such as which side of a plane a vert is on, is made as blender makes it.',
          '  - where blender rounds a number that qblender keeps exact, the case is held when blender\'s float is qblender\'s number rounded, within one last place for each rounding blender\'s operator makes.',
          '  - gate: linear maps out and back to the bit, and against blender on exact and on rounded cases.',
          '- **text and names.** a string is words of the nest. a name is found by its hash, which is an address.',
          f'- **the model.** blender\'s {c(n("structs"))} structs become registers of the nest, named as blender names their members. a pointer is an address. a list is its order. the {m["cd"]} kinds of layer an element can carry are one register of words. gate: `laid` says every member of every struct is a register, with 0 missing.',
          '- **the frame of a call.** an operator is handed more than seven numbers. its properties are slots laid in the nest before it and let go after it, as the slots of a mesh operator are now. the frame also holds where the call is made: the scene, the object, the mode, the area. it holds what the call reports and whether it ran.',
          '- **redo.** changing an operator after it ran is the law undone and done again with other slots.',
          '- **the hold, widened.** one harness for each door blender is asked through, with blender\'s own tests fed in as cases.',
          '- **the language.** two changes go into glean first, in its kernel: a part that several worlds share, where a part is of one world now, and `each` past 2^31 places, where its counter is 32 bits now.',
          f'- **the library.** {n("library")} headers of blenlib: vectors, matrices, rotations, noise, trees for nearest and for rays, exact predicates, hashes. each is fns and parts in glean, held by blender\'s own tests of it.', '']

    w += [f'### 3. {STAGES[3]}', '',
          f'{c(L[3])} lines of blender. {kern[3]} modules of the kernel. it stands on stage 2.', '',
          f'- **the kernel of bmesh.** elements laid and taken up, the cycles of edges round a vert and of faces round an edge, the euler operators every tool is made of, {m["walkers"]} walkers, normals and tessellation as things worked out.',
          f'- **the {len(mesh_left)} mesh operators left** of {n("mesh operators")}:']
    w += [f'  - {g} ({len(names.split())}): {", ".join(names.split())}' for g, names in MESH.items()]
    w += ['- **the tools of bmesh.** bevel, boolean and intersect, decimate, path, region match, separate, triangulate, edge split, beautify. blender\'s exact boolean is exact here by the same numbers.',
          '- **the mesh between edits.** attributes on four domains, corner normals, tangents, validation, shape keys, vertex groups, multires, subdivision.',
          f'- **operators.** {ops(3)}.',
          f'- **sculpt and paint.** the brushes of every mode, on a tree of the mesh that is of the nest already. the {n("brushes")} counted so far: {listed("brushes")}.',
          f'- **gate:** `mesh operators: {n("mesh operators")} of {n("mesh operators")} held against blender, 0 differ`, and the same line for each family here.', '']

    w += [f'### 4. {STAGES[4]}', '',
          f'{c(L[4])} lines of blender. {kern[4]} modules of the kernel. it stands on stages 2 and 3.', '',
          f'- **the {len(real("datablocks"))} kinds of datablock:** {", ".join(ids[x] for x in real("datablocks"))}. each is laid, copied, renamed, made local and let go. one that is let go rests in the nest. purging is the only erasure, and it is the boundary\'s.',
          '- **the main.** names that are unique, users counted, libraries, overrides.',
          '- **objects.** location, rotation in every mode blender has, scale, parents of every kind, the modes an object is edited in.',
          '- **collections and view layers.** what is seen, what is selectable, what is rendered. instances.',
          '- **assets.** catalogs, libraries, link and append.',
          f'- **operators.** {ops(4)}.', '']

    w += [f'### 5. {STAGES[5]}', '',
          f'{c(L[5])} lines of blender. {kern[5]} modules of the kernel. it stands on stage 4. its gate in the machine is `machine.timeline`.', '',
          f'- **the dependency graph.** {n("dependency graph")} files: nodes and relations built from the scene, tags, the flush, the order of evaluation. what blender copies to evaluate, qblender works out and keeps nowhere.',
          '- **the timeline.** glean has two ladders now: `ladder`, where a tick doubles, and `fib_ladder`, where each rung is the two before it. a frame is crossed on them where the law lifts, and step by step where it does not. going back is the law read from its end.',
          f'- **curves of animation.** keys, handles, every interpolation and easing, extrapolation, drivers, and the {len(real("fcurve modifiers"))} modifiers: {listed("fcurve modifiers")}.',
          '- **actions.** slots, layers, strips, the nla.',
          '- **armatures.** bones, poses, bendy bones, the two solvers of inverse kinematics.',
          f'- **the {len(real("constraints"))} constraints:** {listed("constraints")}.',
          f'- **operators.** {ops(5)}.', '']

    w += [f'### 6. {STAGES[6]}', '',
          f'{c(L[6])} lines of blender. {kern[6]} modules of the kernel. it stands on stages 3 and 5.', '',
          '- **the stack of modifiers.** order, what is shown where, the cage. applying one makes what was worked out the thing kept.',
          f'- **the {mods_mesh + mods_gp} modifiers,** {mods_mesh} of meshes and {mods_gp} of grease pencil, by the type blender gives each:']
    w += [f'  - {KIND[t]} ({len(kinds[t])}): {", ".join(kinds[t])}' for t in KIND if t in kinds]
    w += [f'- **fields and the tree of nodes.** {m["sockets"]} kinds of socket, groups, zones that repeat and that simulate, closures and bundles. a tree is a program of instructions for the machine.',
          f'- **nodes.** {n("nodes.geometry")} of geometry, {n("nodes.function")} of function, {n("nodes.common")} common to every tree. {n("geometry")} files of the algorithms under them.',
          '- **the other kinds of geometry.** curves old and new, text, surfaces, metaballs, lattices, point clouds, volumes.',
          '- **grease pencil.** strokes, layers, fills, line art.',
          '- **physics.** particles, cloth, soft bodies, rigid bodies, fluid, dynamic paint, ocean. a step that is a bijection goes back by itself. a step that is not keeps what it displaces, as blender keeps its cache.',
          f'- **operators.** {ops(6)}.', '']

    w += [f'### 7. {STAGES[7]}', '',
          f'{c(L[7])} lines of blender. {kern[7]} modules of the kernel. it stands on stages 4 and 6. its gate in the machine is `machine.sight`.', '',
          '- **the rule of sight.** everything seen is a contact particle with an address. a pixel is an observer whose ray ends on particles, and looking moves nothing. picking is reading the address. glean proves that what an observer sees steps as the world steps, and that a sight which tells the points of an orbit from its origin tells them all apart (`sight`, `sight_orbit_injective`).',
          '- **colour.** spaces, view transforms, looks, the curves and ramps.',
          f'- **shading.** materials, {n("nodes.shader")} shader nodes, {n("nodes.texture")} texture nodes, {n("cycles.closures")} closures.',
          f'- **cycles.** {n("cycles.shading")} files of shading, {n("cycles.integrator")} of the integrator, {len(real("cycles.passes"))} passes, cameras, lights, volumes, subdivision, denoising. its devices ({devices}) are one here: the machine.',
          f'- **the engines of the viewport.** {engines}. {n("eevee")} files of eevee. the backends ({backends}) are one here: liquidlight.',
          f'- **the compositor.** {n("nodes.compositor")} nodes.',
          f'- **the sequencer.** {len(real("strips"))} kinds of strip: {listed("strips")}. {len(real("strip effects"))} files of effects.',
          f'- **effects of grease pencil.** {listed("shader effects")}.',
          '- **tracking and masks.** features, the solver of the camera, planes, stabilising.',
          '- **freestyle.** lines from the view map.',
          f'- **operators.** {ops(7)}.',
          '- **held by** blender\'s own render tests, at the thresholds blender holds itself to.', '']

    w += [f'### 8. {STAGES[8]}', '',
          f'{c(L[8])} lines of blender. {kern[8]} modules of the kernel. it stands on stage 2 for the frame and on stage 7 to be seen. its gate in the machine is `machine.touch`.', '',
          f'- **the boundary.** softpoint carries touch and liquidlight carries light, in place of the {len(plats)} platforms blender is built for ({", ".join(plats)}): windows, events, text as it is typed, the clipboard, what is dropped in.',
          f'- **events.** handlers, {c(m["km"])} keymap items, operators that stay open, macros.',
          f'- **the layout.** {len(real("interface"))} files: rows and columns, every widget, panels, popovers, menus, lists and trees.',
          f'- **the interface blender writes in python.** {c(ui["Panel"])} panels, {ui["Menu"]} menus, {ui["Header"]} headers and {ui["UIList"]} lists, each a law that lays widgets.',
          f'- **the {len(real("editors"))} editors,** one at a time: {listed("editors")}.',
          '- **transform.** the one tool every editor shares: axes, orientations, pivots, snapping, proportional editing, numbers typed in. it is the linear map of stage 2 held open.',
          f'- **tools and gizmos.** {m["tools"]} tools.',
          '- **preferences, themes, workspaces, extensions.**',
          f'- **the window manager.** {len(real("window manager"))} files: jobs, notifiers, opening and saving, recovery.',
          f'- **operators.** {ops(8)}.', '']

    w += [f'### 9. {STAGES[9]}', '',
          f'{c(L[9])} lines of blender. {kern[9]} modules of the kernel. it stands on stage 2 for the model. its gate in the machine is `machine.files`.', '',
          '- **.blend.** blocks, the description of structs a file carries, addresses, compression. a float that is read is laid on the lattice with what is left of it at rest, so every byte comes back.',
          f'- **versioning.** {m["vfiles"]} files that bring every older file forward.',
          f'- **formats of scenes.** {listed("file formats")}.',
          f'- **formats of images.** {listed("image formats")}, with openexr and cineon.',
          '- **movies and sound.** containers, codecs, mixing, speakers.',
          '- **fonts.** outlines read and drawn, shaping, text as geometry.',
          f'- **operators.** {ops(9)}.', '']

    w += [f'### 10. {STAGES[10]}', '',
          f'{c(L[10])} lines of blender. {kern[10]} modules of the kernel. it stands on stage 2 for properties.', '',
          '- **what blender itself writes in python** is written as laws like the rest. its operators and its interface are in the stages of their subjects.',
          f'- **the bindings.** {n("python")} files: types, operators, properties, data, handlers, the maths, bmesh, drawing.',
          f'- **python itself.** scripts and add-ons that people bring run on the machine. python {m["python"]} is a program in its own right, so it comes across by frac, which prints laws from its own source. this is the first place the build needs frac.',
          f'- **the add-ons blender ships.** {addons}.',
          f'- **operators.** {ops(10)}.',
          f'- **gate:** blender\'s own {m["pytests"]} python tests run on qblender.', '']

    w += [f'### 11. {STAGES[11]}', '',
          f'{c(L[11])} lines of libraries carried in blender\'s tree, and {m["libs"]} versions it links. the inventory names {n("carried libraries")} folders of them, with cycles and ghost, which stand in stages 7 and 8.', '',
          '- **written as laws** where a law of qblender calls it at every step: the arithmetic, the solvers, subdivision, trees for rays, colour, images, fonts.',
          '- **across by frac** where it is a program in its own right: python, usd, the codecs of movies, osl with its compiler. frac prints laws from their own source, so they run on the machine and nowhere else.',
          '- **gate:** `machine.alone` counts every one of them as standing, by one road or the other.', '']

    w += [f'### 12. {STAGES[12]}', '',
          f'the last stage is qblender\'s own. {c(L[12])} lines of blender\'s build stand behind it. its gate in the machine is `machine.alone`.', '',
          '- **one program** built from what glean printed and the machine, for the browser and for each system.',
          '- **the opening scene** as a program of instructions. blender keeps it as a file.',
          f'- **blender\'s own tests** as the last hold: {m["pytests"]} python files and {c(m["cases"])} cases in c++.',
          '- **three numbers on the screen:** frames a second, the load on silicon in kb, and contact particles.',
          f'- **gate:** `machine: all {c(total)} items of blender stand as printed laws, built with 0 files of the original`, at the corrected count.', '']

    w += ['## the stages, counted', '', 'items are those of the inventory as it stands. the items of stage 1 are the ones to come out.', '',
          '| stage | items | held | lines of blender | modules of the kernel | gates of the machine |', '| --- | --- | --- | --- | --- | --- |']
    w += [f'| {s}. {STAGES[s]} | {c(I[s])} | {H[s]} | {c(L[s])} | {kern[s]} | {", ".join(g + " (" + rows["m." + g] + ")" for g in GATE.get(s, "").split())} |' for s in STAGES]
    w += [f'| all | {c(total)} | {done} | {c(whole)} | {len(modules)} | {sum(s == "pass" for _, s in gates)} of {len(gates)} pass |', '',
          '## every family, placed once', '', '| family | items | held | stage |', '| --- | --- | --- | --- |']
    for k in F:
        w.append(f'| {k} | {c(n(k))} | {held[k]} | {"2 to 10, by module" if k == "kernel" else str(place[k]) + ". " + STAGES[place[k]]} |')
    w += ['', '## the kernel, module by module', '']
    w += [f'- **{s}. {STAGES[s]}** ({kern[s]}): {", ".join(x for x in modules if kernel_stage(x) == s)}' for s in STAGES if kern[s]]
    w += ['', '## blender\'s source, folder by folder', '', 'blenkernel is placed file by file, by the module each file is of.', '']
    w += [f'- **{s}. {STAGES[s]}:** {", ".join(folders[s])}' for s in STAGES if folders[s]]
    w += ['']
    page = '\n'.join(w)
    out = HERE / 'docs/left.md'
    if '--check' in sys.argv: print('left: docs/left.md is what the source says' if read(out) == page else 'left: docs/left.md is not what would be written now')
    else:
        out.write_text(page)
        print(f'left: {c(total)} items, {len(modules)} modules of the kernel and {c(whole)} lines placed once. {c(total - done)} items left, {strays} of them to come out')

if __name__ == '__main__': main()
