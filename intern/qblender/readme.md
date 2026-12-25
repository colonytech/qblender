# qblender

the first quantum version of blender. this fork keeps blender whole and adds one render engine. its scene is a nested world written in [glean](https://git.colony.technology/glean).

## what stands

choose `qblender` as the render engine and render. the scene blender opens on comes out as contact particles.

- the cube is 64 grains to an edge. each grain is an address.
- the ground is grains without end. none of them is kept.
- every pixel is an observer. its ray ends on a grain and counts it.
- the whole scene is one cursor of 160 bytes, with 14 laws and 29 fns in `law/scene.lean`.
- every law has its way back printed from it. at every render the camera, the light, a turn and a million dates go out and come back, and the world returns to the byte.

measured on blender 5.3.1, linux x86_64, one lane: a picture of 1920 by 1080 asks 8,294,400 observers, who meet 8,448,455 grains, in 0.78 s.

## what it reads from blender

it reads where the camera stands and how long its glass is, where the light stands, and how the first mesh is turned. it takes the first mesh as the opening cube. other meshes, materials and the keys of the timeline come next.

## layout

- `law/scene.lean` holds the world.
- `native/scene.inc` holds what glean prints of it, both ways. it is never edited.
- `native/face.c` is the face blender calls. it holds no law of its own.
- `addon/__init__.py` is the render engine.
- `tools/first.py` opens the opening scene and renders it.

## run it

```sh
make lib
make first
```

`make law` prints `native/scene.inc` again with glean. `make first` takes a python that has `bpy` 5.x.

## licence

this fork carries the licence of blender, the gnu general public licence, as the files of blender state it.
