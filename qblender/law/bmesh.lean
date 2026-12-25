import glean.speak
open glean

/- blender's mesh as its operators find it: verts, edges, faces and the corners of faces, with the layers a corner carries.
   all of it is of the nest. a mesh m has its elements at m * 2^40 + i, and a layer L has its words there the same way.
   a tag is the slot an operator is handed: the elements it is to work on. -/
world bmesh nested where
  registers
    carry[k < 2] : i64
    verts_num[m] : u64
    edges_num[m] : u64
    faces_num[m] : u64
    corners_num[m] : u64
    position_x[a] : i64
    position_y[a] : i64
    position_z[a] : i64
    edge_v1[a] : u64
    edge_v2[a] : u64
    corner_vert[a] : u64
    corner_edge[a] : u64
    face_offset[a] : u64
    tag_vert[a] : u64
    tag_edge[a] : u64
    tag_face[a] : u64
    corner_layers_num[m] : u64
    corner_layer[a] : u64
    corner_active[a] : u64
    layer_type[i] : u64
    layer_words[i] : u64
    layer_data[a] : u64
  fns
    el(m, i) = m * 1099511627776 + i
    colour(t) = t == 17 || t == 47

/- what the kernel of bmesh does: an element laid at the end of its kind -/
law edge_create(m, a, b) of bmesh {
  edge_v1[el(m, edges_num[m])] += a
  edge_v2[el(m, edges_num[m])] += b
  edges_num[m] += 1
}
law corner_create(m, v, e) of bmesh {
  corner_vert[el(m, corners_num[m])] += v
  corner_edge[el(m, corners_num[m])] += e
  corners_num[m] += 1
}
/- a face closes over the corners laid since the face before it -/
law face_create(m) of bmesh {
  face_offset[el(m, faces_num[m] + 1)] += corners_num[m]
  faces_num[m] += 1
}
/- a layer of the corners: its kind as blender numbers it, and how many words a corner holds of it -/
law layer_create(m, L, kind, words) of bmesh {
  layer_type[L] += kind
  layer_words[L] += words
  corner_layer[el(m, corner_layers_num[m])] += L
  corner_layers_num[m] += 1
}
law layer_activate(m, kind, L) of bmesh {
  corner_active[el(m, kind)] ^= L + 1
}
law layer_lay(L, i, bits) of bmesh {
  layer_data[el(L, i)] ^= bits
}
/- the slot an operator is handed: 0 verts, 1 edges, 2 faces -/
law tag(m, kind, i, bits) of bmesh {
  when kind == 0 { tag_vert[el(m, i)] ^= bits }
  when kind == 1 { tag_edge[el(m, i)] ^= bits }
  when kind == 2 { tag_face[el(m, i)] ^= bits }
}

/- blender's create_vert: a vert at co, handed back in the slot vert.out -/
law create_vert(m, cx, cy, cz) of bmesh {
  tag_vert[el(m, verts_num[m])] ^= 2
  position_x[el(m, verts_num[m])] += cx
  position_y[el(m, verts_num[m])] += cy
  position_z[el(m, verts_num[m])] += cz
  verts_num[m] += 1
}

/- blender's flip_quad_tessellation: the first corner of a quad becomes its second. a corner takes with it all that it holds -/
law flip_quad_tessellation(m) of bmesh {
  each f < faces_num[m] {
    when (tag_face[el(m, f)] & 1) != 0 && face_offset[el(m, f + 1)] - face_offset[el(m, f)] == 4 {
      let first = face_offset[el(m, f)]
      each j < 3 {
        corner_vert[el(m, first + j)] <-> corner_vert[el(m, first + j + 1)]
        corner_edge[el(m, first + j)] <-> corner_edge[el(m, first + j + 1)]
      }
      each k < corner_layers_num[m] {
        let L = corner_layer[el(m, k)]
        let n = layer_words[L]
        each j < 3 { each i < n { layer_data[el(L, (first + j) * n + i)] <-> layer_data[el(L, (first + j + 1) * n + i)] } }
      }
    }
  }
}

/- one layer's values taken a corner round each face handed in: the way the corners run, or against it -/
part round of bmesh {
  each f < faces_num[m] {
    when (tag_face[el(m, f)] & 1) != 0 {
      let first = face_offset[el(m, f)]
      let size = face_offset[el(m, f + 1)] - face_offset[el(m, f)]
      when use_ccw == 0 { each j < size - 1 { each i < n { layer_data[el(L, (first + size - 1 - j) * n + i)] <-> layer_data[el(L, (first + size - 2 - j) * n + i)] } } }
      when use_ccw != 0 { each j < size - 1 { each i < n { layer_data[el(L, (first + j) * n + i)] <-> layer_data[el(L, (first + j + 1) * n + i)] } } }
    }
  }
}
/- and turned end for end -/
part reversed of bmesh {
  each f < faces_num[m] {
    when (tag_face[el(m, f)] & 1) != 0 {
      let first = face_offset[el(m, f)]
      let size = face_offset[el(m, f + 1)] - face_offset[el(m, f)]
      each j < size / 2 { each i < n { layer_data[el(L, (first + j) * n + i)] <-> layer_data[el(L, (first + size - 1 - j) * n + i)] } }
    }
  }
}

/- blender's rotate_uvs and reverse_uvs: the active layer of uvs -/
law rotate_uvs(m, use_ccw) of bmesh {
  when corner_active[el(m, 49)] != 0 {
    let L = corner_active[el(m, 49)] - 1
    let n = layer_words[L]
    do round
  }
}
law reverse_uvs(m) of bmesh {
  when corner_active[el(m, 49)] != 0 {
    let L = corner_active[el(m, 49)] - 1
    let n = layer_words[L]
    do reversed
  }
}

/- blender's rotate_colors and reverse_colors: the layer of colours that color_index counts to, among the layers of colours in
   the order the mesh holds them. carry counts them and is counted back -/
law rotate_colors(m, use_ccw, color_index) of bmesh {
  each k < corner_layers_num[m] {
    when colour(layer_type[corner_layer[el(m, k)]]) {
      when carry[0] == color_index {
        let L = corner_layer[el(m, k)]
        let n = layer_words[L]
        do round
      }
      carry[0] += 1
    }
  }
  each k < corner_layers_num[m] { when colour(layer_type[corner_layer[el(m, k)]]) { carry[0] -= 1 } }
}
law reverse_colors(m, color_index) of bmesh {
  each k < corner_layers_num[m] {
    when colour(layer_type[corner_layer[el(m, k)]]) {
      when carry[0] == color_index {
        let L = corner_layer[el(m, k)]
        let n = layer_words[L]
        do reversed
      }
      carry[0] += 1
    }
  }
  each k < corner_layers_num[m] { when colour(layer_type[corner_layer[el(m, k)]]) { carry[0] -= 1 } }
}

def main : IO Unit := speak "" bmesh [edge_create.c, corner_create.c, face_create.c, layer_create.c, layer_activate.c, layer_lay.c, tag.c,
  create_vert.c, flip_quad_tessellation.c, rotate_uvs.c, reverse_uvs.c, rotate_colors.c, reverse_colors.c]
