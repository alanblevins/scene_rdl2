# Copyright 2026 DreamWorks Animation LLC
# SPDX-License-Identifier: Apache-2.0

"""Mirrors tests/lib/scene/rdl2/TestSceneObject, and also covers the to*() casts.
See the bindings README for the "Mirrors" and "Omits" comments."""

import unittest

import scene_rdl2
from rdl2_test_util import EXTENSIVE_OBJECT_DEFAULTS, Rdl2TestCase, make_context, names


# Test DSO class -> (to*() cast that should succeed, Python type it returns,
# type name from getTypeName()).
CASTS = {
    "FakeTeapot": ("toGeometry", "Geometry",
                   "GENERIC (SceneObject) | NODE | GEOMETRY"),
    "FakeLight": ("toLight", "Light", "GENERIC (SceneObject) | NODE | LIGHT"),
    "FakeMaterial": ("toMaterial", "Material",
                     "GENERIC (SceneObject) | SHADER | ROOTSHADER | MATERIAL"),
    "FakeDisplacement": ("toDisplacement", "Displacement",
                         "GENERIC (SceneObject) | SHADER | ROOTSHADER | DISPLACEMENT"),
    "FakeVolumeShader": ("toVolumeShader", "VolumeShader",
                         "GENERIC (SceneObject) | SHADER | ROOTSHADER | VOLUMESHADER"),
}

BUILTIN_CASTS = {
    "GeometrySet": ("toGeometrySet", "GeometrySet"),
    "LightSet": ("toLightSet", "LightSet"),
    "Layer": ("toLayer", "Layer"),
    "TraceSet": ("toTraceSet", "TraceSet"),
    "LightFilterSet": ("toLightFilterSet", "LightFilterSet"),
    "ShadowSet": ("toShadowSet", "ShadowSet"),
    "ShadowReceiverSet": ("toShadowReceiverSet", "ShadowReceiverSet"),
    "UserData": ("toUserData", "UserData"),
    "Metadata": ("toMetadata", "Metadata"),
    "RenderOutput": ("toRenderOutput", "RenderOutput"),
}

ALL_CASTS = sorted({cast for cast, _ in BUILTIN_CASTS.values()} |
                   {cast for cast, _, _ in CASTS.values()} |
                   {"toCamera", "toEnvMap", "toMap", "toNormalMap", "toLightFilter",
                    "toDisplayFilter"})

RAMP4 = [[0, 1, 2, 3], [4, 5, 6, 7], [8, 9, 10, 11], [12, 13, 14, 15]]

# Values to set on each attribute, and the value get() should return. set()
# takes vectors, colors, and matrices as lists or tuples; matrices are flat,
# row-major lists of 16 values.
SET_VALUES = {
    "bool": False,
    "int": 7,
    "long": 2 ** 40,
    "float": 2.5,
    "double": 3.25,
    "string": "hello",
    "rgb": [1.0, 0.5, 0.25],
    "rgba": (1.0, 0.5, 0.25, 0.125),
    "vec2f": [5.0, 6.0],
    "vec2d": (7.0, 8.0),
    "vec3f": [1.0, 2.0, 3.5],
    "vec3d": [9.0, 8.0, 7.0],
    "vec4f": [1.0, 2.0, 3.0, 4.0],
    "vec4d": [4.0, 3.0, 2.0, 1.0],
    "mat4f": [float(i) for i in range(16)],
    "mat4d": tuple(float(i) for i in range(16, 32)),
    "bool_vector": [False, True, True],
    "int_vector": [1, 2, 3],
    "long_vector": [2 ** 40, 5],
    "float_vector": [0.5, 1.5],
    "double_vector": (0.25,),
    "string_vector": ["x", "y", "z"],
    "rgb_vector": [[1, 2, 3], [4, 5, 6]],
    "rgba_vector": [(1, 2, 3, 4)],
    "vec2f_vector": [[1, 2]],
    "vec2d_vector": [[1, 2]],
    "vec3f_vector": [[1, 2, 3]],
    "vec3d_vector": [[1, 2, 3]],
    "vec4f_vector": [[1, 2, 3, 4]],
    "vec4d_vector": [[1, 2, 3, 4]],
    "mat4f_vector": [list(range(16))],
    "mat4d_vector": [list(range(16))],
}

GET_TYPES = {
    "rgb": "Rgb", "rgba": "Rgba", "vec2f": "Vec2f", "vec2d": "Vec2d",
    "vec3f": "Vec3f", "vec3d": "Vec3d", "vec4f": "Vec4f", "vec4d": "Vec4d",
    "mat4f": "Mat4f", "mat4d": "Mat4d", "bool_vector": "BoolVector",
    "int_vector": "IntVector", "long_vector": "LongVector",
    "float_vector": "FloatVector", "double_vector": "DoubleVector",
    "string_vector": "StringVector", "rgb_vector": "RgbVector",
    "rgba_vector": "RgbaVector", "vec2f_vector": "Vec2fVector",
    "vec2d_vector": "Vec2dVector", "vec3f_vector": "Vec3fVector",
    "vec3d_vector": "Vec3dVector", "vec4f_vector": "Vec4fVector",
    "vec4d_vector": "Vec4dVector", "mat4f_vector": "Mat4fVector",
    "mat4d_vector": "Mat4dVector",
}


def rows(flat):
    return [list(flat[r * 4:r * 4 + 4]) for r in range(4)]


def expected_after_set(name):
    """get() returns matrices as rows, unlike the flat lists set() takes."""
    value = SET_VALUES[name]
    if name in ("mat4f", "mat4d"):
        return rows(value)
    if name in ("mat4f_vector", "mat4d_vector"):
        return [rows(m) for m in value]
    return value


class TestSceneObject(Rdl2TestCase):

    def setUp(self):
        self.context = make_context()
        self.obj = self.context.createSceneObject("ExtensiveObject", "obj")

    def values(self, name):
        return self.obj.get(name, 0), self.obj.get(name, 1)

    def delta_text(self):
        writer = scene_rdl2.AsciiWriter(self.context)
        writer.setDeltaEncoding(True)
        return writer.toString()

    def test_timestep_gets_and_sets(self):
        # Mirrors TestSceneObject::testTimestepGetsAndSets.

        # A non-blurrable attribute holds one value, whichever timestep is set.
        self.assertEqual(self.values("bool"), (True, True))
        self.obj.set("bool", False, 0)
        self.assertEqual(self.values("bool"), (False, False))
        self.obj.set("bool", True, 1)
        self.assertEqual(self.values("bool"), (True, True))

        # A blurrable attribute holds one value per timestep.
        self.assertEqual(self.values("int"), (42, 42))
        self.obj.set("int", 5, 0)
        self.assertEqual(self.values("int"), (5, 42))
        self.obj.set("int", 6, 1)
        self.assertEqual(self.values("int"), (5, 6))

        default = scene_rdl2.Rgb(0.1, 0.2, 0.3)
        begin = scene_rdl2.Rgb(0.4, 0.5, 0.6)
        end = scene_rdl2.Rgb(0.7, 0.8, 0.9)
        self.assertEqual(self.values("rgb"), (default, default))
        self.obj.set("rgb", [0.4, 0.5, 0.6], 0)
        self.assertEqual(self.values("rgb"), (begin, default))
        self.obj.set("rgb", [0.7, 0.8, 0.9], 1)
        self.assertEqual(self.values("rgb"), (begin, end))

        self.assertEqual(self.obj.get("float_vector", 0).toList(), [1.0, 2.0])
        self.assertEqual(self.obj.get("float_vector", 1).toList(), [1.0, 2.0])

    def test_vector_attribute_at_timestep(self):
        # Mirrors TestSceneObject::testTimestepGetsAndSets (the remainder).
        self.obj.set("float_vector", [9.0], 0)
        self.assertEqual(self.obj.get("float_vector", 0).toList(), [9.0])
        self.assertEqual(self.obj.get("float_vector", 1).toList(), [9.0])
        self.obj.set("float_vector", [8.0], 1)
        self.assertEqual(self.obj.get("float_vector", 0).toList(), [8.0])
        self.assertEqual(self.obj.get("float_vector", 1).toList(), [8.0])

    def test_non_blurrable_attributes_at_timestep(self):
        # Like C++, set() ignores the timestep for attributes that hold a
        # single value.
        other = self.context.createSceneObject("ExtensiveObject", "other")
        self.obj.set("scene_object", other, 1)
        self.assertEqual(self.obj.get("scene_object").getName(), "other")
        self.obj.set("string", "end", 1)
        self.assertEqual(self.values("string"), ("end", "end"))
        self.obj.set("vec3f_vector", [[1, 2, 3]], 1)
        self.assertValuesEqual(self.obj.get("vec3f_vector", 0), [[1, 2, 3]])

    def test_simple_gets_and_sets(self):
        # Mirrors TestSceneObject::testSimpleGetsAndSets.
        self.assertTrue(self.obj.get("bool"))
        self.obj.set("bool", False)
        self.assertFalse(self.obj.get("bool"))

        # Without a timestep, set() writes both timesteps.
        self.assertEqual(self.obj.get("int"), 42)
        self.obj.set("int", 7)
        self.assertEqual(self.obj.get("int"), 7)
        self.assertEqual(self.obj.get("int", 0), 7)
        self.assertEqual(self.obj.get("int", 1), 7)

        self.assertEqual(self.obj.get("rgb"), scene_rdl2.Rgb(0.1, 0.2, 0.3))
        self.obj.set("rgb", [0.4, 0.5, 0.6])
        self.assertEqual(self.obj.get("rgb"), scene_rdl2.Rgb(0.4, 0.5, 0.6))
        self.assertEqual(self.obj.get("rgb", 0), scene_rdl2.Rgb(0.4, 0.5, 0.6))
        self.assertEqual(self.obj.get("rgb", 1), scene_rdl2.Rgb(0.4, 0.5, 0.6))

        self.assertEqual(self.obj.get("float_vector").toList(), [1.0, 2.0])
        self.obj.set("float_vector", [0.5, 1.5])
        self.assertEqual(self.obj.get("float_vector").toList(), [0.5, 1.5])

    def test_convenience_gets_and_sets(self):
        # Mirrors TestSceneObject::testConvenienceGetsAndSets.
        # Omits: its gets and sets, which C++ makes by name rather than by
        # AttributeKey. Python only has the by-name form, so the two tests
        # above already make them. Also get<String>("bool") raising TypeError:
        # Python's get() is not typed; it returns the attribute's own type.
        with self.assertRaises(ValueError):
            self.obj.get("not an attribute")
        with self.assertRaises(ValueError):
            self.obj.set("not an attribute", True)
        with self.assertRaises(TypeError):
            self.obj.set("bool", "string value")
        with self.assertRaises(ValueError):
            self.obj.get("not an attribute", 0)
        with self.assertRaises(ValueError):
            self.obj.set("not an attribute", True, 0)
        with self.assertRaises(TypeError):
            self.obj.set("bool", "string value", 0)

    def test_reset_to_default(self):
        # Mirrors TestSceneObject::testResetToDefault.
        # Omits: the AttributeKey overload, which is not bound. Python resets by
        # name only.
        self.obj.set("int", 9001)
        self.obj.set("string", "hello")
        self.obj.set("long", 9002)
        self.obj.beginUpdate()
        self.obj.resetToDefault("int")
        self.obj.resetToDefault("string")
        self.obj.endUpdate()
        self.assertEqual(self.obj.get("int"), 42)
        self.assertEqual(self.obj.get("string"), "pizza")
        self.assertEqual(self.obj.get("long"), 9002)
        with self.assertRaises(RuntimeError):
            self.obj.resetToDefault("int")

    def test_reset_all_to_default(self):
        # Mirrors TestSceneObject::testResetAllToDefault.
        self.obj.set("int", 9001)
        self.obj.set("string", "hello")
        self.obj.set("long", 9002)
        self.obj.beginUpdate()
        self.obj.resetAllToDefault()
        self.obj.endUpdate()
        self.assertEqual(self.obj.get("int"), 42)
        self.assertEqual(self.obj.get("string"), "pizza")
        self.assertEqual(self.obj.get("long"), 43)
        with self.assertRaises(RuntimeError):
            self.obj.resetAllToDefault()

    def test_attribute_set_mask(self):
        # Mirrors TestSceneObject::testAttributeSetMask.
        # The C++ test reads mAttributeSetMask directly. Delta-encoded output
        # holds exactly the attributes whose bit is set, so this reads the mask
        # through AsciiWriter; test_is_attribute_set reads it with isAttributeSet().
        def assert_mask(expected):
            text = self.delta_text()
            for attribute in ('["int"]', '["string"]'):
                (self.assertIn if expected else self.assertNotIn)(attribute, text)

        assert_mask(False)
        self.obj.beginUpdate()
        self.obj.resetToDefault("int")
        self.obj.resetToDefault("string")
        self.obj.endUpdate()
        assert_mask(False)

        self.obj.set("int", 9001)
        self.obj.set("string", "hello")
        assert_mask(True)
        self.obj.commitChanges()
        assert_mask(False)

        # Setting the same value again is not a change.
        self.obj.set("int", 9001)
        self.obj.set("string", "hello")
        assert_mask(False)

        self.obj.beginUpdate()
        self.obj.resetToDefault("int")
        self.obj.resetToDefault("string")
        self.obj.endUpdate()
        assert_mask(True)

    def test_is_attribute_set(self):
        # Mirrors TestSceneObject::testAttributeSetMask.
        def assert_set(expected):
            for name in ("int", "string"):
                self.assertEqual(self.obj.isAttributeSet(name), expected)

        assert_set(False)
        self.obj.beginUpdate()
        self.obj.resetToDefault("int")
        self.obj.resetToDefault("string")
        self.obj.endUpdate()
        assert_set(False)

        self.obj.set("int", 9001)
        self.obj.set("string", "hello")
        assert_set(True)
        self.obj.commitChanges()
        assert_set(False)

        self.obj.set("int", 9001)
        self.obj.set("string", "hello")
        assert_set(False)

        self.obj.beginUpdate()
        self.obj.resetToDefault("int")
        self.obj.resetToDefault("string")
        self.obj.endUpdate()
        assert_set(True)

    def test_attribute_queries_take_names_or_attributes(self):
        attribute = self.obj.getSceneClass().getAttribute("int")
        self.obj.set("int", 9001)
        self.assertTrue(self.obj.isAttributeSet(attribute))
        self.assertTrue(self.obj.isAttributeSet("int"))
        self.assertFalse(self.obj.isAttributeSet("float"))

        # Another object of the same class shares its Attributes.
        other = self.context.createSceneObject("ExtensiveObject", "other")
        self.assertFalse(other.isAttributeSet(attribute))

    def test_attribute_queries_reject_bad_attributes(self):
        user_data = self.context.createSceneObject("UserData", "data")
        foreign = user_data.getSceneClass().getAttribute(user_data.getAttributeNames()[0])
        for query in (self.obj.isAttributeSet, self.obj.isDefault,
                      self.obj.isDefaultAndUnbound, self.obj.hasChanged,
                      self.obj.hasBindingChanged):
            with self.subTest(query.__name__):
                with self.assertRaises(ValueError):
                    query("no_such_attribute")
                with self.assertRaises(ValueError):
                    query(foreign)
                with self.assertRaises(TypeError):
                    query(3)

    def test_is_default(self):
        self.assertTrue(self.obj.isDefault("int"))
        self.assertTrue(self.obj.isDefaultAndUnbound("int"))
        self.obj.set("int", 9001)
        self.assertFalse(self.obj.isDefault("int"))
        self.obj.set("int", 42)
        self.assertTrue(self.obj.isDefault("int"))

        # A blurrable attribute is default only if it is at both timesteps.
        self.obj.set("int", 5, 1)
        self.assertFalse(self.obj.isDefault("int"))
        self.obj.set("int", 42, 1)

        target = self.context.createSceneObject("ExtensiveObject", "target")
        self.obj.setBinding("string", target)
        self.assertTrue(self.obj.isDefault("string"))
        self.assertFalse(self.obj.isDefaultAndUnbound("string"))

    def test_is_dirty(self):
        self.assertTrue(self.obj.isDirty())
        self.obj.commitChanges()
        self.assertFalse(self.obj.isDirty())
        self.obj.set("int", 42)
        self.assertFalse(self.obj.isDirty())
        self.obj.set("int", 9001)
        self.assertTrue(self.obj.isDirty())
        self.obj.commitChanges()
        self.obj.markAttributeChanged("float")
        self.assertTrue(self.obj.isDirty())

    def test_has_changed(self):
        # A new object reports every value as changed and no binding as
        # changed; only the renderer's update pass clears them.
        self.assertTrue(self.obj.hasChanged("int"))
        self.assertFalse(self.obj.hasBindingChanged("string"))
        self.obj.commitChanges()
        self.assertTrue(self.obj.hasChanged("int"))

        target = self.context.createSceneObject("ExtensiveObject", "target")
        self.obj.setBinding("string", target)
        self.assertTrue(self.obj.hasBindingChanged("string"))
        self.assertFalse(self.obj.hasBindingChanged("float"))

    def test_is_a(self):
        Interface = scene_rdl2.SceneObjectInterface
        teapot = self.context.createSceneObject("FakeTeapot", "teapot")
        for interface in (Interface.GENERIC, Interface.NODE, Interface.GEOMETRY):
            self.assertTrue(teapot.isA(interface))
        self.assertFalse(teapot.isA(Interface.LIGHT))
        self.assertTrue(self.obj.isA(Interface.GENERIC))
        self.assertFalse(self.obj.isA(Interface.GEOMETRY))

    def test_bindings(self):
        # Mirrors TestSceneObject::testBindings.
        target = self.context.createSceneObject("ExtensiveObject", "target")
        self.assertIsNone(self.obj.getBinding("string"))
        self.obj.setBinding("string", target)
        self.assertEqual(self.obj.getBinding("string").getName(), "target")
        with self.assertRaises(RuntimeError):
            self.obj.setBinding("float", target)
        with self.assertRaises(RuntimeError):
            self.obj.getBinding("float")

        self.obj.setBinding("string", None)
        self.assertIsNone(self.obj.getBinding("string"))

    def test_set_inside_explicit_update(self):
        # set() and setBinding() open their own update only when none is active,
        # so they also work batched inside beginUpdate()/endUpdate(), the way
        # the C++ tests call them.
        target = self.context.createSceneObject("ExtensiveObject", "target")
        self.obj.beginUpdate()
        self.obj.set("int", 1)
        self.obj.set("float", 2.0, scene_rdl2.AttributeTimestep.TIMESTEP_END)
        self.obj.set("vec3f", [4, 5, 6])
        self.obj.set("scene_object", target)
        self.obj.setBinding("string", target)
        self.obj.resetToDefault("long")
        self.assertTrue(self.obj.isUpdateActive())
        self.obj.endUpdate()
        self.assertFalse(self.obj.isUpdateActive())
        self.assertEqual(self.obj.get("int"), 1)
        self.assertEqual(self.obj.get("float", 1), 2.0)
        self.assertEqual(self.obj.get("vec3f").toList(), [4.0, 5.0, 6.0])
        self.assertEqual(self.obj.get("scene_object").getName(), "target")
        self.assertEqual(self.obj.getBinding("string").getName(), "target")
        self.assertEqual(self.obj.get("long"), 43)

    def test_standalone_set_closes_its_update(self):
        target = self.context.createSceneObject("ExtensiveObject", "target")
        self.assertFalse(self.obj.isUpdateActive())
        self.obj.set("int", 1)
        self.obj.setBinding("string", target)
        self.assertFalse(self.obj.isUpdateActive())
        # A failed set() leaves no update open behind it.
        with self.assertRaises(TypeError):
            self.obj.set("int", 3.5)
        self.assertFalse(self.obj.isUpdateActive())
        # ...and does not close one the caller opened.
        self.obj.beginUpdate()
        with self.assertRaises(TypeError):
            self.obj.set("int", 3.5)
        self.assertTrue(self.obj.isUpdateActive())
        self.obj.endUpdate()

    def test_update_misuse_raises(self):
        # Mismatched beginUpdate()/endUpdate() raise instead of aborting.
        with self.assertRaises(RuntimeError):
            self.obj.endUpdate()
        self.obj.beginUpdate()
        with self.assertRaises(RuntimeError):
            self.obj.beginUpdate()
        self.assertTrue(self.obj.isUpdateActive())
        self.obj.endUpdate()
        with self.assertRaises(RuntimeError):
            self.obj.endUpdate()
        self.obj.set("int", 1)
        self.assertEqual(self.obj.get("int"), 1)

    def test_attribute_names_and_types(self):
        names_and_types = self.obj.getAttributeNamesAndTypes()
        scene_class = self.obj.getSceneClass()
        self.assertEqual(names_and_types,
                         {name: scene_class.getAttribute(name).getTypeName()
                          for name in EXTENSIVE_OBJECT_DEFAULTS})
        self.assertEqual(names_and_types["mat4d_vector"], "Mat4dVector")
        self.assertEqual(self.obj.getAttributeNames(), list(EXTENSIVE_OBJECT_DEFAULTS))
        self.assertEqual(self.obj.getAttributeCount(), len(EXTENSIVE_OBJECT_DEFAULTS))
        self.assertEqual(self.obj.getAttributeAt(0).getName(), "bool")
        self.assertEqual(self.obj.getAttributeNamesAndIndices()["long"], 2)

    def test_defaults(self):
        for name, expected in EXTENSIVE_OBJECT_DEFAULTS.items():
            with self.subTest(name):
                self.assertValuesAlmostEqual(self.obj.get(name), expected)

    def test_get_return_types(self):
        for name, type_name in GET_TYPES.items():
            with self.subTest(name):
                self.assertIsInstance(self.obj.get(name), getattr(scene_rdl2, type_name))
        self.assertIsInstance(self.obj.get("int"), int)
        self.assertIsInstance(self.obj.get("double"), float)
        self.assertIsInstance(self.obj.get("string"), str)
        self.assertIsInstance(self.obj.get("scene_object_vector"), scene_rdl2.SceneObjectVector)

    def test_scene_object_vector_type(self):
        value = self.obj.get("scene_object_vector")
        self.assertIsInstance(value, scene_rdl2.SceneObjectVector)
        self.assertIs(type(scene_rdl2.SceneObjectVector([self.obj])), type(value))
        self.assertEqual(names(scene_rdl2.SceneObjectVector([self.obj]).toList()), ["obj"])
        light_set = self.context.createSceneObject("LightSet", "lights").toLightSet()
        self.assertIsInstance(light_set.getLights(), scene_rdl2.SceneObjectVector)

    def test_set_and_get_every_type(self):
        for name in SET_VALUES:
            with self.subTest(name):
                self.obj.set(name, SET_VALUES[name])
                self.assertValuesAlmostEqual(self.obj.get(name), expected_after_set(name))

    def test_set_int_into_float(self):
        self.obj.set("float", 3)
        self.assertEqual(self.obj.get("float"), 3.0)

    def test_scene_object_attributes(self):
        other = self.context.createSceneObject("ExtensiveObject", "other")
        self.obj.set("scene_object", other)
        self.assertEqual(self.obj.get("scene_object").getName(), "other")
        self.obj.set("scene_object", None)
        self.assertIsNone(self.obj.get("scene_object"))

        self.obj.set("scene_object_vector", [other, self.obj])
        self.assertEqual(names(self.obj.get("scene_object_vector").toList()),
                         ["other", "obj"])

    def test_float_into_int_raises(self):
        with self.assertRaises(TypeError):
            self.obj.set("int", 3.5)
        self.assertEqual(self.obj.get("int"), 42)

    def test_wrong_size_raises(self):
        with self.assertRaises(IndexError):
            self.obj.set("vec3f", [1.0, 2.0])
        with self.assertRaises(ValueError):
            self.obj.set("mat4f", [1.0, 2.0, 3.0])
        with self.assertRaises(ValueError):
            self.obj.set("mat4f", RAMP4)

    def test_set_matrix_vector_from_matrix_objects(self):
        self.obj.set("mat4f_vector", [scene_rdl2.Mat4f(RAMP4), scene_rdl2.Mat4f(RAMP4)])
        self.assertValuesAlmostEqual(self.obj.get("mat4f_vector"), [RAMP4, RAMP4])
        self.obj.set("mat4d_vector", (scene_rdl2.Mat4d(RAMP4),))
        self.assertValuesAlmostEqual(self.obj.get("mat4d_vector"), [RAMP4])
        with self.assertRaises(TypeError):
            self.obj.set("mat4d_vector", [scene_rdl2.Vec3f(1, 2, 3)])
        self.assertValuesAlmostEqual(self.obj.get("mat4d_vector"), [RAMP4])

    def test_set_primitive_vector_rejects_container_objects(self):
        with self.assertRaises(RuntimeError):
            self.obj.set("int_vector", self.obj.get("int_vector"))

    def test_set_vector_attribute_from_math_object(self):
        self.obj.set("vec3f", scene_rdl2.Vec3f(4, 5, 6))
        self.assertEqual(self.obj.get("vec3f").toList(), [4.0, 5.0, 6.0])
        self.obj.set("rgb", scene_rdl2.Rgb(0.5, 0.25, 0.125))
        self.assertEqual(self.obj.get("rgb").toList(), [0.5, 0.25, 0.125])
        self.obj.set("vec2d", scene_rdl2.Vec2d(1.5, 2.5))
        self.assertEqual(self.obj.get("vec2d").toList(), [1.5, 2.5])
        self.obj.set("rgba", scene_rdl2.Rgba(0.5, 0.25, 0.125, 1))
        self.assertEqual(self.obj.get("rgba").toList(), [0.5, 0.25, 0.125, 1.0])

    def test_set_matrix_attribute_from_math_object(self):
        self.obj.set("mat4f", scene_rdl2.Mat4f(RAMP4))
        self.assertEqual(self.obj.get("mat4f").toList(), RAMP4)

    def test_set_math_object_at_timestep(self):
        self.obj.set("vec3f", scene_rdl2.Vec3f(7, 8, 9), 1)
        self.assertEqual(self.obj.get("vec3f", 0).toList(), [1.0, 2.0, 3.0])
        self.assertEqual(self.obj.get("vec3f", 1).toList(), [7.0, 8.0, 9.0])
        self.obj.set("mat4f", scene_rdl2.Mat4f(RAMP4), 1)
        self.assertEqual(self.obj.get("mat4f", 1).toList(), RAMP4)

    def test_set_wrong_math_object_raises(self):
        for name, value in (("vec3f", scene_rdl2.Rgb(1, 2, 3)),
                            ("rgb", "red"),
                            ("mat4f", scene_rdl2.Vec3f(1, 2, 3))):
            with self.subTest(name):
                before = self.obj.get(name).toList()
                # The message names the type of the rejected value.
                message = "not " + type(value).__name__ + "$"
                with self.assertRaisesRegex(TypeError, message):
                    self.obj.set(name, value)
                with self.assertRaisesRegex(TypeError, message):
                    self.obj.set(name, value, 1)
                self.assertEqual(self.obj.get(name).toList(), before)
                self.assertFalse(self.obj.isUpdateActive())

    def test_timestep_defaults_and_enum(self):
        # get() without a timestep returns the TIMESTEP_BEGIN value.
        self.obj.set("float", 9.0, 1)
        self.assertEqual(self.obj.get("float"), 1.0)

        self.obj.set("int", 5, scene_rdl2.AttributeTimestep.TIMESTEP_END)
        self.assertEqual(self.obj.get("int", scene_rdl2.AttributeTimestep.TIMESTEP_BEGIN), 42)
        self.assertEqual(self.obj.get("int", scene_rdl2.AttributeTimestep.TIMESTEP_END), 5)

    def test_vector_and_matrix_timesteps(self):
        self.obj.set("vec3f", [7, 8, 9], 1)
        self.assertEqual(self.obj.get("vec3f", 1).toList(), [7.0, 8.0, 9.0])
        self.assertEqual(self.obj.get("vec3f", 0).toList(), [1.0, 2.0, 3.0])
        self.obj.set("mat4d", [float(i) for i in range(16)], 1)
        self.assertEqual(self.obj.get("mat4d", 1).toList(), RAMP4)

    def test_invalid_timestep_raises(self):
        with self.assertRaises(ValueError):
            self.obj.get("float", 2)
        with self.assertRaises(RuntimeError):
            self.obj.set("float", 1.0, 2)

    def test_mark_attribute_changed(self):
        self.context.commitAllChanges()
        self.assertNotIn('["int"]', self.delta_text())
        self.obj.markAttributeChanged("int")
        self.assertIn('["int"]', self.delta_text())

    def test_casts_and_type_names(self):
        for class_name, (cast, type_name, full_type_name) in CASTS.items():
            with self.subTest(class_name):
                obj = self.context.createSceneObject(class_name, class_name.lower())
                self.assertEqual(obj.getTypeName(), full_type_name)
                self.assertIsInstance(getattr(obj, cast)(), getattr(scene_rdl2, type_name))
                for other in ALL_CASTS:
                    if other != cast:
                        self.assertIsNone(getattr(obj, other)(), other)

    def test_node_and_shader_casts(self):
        teapot = self.context.createSceneObject("FakeTeapot", "teapot")
        self.assertIsInstance(teapot.toNode(), scene_rdl2.Node)
        material = self.context.createSceneObject("FakeMaterial", "material")
        self.assertIsNone(material.toNode())

    def test_volume_shader(self):
        volume = self.context.createSceneObject("FakeVolumeShader", "volume").toVolumeShader()
        self.assertIsInstance(volume, scene_rdl2.RootShader)
        self.assertEqual(volume.getBakeResolutionMode(), volume.get("bake_resolution_mode"))
        self.assertEqual(volume.getBakeDivisions(), 100)
        self.assertEqual(volume.getBakeVoxelSize(), 10.0)
        self.assertEqual(volume.surfaceOpacityThreshold(), 0.5)
        volume.set("bake_divisions", 50)
        self.assertEqual(volume.getBakeDivisions(), 50)
        self.assertFalse(volume.isCutout())

    def test_generic_object(self):
        obj = self.context.createSceneObject("ExampleObject", "example")
        self.assertEqual(obj.getType(), scene_rdl2.SceneObjectInterface.GENERIC)
        self.assertIsNone(obj.toGeometry())


class TestBuiltinSceneObjects(Rdl2TestCase):
    """SceneObject behavior that needs no DSOs."""

    def setUp(self):
        self.context = scene_rdl2.SceneContext()

    def test_get_class(self):
        # Mirrors TestSceneObject::testGetClass.
        obj = self.context.createSceneObject("UserData", "/scene/data")
        self.assertIsInstance(obj, scene_rdl2.SceneObject)
        self.assertEqual(obj.getSceneClass().getName(), "UserData")

    def test_get_name(self):
        # Mirrors TestSceneObject::testGetName.
        obj = self.context.createSceneObject("UserData", "/scene/data")
        self.assertEqual(obj.getName(), "/scene/data")

    def test_get_type(self):
        obj = self.context.createSceneObject("UserData", "/scene/data")
        # getType() returns a bitmask of every interface the object implements.
        interfaces = scene_rdl2.SceneObjectInterface
        self.assertEqual(int(obj.getType()),
                         int(interfaces.GENERIC) | int(interfaces.USERDATA))

    def test_casts(self):
        for class_name, (cast, type_name) in BUILTIN_CASTS.items():
            with self.subTest(class_name):
                obj = self.context.createSceneObject(class_name, class_name.lower())
                self.assertIsInstance(getattr(obj, cast)(), getattr(scene_rdl2, type_name))
                for other in ALL_CASTS:
                    # A Layer is also a TraceSet, a ShadowSet a LightSet, and a
                    # ShadowReceiverSet a GeometrySet.
                    if other != cast and (class_name, other) not in (
                            ("Layer", "toTraceSet"), ("ShadowSet", "toLightSet"),
                            ("ShadowReceiverSet", "toGeometrySet")):
                        self.assertIsNone(getattr(obj, other)(), other)

    def test_layer_is_a_trace_set(self):
        layer = self.context.createSceneObject("Layer", "layer")
        self.assertIsInstance(layer.toLayer(), scene_rdl2.TraceSet)
        self.assertIsInstance(layer.toTraceSet(), scene_rdl2.TraceSet)
        self.assertEqual(layer.getTypeName(), "GENERIC (SceneObject) | LAYER")
        trace_set = self.context.createSceneObject("TraceSet", "traces")
        self.assertEqual(trace_set.getTypeName(), "GENERIC (SceneObject) | TRACESET")


if __name__ == "__main__":
    unittest.main()
