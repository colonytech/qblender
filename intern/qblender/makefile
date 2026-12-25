# qblender: the scene as one nested world, written in glean. the law is printed both ways into native/scene.inc.
#   make law      print native/scene.inc from law/scene.lean, with glean
#   make lib      the face blender calls, as a shared library beside the add-on
#   make first    open the opening scene of blender and render it with qblender
# it takes a c11 compiler, a python 3 with bpy 5.x and numpy, and glean for make law.
GLEAN ?= glean
CC ?= cc
PYTHON ?= python3
SO := $(if $(filter Darwin,$(shell uname -s)),libqblender.dylib,libqblender.so)
.PHONY: law lib first
law:
	$(GLEAN) --law law/scene.lean > native/scene.inc
lib: addon/$(SO)
addon/$(SO): native/face.c native/scene.inc
	$(CC) -O3 -std=c11 -ffp-contract=off -fPIC -shared -Inative native/face.c -lm -o $@
first: lib
	$(PYTHON) tools/first.py first.png
