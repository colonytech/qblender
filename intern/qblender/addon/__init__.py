"""qblender: blender's render, asked of one nested world written in glean.

the engine reads where blender's camera, light and cube stand, lays them into the scene's world through its laws, and
asks every pixel of that world. every observer's ray ends on a grain and counts it. nothing here works a pixel out."""
bl_info = {"name": "qblender", "author": "colony.technology", "version": (0, 1, 0), "blender": (5, 0, 0),
           "category": "Render", "description": "the scene as one nested world of contact particles, written in glean"}
import ctypes, math, os, sys
import bpy
import numpy as np
from mathutils import Vector

TURN = 1 << 32
_lib = None

def lib():
    global _lib
    if _lib is None:
        here = os.path.dirname(os.path.abspath(__file__))
        name = "libqblender.dylib" if sys.platform == "darwin" else "qblender.dll" if os.name == "nt" else "libqblender.so"
        _lib = ctypes.CDLL(os.path.join(here, name))
        _lib.qb_open.restype = ctypes.c_void_p
        _lib.qb_open.argtypes = [ctypes.c_int] * 3
        for f, n in ((_lib.qb_aim, 4), (_lib.qb_sun, 3), (_lib.qb_turn, 1), (_lib.qb_cross, 1)):
            f.argtypes = [ctypes.c_void_p] + [ctypes.c_int64] * n
            f.restype = None
        _lib.qb_render.argtypes = [ctypes.c_void_p, ctypes.c_void_p, ctypes.c_int]
        _lib.qb_render.restype = ctypes.c_uint64
        _lib.qb_returns.argtypes = [ctypes.c_void_p]
        _lib.qb_close.argtypes = [ctypes.c_void_p]
        _lib.qb_bytes.restype = ctypes.c_int64
    return _lib

def ours(v):
    """blender stands z up. the scene's world stands y up"""
    return Vector((v.x, v.z, -v.y))

def angle(a):
    return int(round(a / (2 * math.pi) * TURN))

class QBlender(bpy.types.RenderEngine):
    bl_idname = "QBLENDER"
    bl_label = "qblender"
    bl_use_preview = False

    def render(self, depsgraph):
        scene = depsgraph.scene
        r = scene.render
        wide = int(r.resolution_x * r.resolution_percentage / 100)
        tall = int(r.resolution_y * r.resolution_percentage / 100)
        sub = max(1, int(scene.get("qblender_observers", 2)))
        things = [o.evaluated_get(depsgraph) for o in scene.objects]
        cube = next((o for o in things if o.type == 'MESH'), None)
        light = next((o for o in things if o.type == 'LIGHT'), None)
        cam = scene.camera.evaluated_get(depsgraph)
        middle = cube.matrix_world.translation if cube else Vector((0, 0, 0))
        q = lib()
        w = q.qb_open(wide, tall, sub)
        try:
            # the camera: around, up, how far, and its glass in pixels
            p = ours(cam.matrix_world.translation - middle)
            far = p.length
            glass = cam.data.lens / cam.data.sensor_width * max(wide, tall) * sub
            q.qb_aim(w, angle(math.atan2(p.x, p.z)) - 536870912, angle(math.asin(p.y / far)) - 417542144,
                     int(round(far * 65536)) - 458752, int(round(glass)) - (tall * sub * 7) // 5)
            # the light: where it comes from
            if light:
                d = ours(light.matrix_world.to_3x3() @ Vector((0, 0, 1)) if light.data.type == 'SUN' else light.matrix_world.translation - middle).normalized()
                q.qb_sun(w, int(round(d.x * 16384)) + 9011, int(round(d.y * 16384)) - 12780, int(round(d.z * 16384)) - 4915)
            if cube:
                q.qb_turn(w, (-angle(cube.matrix_world.to_euler().z)) % TURN)
            q.qb_cross(w, int(round((scene.frame_current - scene.frame_start) * 120 * r.fps_base / r.fps)))
            back = q.qb_returns(w)
            px = np.empty(wide * tall * 4, dtype=np.float32)
            met = q.qb_render(w, px.ctypes.data, sub)
        finally:
            q.qb_close(w)
        result = self.begin_result(0, 0, wide, tall)
        result.layers[0].passes["Combined"].rect.foreach_set(px)
        self.end_result(result)
        scene["qblender_met"] = str(met)
        scene["qblender_line"] = f"{wide * tall * sub * sub} observers met {met} grains. a cursor of {q.qb_bytes()} bytes, {'returned to the byte' if back == 0 else 'NOT RETURNED'}"
        self.report({'INFO'}, scene["qblender_line"])

def register():
    bpy.utils.register_class(QBlender)

def unregister():
    bpy.utils.unregister_class(QBlender)
