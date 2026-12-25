"""first.py OUT.png [WIDE TALL]: open blender's own opening scene and render it with qblender. run with a python that has bpy."""
import os, sys, time, importlib.util
import bpy
here = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
spec = importlib.util.spec_from_file_location("qblender", os.path.join(here, "addon", "__init__.py"))
qb = importlib.util.module_from_spec(spec); spec.loader.exec_module(qb); qb.register()
bpy.ops.wm.read_factory_settings()
s = bpy.context.scene
s.render.engine = 'QBLENDER'
s.render.resolution_x, s.render.resolution_y = (int(sys.argv[2]), int(sys.argv[3])) if len(sys.argv) > 3 else (1920, 1080)
s.render.resolution_percentage = 100
s.view_settings.view_transform = 'Standard'
s.render.image_settings.file_format = 'PNG'
s.render.filepath = os.path.abspath(sys.argv[1])
print("blender", bpy.app.version_string, "opens on", sorted(o.name for o in s.objects))
t0 = time.time(); bpy.ops.render.render(write_still=True)
print("qblender:", s["qblender_line"], "in %.2f s" % (time.time() - t0))
