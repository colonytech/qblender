# what is left

qblender is a standalone blender written in glean. this page is the order of what is left to write before it stands alone.
`tools/left.py` writes it from the source of blender, the inventory and the printed graph, so every number and every name on it is read. it places every item, every module of blender's kernel and every folder of blender's source in one stage, and it stops if one is left out.

## where it stands

- 19 of 5,842 nodes of the graph pass.
- 6 of 5,709 items of blender are held against blender. 5,703 are left.
- the machine has 6 of 11 gates. open: timeline, sight, touch, files, alone.
- blender's source is 4,334,902 lines with the libraries it carries. each stage below says how many of them it stands in for.
- the stack is glean 05e3d92, qbit b34c164 and pbit 1d6836a.
- a law of qblender is a reversible classical program. theorem r14 of revertere harmonia 1.4.0 lifts every such program of polynomial length into fixed-boundary flux-bounded quantum polynomial time, at unit flux and with nothing erased inside.

## the rule every law is held by

- a law passes when it is sealed, when its cases vary every slot blender's own definition gives it, and when every case leaves what blender leaves. a family passes when every law in it does.
- blender is asked through its own doors: `bmesh.ops` for mesh operators, `bpy.ops` for operators, its properties for what a law reads and writes, its evaluated scene for what it works out, its renders for what is seen and its files for what is written.
- blender's own tests are taken as cases beside the seeded ones.
- blender 5.3.1 answers twice, as the application and as its python module. where the two give one answer, qblender gives that answer to the bit. where they differ from each other, a case is held by what blender's own tests ask of blender.
- every item has a node in [`GRAPH.md`](../GRAPH.md) under the name blender gives it. this page is the order they are taken in.

## the order

### 1. the count made whole

the inventory is read from blender's source by rule, and the rules are corrected before more is built on them.

- **out:** 80 items found by name that are not blender's: 16 example operators in its script templates, 45 test files taken for modules, and 19 placeholders, markers and kinds blender has removed. the three example modules (my_template, export_test, import_test) go with them.
- **in:** the bodies below. each becomes a family with a node for every item.

| body | counted | read from |
| --- | --- | --- |
| properties | 982 structs, 8,489 properties, 1,037 functions | `source/blender/makesrna` |
| what operators are handed | 2,682 properties written in c++, 1,122 in python | the operators and `scripts` |
| interface written in python | 1,047 panels, 493 menus, 27 headers, 33 lists | `scripts/startup/bl_ui` |
| tools | 185 | `space_toolsystem_toolbar.py` |
| keymaps | 2,578 items in 259 keymaps, and 1,615 items in the industry keymap | `scripts/presets/keyconfig` |
| shaders | 506 sources of 89,934 lines, and 107 of cycles in osl | `draw`, `gpu`, `intern/cycles` |
| versioning | 23 files of 45,217 lines | `source/blender/blenloader` |
| blender's own tests | 377 python files, 301 c++ files with 3,282 cases | `tests` and the source |
| linked libraries | 154 versions named, python 3.13.13 among them | `versions.cmake` |
| data blender ships | 840 icons, 24 fonts, 42 studio lights, 24 files of colour management | `release/datafiles` |
| kinds the rules missed | the cocoa and headless platforms, openexr and cineon among image formats, brushes beyond the 50 counted | their own folders |

- **gate:** `make whole` says the corrected count, and `make graph` prints a node for every item of it.

### 2. the ground

what every family stands on. 503,987 lines of blender: its data model, its properties and its library. 25 modules of the kernel.

- **numbers.** a number that is kept is exact: a whole number with 32 bits after the point, and limbs of the nest beyond that either way.
  - a law that moves, turns or shears is a bijection of that lattice. the linear map every transform needs is written once: shears that lift, and nothing else.
  - a law that scales trades with a rest register. what the scaling displaces is kept there and comes back.
  - a number that is worked out and kept nowhere, such as a normal, an evaluated mesh or a pixel, is worked out as blender works it out, in blender's own floats.
  - a decision, such as which side of a plane a vert is on, is made as blender makes it.
  - where blender rounds a number that qblender keeps exact, the case is held when blender's float is qblender's number rounded, within one last place for each rounding blender's operator makes.
  - gate: linear maps out and back to the bit, and against blender on exact and on rounded cases.
- **text and names.** a string is words of the nest. a name is found by its hash, which is an address.
- **the model.** blender's 1,035 structs become registers of the nest, named as blender names their members. a pointer is an address. a list is its order. the 49 kinds of layer an element can carry are one register of words. gate: `laid` says every member of every struct is a register, with 0 missing.
- **the frame of a call.** an operator is handed more than seven numbers. its properties are slots laid in the nest before it and let go after it, as the slots of a mesh operator are now. the frame also holds where the call is made: the scene, the object, the mode, the area. it holds what the call reports and whether it ran.
- **redo.** changing an operator after it ran is the law undone and done again with other slots.
- **the hold, widened.** one harness for each door blender is asked through, with blender's own tests fed in as cases.
- **the language.** two changes go into glean first, in its kernel: a part that several worlds share, where a part is of one world now, and `each` past 2^31 places, where its counter is 32 bits now.
- **the library.** 259 headers of blenlib: vectors, matrices, rotations, noise, trees for nearest and for rays, exact predicates, hashes. each is fns and parts in glean, held by blender's own tests of it.

### 3. mesh

332,373 lines of blender. 73 modules of the kernel. it stands on stage 2.

- **the kernel of bmesh.** elements laid and taken up, the cycles of edges round a vert and of faces round an edge, the euler operators every tool is made of, 18 walkers, normals and tessellation as things worked out.
- **the 81 mesh operators left** of 87:
  - move and turn (5): translate, scale, rotate, transform, mirror
  - make (8): create_circle, create_cone, create_cube, create_grid, create_icosphere, create_monkey, create_quadsphere, create_uvsphere
  - between a mesh and its edit (3): mesh_to_bmesh, bmesh_to_mesh, object_load_bmesh
  - take away and join (12): delete, dissolve_degenerate, dissolve_edges, dissolve_faces, dissolve_limit, dissolve_verts, collapse, collapse_uvs, weld_verts, remove_doubles, find_doubles, pointmerge
  - copy and grow (14): duplicate, split, split_edges, extrude_discrete_faces, extrude_edge_only, extrude_face_region, extrude_vert_indiv, inset_individual, inset_region, spin, solidify, wireframe, offset_edgeloops, poke
  - cut and divide (14): bisect_edges, bisect_plane, subdivide_edges, subdivide_edgering, unsubdivide, triangulate, join_triangles, connect_verts, connect_vert_pair, connect_verts_concave, connect_verts_nonplanar, bevel, symmetrize, rotate_edges
  - fill (11): contextual_create, bridge_loops, grid_fill, holes_fill, edgeloop_fill, edgenet_fill, edgenet_prepare, triangle_fill, beautify_fill, face_attribute_fill, convex_hull
  - smooth and shape (11): smooth_vert, smooth_laplacian_vert, planar_faces, flatten, circularize, relax_edge_loops, space_edge_loops_evenly, curve_edge_loops_between_selected, fit_edge_loops_to_annotation, recalc_face_normals, reverse_faces
  - what faces and corners carry (3): average_vert_facedata, pointmerge_facedata, region_extend
- **the tools of bmesh.** bevel, boolean and intersect, decimate, path, region match, separate, triangulate, edge split, beautify. blender's exact boolean is exact here by the same numbers.
- **the mesh between edits.** attributes on four domains, corner normals, tangents, validation, shape keys, vertex groups, multires, subdivision.
- **operators.** mesh 159, uv 55, sculpt 39, paint 56, brush 11, paintcurve 7, palette 7.
- **sculpt and paint.** the brushes of every mode, on a tree of the mesh that is of the nest already. the 50 counted so far: add, blob, blur, boundary, clay, clay_strips, clay_thumb, clone, cloth, comb, crease, cut, delete, density, displacement_eraser, displacement_smear, draw, draw_face_sets, draw_sharp, elastic_deform, fill, flatten, grab, grow_shrink, inflate, layer, mask, multiplane_scrape, nudge, paint, pinch, plane, pose, puff, push, randomize, rotate, scene_project, scrape, selection_paint, simplify, slide, slide_relax, smear, smooth, snake_hook, strength, thickness, thumb, twist.
- **gate:** `mesh operators: 87 of 87 held against blender, 0 differ`, and the same line for each family here.

### 4. what blender keeps

105,701 lines of blender. 30 modules of the kernel. it stands on stages 2 and 3.

- **the 40 kinds of datablock:** action, armature, brush, camera, cache file, curve, curves, annotation, grease pencil, collection, image, key, light, library, light probe, freestyle line style, lattice, material, metaball, movie clip, mesh, mask, node tree, object, dynamic override, particle settings, palette, paint curve, point cloud, scene, screen, sound, speaker, texture, text, font, volume, window manager, world, work space. each is laid, copied, renamed, made local and let go. one that is let go rests in the nest. purging is the only erasure, and it is the boundary's.
- **the main.** names that are unique, users counted, libraries, overrides.
- **objects.** location, rotation in every mode blender has, scale, parents of every kind, the modes an object is edited in.
- **collections and view layers.** what is seen, what is selectable, what is rendered. instances.
- **assets.** catalogs, libraries, link and append.
- **operators.** object 250, collection 15, scene 61, material 3, world 2, camera 2, texture 4.

### 5. time

155,716 lines of blender. 18 modules of the kernel. it stands on stage 4. its gate in the machine is `machine.timeline`.

- **the dependency graph.** 68 files: nodes and relations built from the scene, tags, the flush, the order of evaluation. what blender copies to evaluate, qblender works out and keeps nowhere.
- **the timeline.** glean has two ladders now: `ladder`, where a tick doubles, and `fib_ladder`, where each rung is the two before it. a frame is crossed on them where the law lifts, and step by step where it does not. going back is the law read from its end.
- **curves of animation.** keys, handles, every interpolation and easing, extrapolation, drivers, and the 8 modifiers: cycles, envelope, fn_generator, generator, limits, noise, smooth, stepped.
- **actions.** slots, layers, strips, the nla.
- **armatures.** bones, poses, bendy bones, the two solvers of inverse kinematics.
- **the 29 constraints:** action, armature, attribute, camerasolver, childof, clampto, damptrack, distlimit, followpath, followtrack, kinematic, locktrack, loclike, loclimit, minmax, objectsolver, pivot, rotlike, rotlimit, samevol, shrinkwrap, sizelike, sizelimit, splineik, stretchto, trackto, transform, transform_cache, translike.
- **operators.** anim 70, action 36, graph 66, nla 37, marker 11, pose 82, poselib 9, armature 62, constraint 18.

### 6. what makes geometry

452,619 lines of blender. 90 modules of the kernel. it stands on stages 3 and 5.

- **the stack of modifiers.** order, what is shown where, the cage. applying one makes what was worked out the thing kept.
- **the 84 modifiers,** 58 of meshes and 26 of grease pencil, by the type blender gives each:
  - only deform (31): armature, cast, cloth, collision, corrective_smooth, curve, displace, grease_pencil_armature, grease_pencil_hook, grease_pencil_lattice, grease_pencil_noise, grease_pencil_offset, grease_pencil_shrinkwrap, grease_pencil_smooth, grease_pencil_thickness, hook, laplacian_deform, laplacian_smooth, lattice, mesh_cache, mesh_deform, particle_system, shape_key, shrinkwrap, simple_deform, smooth, softbody, surface, surface_deform, warp, wave
  - add geometry (28): array, bevel, dynamic_paint, edge_split, explode, fluid, grease_pencil_array, grease_pencil_mirror, grease_pencil_multiply, grease_pencil_subdiv, grease_pencil_lineart, mesh_to_volume, mesh_sequence_cache, mirror, multires, nodes, normal_edit, ocean, particle_instance, screw, skin, solidify, subsurf, triangulate, volume_to_mesh, weighted_normal, weld, wireframe
  - add and take away geometry (12): boolean, build, decimate, grease_pencil_build, grease_pencil_dash, grease_pencil_envelope, grease_pencil_length, grease_pencil_outline, grease_pencil_simplify, grease_pencil_time, mask, remesh
  - change what geometry carries (13): data_transfer, grease_pencil_color, grease_pencil_opacity, grease_pencil_texture, grease_pencil_tint, grease_pencil_weight_angle, grease_pencil_weight_proximity, uvproject, uvwarp, volume_displace, weight_vgedit, weight_vgmix, weight_vgproximity
- **fields and the tree of nodes.** 36 kinds of socket, groups, zones that repeat and that simulate, closures and bundles. a tree is a program of instructions for the machine.
- **nodes.** 286 of geometry, 56 of function, 10 common to every tree. 47 files of the algorithms under them.
- **the other kinds of geometry.** curves old and new, text, surfaces, metaballs, lattices, point clouds, volumes.
- **grease pencil.** strokes, layers, fills, line art.
- **physics.** particles, cloth, soft bodies, rigid bodies, fluid, dynamic paint, ocean. a step that is a bijection goes back by itself. a step that is not keeps what it displaces, as blender keeps its cache.
- **operators.** node 125, curve 49, curves 10, sculpt_curves 1, surface 6, font 23, mball 7, lattice 8, pointcloud 4, geometry 9, grease_pencil 121, gpencil 7, particle 37, boid 8, rigidbody 14, cloth 1, fluid 1, dpaint 5, ptcache 7, cachefile 5.

### 7. sight

938,159 lines of blender. 40 modules of the kernel. it stands on stages 4 and 6. its gate in the machine is `machine.sight`.

- **the rule of sight.** everything seen is a contact particle with an address. a pixel is an observer whose ray ends on particles, and looking moves nothing. picking is reading the address. glean proves that what an observer sees steps as the world steps, and that a sight which tells the points of an orbit from its origin tells them all apart (`sight`, `sight_orbit_injective`).
- **colour.** spaces, view transforms, looks, the curves and ramps.
- **shading.** materials, 105 shader nodes, 23 texture nodes, 27 closures.
- **cycles.** 61 files of shading, 32 of the integrator, 59 passes, cameras, lights, volumes, subdivision, denoising. its devices (cpu, cuda, hip, hiprt, metal, oneapi, optix) are one here: the machine.
- **the engines of the viewport.** compositor, eevee, external, gpencil, image, overlay, select, workbench. 31 files of eevee. the backends (metal, opengl, vulkan) are one here: liquidlight.
- **the compositor.** 87 nodes.
- **the sequencer.** 25 kinds of strip: add, adjustment, alphaover, alphaunder, color, colormix, compositor, cross, gamcross, gaussian_blur, glow, image, mask, meta, movie, movieclip, mul, multicam, scene, sound, speed, sub, text, transform_legacy, wipe. 12 files of effects.
- **effects of grease pencil.** blur, colorize, flip, glow, pixel, rim, shadow, swirl, wave.
- **tracking and masks.** features, the solver of the camera, planes, stabilising.
- **freestyle.** lines from the view map.
- **operators.** render 11, image 49, sequencer 110, clip 90, mask 37.
- **held by** blender's own render tests, at the thresholds blender holds itself to.

### 8. touch

675,489 lines of blender. 18 modules of the kernel. it stands on stage 2 for the frame and on stage 7 to be seen. its gate in the machine is `machine.touch`.

- **the boundary.** softpoint carries touch and liquidlight carries light, in place of the 6 platforms blender is built for (cocoa, headless, sdl, wayland, win32, x11): windows, events, text as it is typed, the clipboard, what is dropped in.
- **events.** handlers, 2,578 keymap items, operators that stay open, macros.
- **the layout.** 96 files: rows and columns, every widget, panels, popovers, menus, lists and trees.
- **the interface blender writes in python.** 1,047 panels, 493 menus, 27 headers and 33 lists, each a law that lays widgets.
- **the 20 editors,** one at a time: action, buttons, clip, console, file, graph, image, info, nla, node, outliner, project, script, sequencer, spreadsheet, statusbar, text, topbar, userpref, view3d.
- **transform.** the one tool every editor shares: axes, orientations, pivots, snapping, proportional editing, numbers typed in. it is the linear map of stage 2 held open.
- **tools and gizmos.** 185 tools.
- **preferences, themes, workspaces, extensions.**
- **the window manager.** 37 files: jobs, notifiers, opening and saving, recovery.
- **operators.** wm 130, view3d 82, view2d 14, screen 45, ui 58, outliner 75, file 40, buttons 6, console 21, text 43, text_editor 1, info 7, spreadsheet 7, preferences 37, workspace 9, asset 22, project 11, script 4, ed 13, transform 7, gizmogroup 2, uilist 3, extensions 36, dynamic_override 1.

### 9. files

206,195 lines of blender. 9 modules of the kernel. it stands on stage 2 for the model. its gate in the machine is `machine.files`.

- **.blend.** blocks, the description of structs a file carries, addresses, compression. a float that is read is laid on the lattice with what is left of it at rest, so every byte comes back.
- **versioning.** 23 files that bring every older file forward.
- **formats of scenes.** alembic, csv, fbx, grease_pencil, otio, ply, spz, stl, usd, wavefront_obj.
- **formats of images.** avif, bmp, dds, dpx, hdr, iris, jp2, jpeg, png, psd, svg, targa, tiff, webp, with openexr and cineon.
- **movies and sound.** containers, codecs, mixing, speakers.
- **fonts.** outlines read and drawn, shaping, text as geometry.
- **operators.** export_anim 1, export_scene 1, import_anim 1, import_curve 1, import_scene 1, sound 7.

### 10. scripting

303,549 lines of blender. 2 modules of the kernel. it stands on stage 2 for properties.

- **what blender itself writes in python** is written as laws like the rest. its operators and its interface are in the stages of their subjects.
- **the bindings.** 72 files: types, operators, properties, data, handlers, the maths, bmesh, drawing.
- **python itself.** scripts and add-ons that people bring run on the machine. python 3.13.13 is a program in its own right, so it comes across by frac, which prints laws from its own source. this is the first place the build needs frac.
- **the add-ons blender ships.** bl_pkg, hydra_storm, io_anim_bvh, io_curve_svg, io_mesh_uv_layout, io_scene_fbx, io_scene_gltf2, node_wrangler, pose_library, rigify, ui_translate, viewport_vr_preview.
- **operators.** rigify 7.
- **gate:** blender's own 377 python tests run on qblender.

### 11. the libraries

660,850 lines of libraries carried in blender's tree, and 154 versions it links. the inventory names 54 folders of them, with cycles and ghost, which stand in stages 7 and 8.

- **written as laws** where a law of qblender calls it at every step: the arithmetic, the solvers, subdivision, trees for rays, colour, images, fonts.
- **across by frac** where it is a program in its own right: python, usd, the codecs of movies, osl with its compiler. frac prints laws from their own source, so they run on the machine and nowhere else.
- **gate:** `machine.alone` counts every one of them as standing, by one road or the other.

### 12. alone

the last stage is qblender's own. 264 lines of blender's build stand behind it. its gate in the machine is `machine.alone`.

- **one program** built from what glean printed and the machine, for the browser and for each system.
- **the opening scene** as a program of instructions. blender keeps it as a file.
- **blender's own tests** as the last hold: 377 python files and 3,282 cases in c++.
- **three numbers on the screen:** frames a second, the load on silicon in kb, and contact particles.
- **gate:** `machine: all 5,709 items of blender stand as printed laws, built with 0 files of the original`, at the corrected count.

## the stages, counted

items are those of the inventory as it stands. the items of stage 1 are the ones to come out.

| stage | items | held | lines of blender | modules of the kernel | gates of the machine |
| --- | --- | --- | --- | --- | --- |
| 1. the count made whole | 80 | 0 | 0 | 0 | whole (pass) |
| 2. the ground | 1,319 | 0 | 503,987 | 25 | cursor (pass), store (pass), instruction (pass), undo (pass), held (pass) |
| 3. mesh | 540 | 6 | 332,373 | 73 |  |
| 4. what blender keeps | 405 | 0 | 105,701 | 30 |  |
| 5. time | 512 | 0 | 155,716 | 18 | timeline (open) |
| 6. what makes geometry | 1,020 | 0 | 452,619 | 90 |  |
| 7. sight | 808 | 0 | 938,159 | 40 | sight (open) |
| 8. touch | 845 | 0 | 675,489 | 18 | touch (open) |
| 9. files | 45 | 0 | 206,195 | 9 | files (open) |
| 10. scripting | 81 | 0 | 303,549 | 2 |  |
| 11. the libraries | 54 | 0 | 660,850 | 0 |  |
| 12. alone | 0 | 0 | 264 | 0 | alone (open) |
| all | 5,709 | 6 | 4,334,902 | 305 | 6 of 11 pass |

## every family, placed once

| family | items | held | stage |
| --- | --- | --- | --- |
| operators.action | 36 | 0 | 5. time |
| operators.anim | 70 | 0 | 5. time |
| operators.armature | 62 | 0 | 5. time |
| operators.asset | 22 | 0 | 8. touch |
| operators.boid | 8 | 0 | 6. what makes geometry |
| operators.brush | 11 | 0 | 3. mesh |
| operators.buttons | 6 | 0 | 8. touch |
| operators.cachefile | 5 | 0 | 6. what makes geometry |
| operators.camera | 2 | 0 | 4. what blender keeps |
| operators.clip | 90 | 0 | 7. sight |
| operators.cloth | 1 | 0 | 6. what makes geometry |
| operators.collection | 15 | 0 | 4. what blender keeps |
| operators.console | 21 | 0 | 8. touch |
| operators.constraint | 18 | 0 | 5. time |
| operators.curve | 49 | 0 | 6. what makes geometry |
| operators.curves | 10 | 0 | 6. what makes geometry |
| operators.dpaint | 5 | 0 | 6. what makes geometry |
| operators.dynamic_override | 1 | 0 | 8. touch |
| operators.ed | 13 | 0 | 8. touch |
| operators.export_anim | 1 | 0 | 9. files |
| operators.export_scene | 1 | 0 | 9. files |
| operators.export_test | 1 | 0 | 1. the count made whole |
| operators.extensions | 36 | 0 | 8. touch |
| operators.file | 40 | 0 | 8. touch |
| operators.fluid | 1 | 0 | 6. what makes geometry |
| operators.font | 23 | 0 | 6. what makes geometry |
| operators.geometry | 9 | 0 | 6. what makes geometry |
| operators.gizmogroup | 2 | 0 | 8. touch |
| operators.gpencil | 7 | 0 | 6. what makes geometry |
| operators.graph | 66 | 0 | 5. time |
| operators.grease_pencil | 121 | 0 | 6. what makes geometry |
| operators.image | 49 | 0 | 7. sight |
| operators.import_anim | 1 | 0 | 9. files |
| operators.import_curve | 1 | 0 | 9. files |
| operators.import_scene | 1 | 0 | 9. files |
| operators.import_test | 1 | 0 | 1. the count made whole |
| operators.info | 7 | 0 | 8. touch |
| operators.lattice | 8 | 0 | 6. what makes geometry |
| operators.marker | 11 | 0 | 5. time |
| operators.mask | 37 | 0 | 7. sight |
| operators.material | 3 | 0 | 4. what blender keeps |
| operators.mball | 7 | 0 | 6. what makes geometry |
| operators.mesh | 159 | 0 | 3. mesh |
| operators.my_template | 3 | 0 | 1. the count made whole |
| operators.nla | 37 | 0 | 5. time |
| operators.node | 125 | 0 | 6. what makes geometry |
| operators.object | 250 | 0 | 4. what blender keeps |
| operators.outliner | 75 | 0 | 8. touch |
| operators.paint | 56 | 0 | 3. mesh |
| operators.paintcurve | 7 | 0 | 3. mesh |
| operators.palette | 7 | 0 | 3. mesh |
| operators.particle | 37 | 0 | 6. what makes geometry |
| operators.pointcloud | 4 | 0 | 6. what makes geometry |
| operators.pose | 82 | 0 | 5. time |
| operators.poselib | 9 | 0 | 5. time |
| operators.preferences | 37 | 0 | 8. touch |
| operators.project | 11 | 0 | 8. touch |
| operators.ptcache | 7 | 0 | 6. what makes geometry |
| operators.render | 11 | 0 | 7. sight |
| operators.rigidbody | 14 | 0 | 6. what makes geometry |
| operators.rigify | 7 | 0 | 10. scripting |
| operators.scene | 61 | 0 | 4. what blender keeps |
| operators.screen | 45 | 0 | 8. touch |
| operators.script | 4 | 0 | 8. touch |
| operators.sculpt | 39 | 0 | 3. mesh |
| operators.sculpt_curves | 1 | 0 | 6. what makes geometry |
| operators.sequencer | 110 | 0 | 7. sight |
| operators.sound | 7 | 0 | 9. files |
| operators.spreadsheet | 7 | 0 | 8. touch |
| operators.surface | 6 | 0 | 6. what makes geometry |
| operators.text | 43 | 0 | 8. touch |
| operators.text_editor | 1 | 0 | 8. touch |
| operators.texture | 4 | 0 | 4. what blender keeps |
| operators.transform | 7 | 0 | 8. touch |
| operators.ui | 58 | 0 | 8. touch |
| operators.uilist | 3 | 0 | 8. touch |
| operators.uv | 55 | 0 | 3. mesh |
| operators.view2d | 14 | 0 | 8. touch |
| operators.view3d | 82 | 0 | 8. touch |
| operators.wm | 130 | 0 | 8. touch |
| operators.workspace | 9 | 0 | 8. touch |
| operators.world | 2 | 0 | 4. what blender keeps |
| nodes.geometry | 286 | 0 | 6. what makes geometry |
| nodes.shader | 105 | 0 | 7. sight |
| nodes.compositor | 87 | 0 | 7. sight |
| nodes.function | 56 | 0 | 6. what makes geometry |
| nodes.texture | 23 | 0 | 7. sight |
| nodes.common | 10 | 0 | 6. what makes geometry |
| modifiers | 85 | 0 | 6. what makes geometry |
| constraints | 30 | 0 | 5. time |
| fcurve modifiers | 9 | 0 | 5. time |
| shader effects | 9 | 0 | 7. sight |
| mesh operators | 87 | 6 | 3. mesh |
| brushes | 50 | 0 | 3. mesh |
| datablocks | 41 | 0 | 4. what blender keeps |
| structs | 1,035 | 0 | 2. the ground |
| editors | 21 | 0 | 8. touch |
| strips | 28 | 0 | 7. sight |
| strip effects | 13 | 0 | 7. sight |
| image formats | 14 | 0 | 9. files |
| file formats | 10 | 0 | 9. files |
| cycles.shading | 61 | 0 | 7. sight |
| cycles.closures | 27 | 0 | 7. sight |
| cycles.integrator | 32 | 0 | 7. sight |
| cycles.passes | 65 | 0 | 7. sight |
| eevee | 31 | 0 | 7. sight |
| kernel | 346 | 0 | 2 to 10, by module |
| library | 259 | 0 | 2. the ground |
| geometry | 47 | 0 | 6. what makes geometry |
| dependency graph | 68 | 0 | 5. time |
| interface | 97 | 0 | 8. touch |
| window manager | 38 | 0 | 8. touch |
| platforms | 8 | 0 | 8. touch |
| python | 72 | 0 | 10. scripting |
| carried libraries | 54 | 0 | 11. the libraries |

## the kernel, module by module

- **2. the ground** (25): anonymous_attribute_id, appdir, attribute, attribute_access, attribute_legacy_convert, attribute_math, attribute_storage, attribute_storage_access, blender, blender_undo, callbacks, context, cpp_types, customdata, id_hash, idprop, idprop_create, idprop_serialize, idprop_utils, list, main_invariants, report, type_conversions, undo_system, unit
- **3. mesh** (73): brush, bvh, bvhutils, crazyspace, data_transfer, deform, editmesh, editmesh_bvh, editmesh_cache, editmesh_tangent, geometry_compare, kelvinlet, key, mesh, mesh_attributes, mesh_calc_edges, mesh_convert, mesh_data_update, mesh_debug, mesh_evaluate, mesh_fair, mesh_flip_faces, mesh_iterators, mesh_legacy_convert, mesh_mapping, mesh_merge_customdata, mesh_mirror, mesh_normals, mesh_remap, mesh_remesh_voxel, mesh_runtime, mesh_sample, mesh_tangent, mesh_tessellate, mesh_topology_state, mesh_uvselect, mesh_validate, mesh_wrapper, multires, multires_reshape, multires_reshape_apply_base, multires_reshape_ccg, multires_reshape_smooth, multires_reshape_subdivide, multires_reshape_util, multires_reshape_vertcos, multires_subdiv, multires_unsubdivide, multires_versioning, paint, paint_canvas, paint_runtime, pbvh, pbvh_bmesh, pbvh_pixels, pbvh_pixels_copy, pbvh_uv_islands, shrinkwrap, subdiv, subdiv_ccg, subdiv_ccg_mask, subdiv_converter, subdiv_converter_mesh, subdiv_deform, subdiv_displacement, subdiv_displacement_multires, subdiv_eval, subdiv_mesh, subdiv_mesh_layout, subdiv_modifier, subdiv_stats, subdiv_topology, uvproject
- **4. what blender keeps** (30): asset, asset_edit, asset_weak_reference, camera, collection, idtype, layer, layer_utils, lib_id, lib_id_delete, lib_id_eval, lib_id_remapper, lib_override, lib_override_proxy_conversion, lib_query, lib_remap, library, light, lightprobe, kernel_main, main_idmap, main_namemap, material, object, object_update, scene, scene_context, speaker, texture, kernel_world
- **5. time** (18): action, action_bones, action_mirror, anim_data, anim_data_bmain_utils, anim_path, anim_sys, anim_visualization, armature, armature_deform, armature_selection, armature_update, constraint, fcurve, fcurve_driver, fmodifier, nla, pose_backup
- **6. what makes geometry** (90): annotations, annotations_geom, bake_data_block_map, bake_geometry_nodes_modifier, bake_geometry_nodes_modifier_pack, bake_items_paths, bake_items_serialize, bake_values, boids, cachefile, cloth, collision, compute_contexts, curve, curve_bevel, curve_bezier, curve_catmull_rom, curve_convert, curve_decimate, curve_deform, curve_legacy_convert, curve_nurbs, curve_poly, curve_to_mesh_convert, curveprofile, curves, curves_attributes, curves_geometry, curves_utils, displist, dynamicpaint, editlattice, effect, fluid, geometry_component_curves, geometry_component_edit_data, geometry_component_grease_pencil, geometry_component_instances, geometry_component_mesh, geometry_component_pointcloud, geometry_component_volume, geometry_fields, geometry_set, geometry_set_instances, grease_pencil, grease_pencil_attributes, grease_pencil_convert_legacy, grease_pencil_fills, grease_pencil_modifiers, grease_pencil_vertex_groups, instances, instances_attributes, lattice, lattice_deform, mball, mball_tessellate, modifier, node, node_enum_definition, node_runtime, node_socket_value, node_socket_value_iter, node_tree_dot_export, node_tree_interface, node_tree_reference_lifetimes, node_tree_structure_type_inferencing, node_tree_update, node_tree_zones, object_deform, object_dupli, ocean, ocean_spectrum, particle, particle_child, particle_distribute, particle_system, pointcache, pointcloud, pointcloud_attributes, rigidbody, softbody, vfont, vfont_curve, volume, volume_grid, volume_grid_fields, volume_grid_file_cache, volume_grid_multi_function_eval, volume_render, volume_to_mesh
- **7. sight** (40): colorband, colortools, compositor, cryptomatte, freestyle, icons, icons_rasterize, image, image_cache, image_format, image_gen, image_gpu, image_layers, image_load, image_metadata, image_pack, image_render, image_save, image_texture_cache, image_tiles, image_user, image_views, light_linking, linestyle, mask, mask_evaluate, mask_rasterize, movieclip, preview_image, render_slots, shader_fx, studiolight, tracking, tracking_auto, tracking_detect, tracking_plane_tracker, tracking_region_tracker, tracking_solver, tracking_stabilize, tracking_util
- **8. touch** (18): blender_cli_command, blender_copybuffer, blender_project, blender_project_config, blender_user_menu, dynamic_override, file_handler, keyconfig, outliner_treehash, preferences, recents, screen, text, text_suggestions, view3d_runtime, viewer_path, wm_runtime, workspace
- **9. files** (9): blendfile, blendfile_link_append, bpath, customdata_file, packed_file, path_templates, sound, sound_reader_cache, vfontdata_freetype
- **10. scripting** (2): addon, autoexec

## blender's source, folder by folder

blenkernel is placed file by file, by the module each file is of.

- **2. the ground:** blenlib, blentranslation, makesdna, makesrna, source/creator
- **3. mesh:** bmesh, editors/mesh, editors/sculpt_paint, editors/uvedit
- **4. what blender keeps:** asset_system, editors/id_management, editors/object, editors/scene
- **5. time:** animrig, depsgraph, editors/animation, editors/armature, ikplugin
- **6. what makes geometry:** editors/curve, editors/curves, editors/geometry, editors/gpencil_legacy, editors/grease_pencil, editors/lattice, editors/metaball, editors/physics, editors/pointcloud, functions, geometry, modifiers, nodes, nodes/function, nodes/geometry, nodes/intern, simulation
- **7. sight:** compositor, draw, editors/mask, editors/render, freestyle, gpu, nodes/composite, nodes/shader, nodes/texture, render, sequencer, shader_fx, intern/cycles
- **8. touch:** editors/asset, editors/gizmo_library, editors/include, editors/interface, editors/screen, editors/space_action, editors/space_api, editors/space_buttons, editors/space_clip, editors/space_console, editors/space_file, editors/space_graph, editors/space_image, editors/space_info, editors/space_nla, editors/space_node, editors/space_outliner, editors/space_project, editors/space_script, editors/space_sequencer, editors/space_spreadsheet, editors/space_statusbar, editors/space_text, editors/space_topbar, editors/space_userpref, editors/space_view3d, editors/transform, editors/undo, editors/util, windowmanager, intern/ghost, scripts/startup/bl_ui, scripts/presets
- **9. files:** blendthumb, blenfont, blenloader, blenloader_core, editors/io, editors/sound, imbuf, io
- **10. scripting:** python, the rest of scripts
- **11. the libraries:** extern/audaspace, extern/binreloc, extern/bullet2, extern/cuew, extern/curve_fit_nd, extern/fast_float, extern/gflags, extern/glog, extern/gmock, extern/gtest, extern/hipew, extern/mantaflow, extern/md4c, extern/quadriflow, extern/rangetree, extern/renderdoc, extern/tinygltf, extern/ufbx, extern/volk, extern/vulkan_memory_allocator, extern/wcwidth, extern/wintab, extern/xdnd, extern/xxhash, intern/clog, intern/dbus_dynload, intern/draco_bridge, intern/dualcon, intern/eigen, intern/guardedalloc, intern/iksolver, intern/itasc, intern/ktx_bridge, intern/libc_compat, intern/libmv, intern/mantaflow, intern/memutil, intern/meshoptimizer_bridge, intern/mikktspace, intern/opensubdiv, intern/openvdb, intern/profile, intern/quadriflow, intern/renderdoc_dynload, intern/rigidbody, intern/sky, intern/slim, intern/uriconvert, intern/utfconv, intern/wayland_dynload
- **12. alone:** cpucheck, datatoc
