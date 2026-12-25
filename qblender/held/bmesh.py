"""held/bmesh.py: blender's mesh operators, held against blender itself.

a case is a mesh and what an operator is handed, made from a seed. the same case is given to blender, through its own
bmesh.ops, and to qblender, as a program of instructions. what each leaves behind is written out the same way, element for
element, and the two have to be the same bytes. blender is asked only when a record is made. a gate takes the record and
asks qblender again.

for each law, `covers` names the slots of blender's operator that its cases vary. a law is held when that is every slot
blender's own definition of the operator has."""
import struct

P = 1 << 40
BYTE, FLOAT, UV = 17, 47, 49          # blender's numbers for a layer of byte colours, of float colours and of uvs
WORDS = {BYTE: 1, FLOAT: 2, UV: 1}

class Rng:                              # splitmix64: the same cases on every machine
    def __init__(self, seed): self.s = seed & (2**64 - 1)
    def bits(self):
        self.s = (self.s + 0x9E3779B97F4A7C15) & (2**64 - 1)
        z = self.s
        z = ((z ^ (z >> 30)) * 0xBF58476D1CE4E5B9) & (2**64 - 1)
        z = ((z ^ (z >> 27)) * 0x94D049BB133111EB) & (2**64 - 1)
        return z ^ (z >> 31)
    def below(self, n): return self.bits() % n
    def some(self, items, k):
        items = list(items)
        for i in range(k):
            j = i + self.below(len(items) - i); items[i], items[j] = items[j], items[i]
        return items[:k]

LAWS = {
    'create_vert': {'covers': ['co', 'vert.out'], 'cases': 48},
    'flip_quad_tessellation': {'covers': ['faces'], 'cases': 64},
    'rotate_uvs': {'covers': ['faces', 'use_ccw'], 'cases': 96},
    'reverse_uvs': {'covers': ['faces'], 'cases': 64},
    'rotate_colors': {'covers': ['faces', 'use_ccw', 'color_index'], 'cases': 128},
    'reverse_colors': {'covers': ['faces', 'color_index'], 'cases': 96},
}

def f32(x): return struct.unpack('<I', struct.pack('<f', x))[0]

def case(law, k):
    """case k of a law: the mesh, its layers, the slot of faces and the numbers the operator is given"""
    r = Rng(0x71626C656E646572 ^ (sum(law.encode()) << 32) ^ k)
    nv = 4 + r.below(29)
    verts = [tuple((r.below(1 << 16) - (1 << 15)) << 24 for _ in range(3)) for _ in range(nv)]      # thirty-two bits after the point
    faces, seen = [], set()
    for _ in range(1 + r.below(12)):
        size = min(nv, (3, 4, 4, 4, 5, 6, 7)[r.below(7)])
        f = r.some(range(nv), size)
        if frozenset(f) not in seen: seen.add(frozenset(f)); faces.append(f)
    edges, where = [], {}
    for f in faces:
        for i, a in enumerate(f):
            b = f[(i + 1) % len(f)]
            if frozenset((a, b)) not in where: where[frozenset((a, b))] = len(edges); edges.append((a, b))
    corners = [(a, where[frozenset((a, f[(i + 1) % len(f)]))]) for f in faces for i, a in enumerate(f)]
    kinds = sorted([(BYTE, FLOAT)[r.below(2)] for _ in range(r.below(4))]) + [UV] * r.below(4)   # the order a mesh holds them in
    layers = []
    for kind in kinds:
        if kind == UV: data = [[f32((r.below(1 << 20) - (1 << 19)) / 1024.0) | f32((r.below(1 << 20) - (1 << 19)) / 1024.0) << 32] for _ in corners]
        elif kind == FLOAT: data = [[f32(r.below(4097) / 4096.0) | f32(r.below(4097) / 4096.0) << 32, f32(r.below(4097) / 4096.0) | f32(r.below(4097) / 4096.0) << 32] for _ in corners]
        else: data = [[r.below(1 << 32)] for _ in corners]
        layers.append({'kind': kind, 'data': data})
    uvs = [i for i, l in enumerate(layers) if l['kind'] == UV]
    return {'law': law, 'verts': verts, 'edges': edges, 'faces': faces, 'corners': corners, 'layers': layers,
            'active_uv': uvs[r.below(len(uvs))] if uvs else None,
            'tagged': [i for i in range(len(faces)) if r.below(3)],
            'use_ccw': r.below(2), 'color_index': r.below(sum(l['kind'] != UV for l in layers) + 2),
            'co': tuple((r.below(1 << 16) - (1 << 15)) << 24 for _ in range(3))}

def program(c, m=1, layer0=1):
    """the case as qblender takes it: the mesh laid, the slot tagged, the operator, in that order"""
    p = [line for i, (x, y, z) in enumerate(c['verts']) for line in (f'bmesh.create_vert {m} {x} {y} {z}', f'bmesh.tag {m} 0 {i} 2')]   # laid, and its slot let go
    p += [f'bmesh.edge_create {m} {a} {b}' for a, b in c['edges']]
    at = 0
    for f in c['faces']:
        p += [f'bmesh.corner_create {m} {v} {e}' for v, e in c['corners'][at:at + len(f)]]; at += len(f)
        p.append(f'bmesh.face_create {m}')
    for i, l in enumerate(c['layers']):
        p.append(f"bmesh.layer_create {m} {layer0 + i} {l['kind']} {WORDS[l['kind']]}")
        p += [f'bmesh.layer_lay {layer0 + i} {k * len(d) + j} {w}' for k, d in enumerate(l['data']) for j, w in enumerate(d) if w]
    if c['active_uv'] is not None: p.append(f"bmesh.layer_activate {m} {UV} {layer0 + c['active_uv']}")
    p += [f'bmesh.tag {m} 2 {i} 1' for i in c['tagged']]
    law = c['law']
    p.append({'create_vert': f"bmesh.create_vert {m} {c['co'][0]} {c['co'][1]} {c['co'][2]}",
              'flip_quad_tessellation': f'bmesh.flip_quad_tessellation {m}',
              'rotate_uvs': f"bmesh.rotate_uvs {m} {c['use_ccw']}", 'reverse_uvs': f'bmesh.reverse_uvs {m}',
              'rotate_colors': f"bmesh.rotate_colors {m} {c['use_ccw']} {c['color_index']}",
              'reverse_colors': f"bmesh.reverse_colors {m} {c['color_index']}"}[law])
    return p

def reads(c, m=1, layer0=1):
    """the registers to read back, and how many places of each"""
    nv = len(c['verts']) + (c['law'] == 'create_vert'); nc = len(c['corners'])
    r = [('verts_num', m, 1), ('edges_num', m, 1), ('faces_num', m, 1), ('corners_num', m, 1), ('corner_layers_num', m, 1),
         ('position_x', m * P, nv), ('position_y', m * P, nv), ('position_z', m * P, nv),
         ('edge_v1', m * P, len(c['edges'])), ('edge_v2', m * P, len(c['edges'])),
         ('corner_vert', m * P, nc), ('corner_edge', m * P, nc), ('face_offset', m * P, len(c['faces']) + 1), ('tag_vert', m * P, nv)]
    return r + [('layer_data', (layer0 + i) * P, nc * WORDS[l['kind']]) for i, l in enumerate(c['layers'])]

def said(c, values):
    """what qblender read back, written the way blender's answer is"""
    v = dict(zip([n for n, _, _ in reads(c)[:14]], values[:14]))
    signed = lambda xs: [x - (1 << 64) if x >> 63 else x for x in xs]
    return {'counts': [v['verts_num'][0], v['edges_num'][0], v['faces_num'][0], v['corners_num'][0], v['corner_layers_num'][0]],
            'position': list(zip(signed(v['position_x']), signed(v['position_y']), signed(v['position_z']))),
            'edges': list(zip(v['edge_v1'], v['edge_v2'])), 'corners': list(zip(v['corner_vert'], v['corner_edge'])),
            'offsets': v['face_offset'], 'out': [i for i, t in enumerate(v['tag_vert']) if t & 2], 'layers': values[14:]}

def blender(c):
    """the same case in blender, through its own operator, and what it leaves behind"""
    import bpy, bmesh
    from fractions import Fraction
    names = {BYTE: 'color', FLOAT: 'float_color', UV: 'uv'}
    bm = bmesh.new()
    for i, l in enumerate(c['layers']): getattr(bm.loops.layers, names[l['kind']]).new(f'layer{i}')
    vs = [bm.verts.new([x / 4294967296.0 for x in v]) for v in c['verts']]
    for a, b in c['edges']: bm.edges.new((vs[a], vs[b]))
    for f in c['faces']: bm.faces.new([vs[i] for i in f])
    def layers_of(b): return [l for kind in ('color', 'float_color', 'uv') for l in getattr(b.loops.layers, kind).values()]
    b2f = lambda w: struct.unpack('<f', struct.pack('<I', w & 0xFFFFFFFF))[0]
    bm.faces.ensure_lookup_table()
    ls, at = layers_of(bm), 0
    for f in bm.faces:
        for loop in f.loops:
            for l, lay in zip(c['layers'], ls):
                d = l['data'][at]
                if l['kind'] == UV: loop[lay].uv = (b2f(d[0]), b2f(d[0] >> 32))
                elif l['kind'] == FLOAT: loop[lay] = (b2f(d[0]), b2f(d[0] >> 32), b2f(d[1]), b2f(d[1] >> 32))
                else: loop[lay] = tuple(((d[0] >> s) & 255) / 255.0 for s in (0, 8, 16, 24))
            at += 1
    me = bpy.data.meshes.new('held'); bm.to_mesh(me); bm.free()
    if c['active_uv'] is not None: me.uv_layers.active_index = sum(l['kind'] == UV for l in c['layers'][:c['active_uv']])
    bm = bmesh.new(); bm.from_mesh(me); bpy.data.meshes.remove(me)
    bm.faces.ensure_lookup_table()
    faces = [bm.faces[i] for i in c['tagged']]
    law = c['law']
    handed = []
    if law == 'create_vert': handed = bmesh.ops.create_vert(bm, co=[x / 4294967296.0 for x in c['co']])['vert']
    elif law == 'flip_quad_tessellation': bmesh.ops.flip_quad_tessellation(bm, faces=faces)
    elif law == 'rotate_uvs': bmesh.ops.rotate_uvs(bm, faces=faces, use_ccw=bool(c['use_ccw']))
    elif law == 'reverse_uvs': bmesh.ops.reverse_uvs(bm, faces=faces)
    elif law == 'rotate_colors':
        try: bmesh.ops.rotate_colors(bm, faces=faces, use_ccw=bool(c['use_ccw']), color_index=c['color_index'])
        except RuntimeError: pass                    # an index past the layers of colours: blender does nothing
    elif law == 'reverse_colors':
        try: bmesh.ops.reverse_colors(bm, faces=faces, color_index=c['color_index'])
        except RuntimeError: pass
    for seq in (bm.verts, bm.edges, bm.faces): seq.index_update(); seq.ensure_lookup_table()
    exact = lambda x: int(Fraction(x) * (1 << 32)) if (Fraction(x) * (1 << 32)).denominator == 1 else None
    ls = layers_of(bm)
    out = {'counts': [len(bm.verts), len(bm.edges), len(bm.faces), sum(len(f.loops) for f in bm.faces), len(ls)],
           'position': [tuple(exact(x) for x in v.co) for v in bm.verts],
           'edges': [(e.verts[0].index, e.verts[1].index) for e in bm.edges],
           'corners': [(l.vert.index, l.edge.index) for f in bm.faces for l in f.loops], 'offsets': [0], 'out': sorted(v.index for v in handed), 'layers': []}
    for f in bm.faces: out['offsets'].append(out['offsets'][-1] + len(f.loops))
    for l, lay in zip(c['layers'], ls):
        words = []
        for f in bm.faces:
            for loop in f.loops:
                if l['kind'] == UV: u = loop[lay].uv; words.append(f32(u[0]) | f32(u[1]) << 32)
                elif l['kind'] == FLOAT: q = loop[lay]; words += [f32(q[0]) | f32(q[1]) << 32, f32(q[2]) | f32(q[3]) << 32]
                else: q = loop[lay]; words.append(sum(int(q[i] * 255.0 + 0.5) << (8 * i) for i in range(4)))
        out['layers'].append(words)
    bm.free()
    return out
