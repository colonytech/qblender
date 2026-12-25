# qblender

blender, whole, written in glean.

qblender is a standalone blender. every component and every feature of blender is designated here as a world or a law of [glean](https://git.colony.technology/glean), and each is built until qblender stands on its own, with nothing of the original c and c++ beneath it.

## what glean changes

- every operator is a law. it is written once and forward, and its way back is printed from it.
- undo is the law read from its end. it keeps no history.
- the timeline is crossed on its rungs. any frame is as near as any other, forward or back.
- what blender keeps is a nest of worlds reached through one cursor. equal worlds are kept once, and a world at rest is kept nowhere.
- everything seen is a contact particle with an address. a pixel is an observer whose ray ends on particles.
- it compiles, runs and retrieves on [qbit](https://git.colony.technology/qbit) and [pbit](https://git.colony.technology/pbit).

## the whole of it

`qblender/inventory.json` lists what blender is made of, read from the source of blender itself: 5,709 items in 115 families, across 3,760,102 lines. [`qblender/GRAPH.md`](qblender/GRAPH.md) gives each item a node: the law or world that stands for it, and the gate that says so.

| family | items |
| --- | --- |
| operators, in 82 modules | 2,505 |
| structs | 1,035 |
| nodes | 567 |
| kernel modules | 346 |
| library | 259 |
| cycles: shading, closures, integrator and passes | 185 |
| interface | 97 |
| mesh operators | 87 |
| modifiers | 85 |
| python | 72 |
| dependency graph | 68 |
| carried libraries | 54 |
| brushes | 50 |
| geometry | 47 |
| strips and their effects | 41 |
| datablocks | 41 |
| window manager | 38 |
| eevee | 31 |
| constraints | 30 |
| editors | 21 |
| image formats | 14 |
| file formats | 10 |
| fcurve modifiers | 9 |
| shader effects | 9 |
| platforms | 8 |

a node passes when its law is written, seals, and is held against blender itself. `make graph` takes every gate against the files as they stand. a node has no place to say that it is done.

## where it stands

7 of 5,841 nodes pass: the inventory, the language and the stack. the laws come family by family, until the count is whole.

## layout

- `qblender/` holds qblender: the graph, the inventory, the laws as they are written, and the stack at the commits in `stack.lock`.
- the rest of the tree is blender as forked. each law is held against it until it is replaced.

## run it

```sh
cd qblender
make whole    # the inventory against the source of blender
make graph    # every gate, and GRAPH.md
```

## clone

```sh
git clone https://git.colony.technology/colonytech/qblender.git
```

## licence

this fork carries the licence of blender, the gnu general public licence, as the files of blender state it.
