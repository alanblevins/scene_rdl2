# Copyright 2026 DreamWorks Animation LLC
# SPDX-License-Identifier: Apache-2.0

"""SceneVariables. There is no C++ test file for this class;
TestSceneContext::testSceneVariables is mirrored in test_scene_context.py."""

import unittest

import scene_rdl2
from rdl2_test_util import Rdl2TestCase, make_context


class TestSceneVariables(Rdl2TestCase):

    def setUp(self):
        self.context = scene_rdl2.SceneContext()
        self.scene_vars = self.context.getSceneVariables()

    def test_is_scene_object(self):
        self.assertIsInstance(self.scene_vars, scene_rdl2.SceneObject)
        self.assertEqual(self.scene_vars.getName(), "__SceneVariables__")

    def test_resolution(self):
        self.assertEqual(self.scene_vars.get("image_width"), 1920)
        self.scene_vars.set("image_width", 640)
        self.scene_vars.set("image_height", 480)
        self.assertEqual(self.scene_vars.getRezedWidth(), 640)
        self.scene_vars.set("res", 2.0)
        self.assertEqual(self.scene_vars.getRezedWidth(), 320)
        self.assertEqual(self.scene_vars.getRezedHeight(), 240)

    def test_machines(self):
        self.assertEqual(self.scene_vars.getMachineId(), 0)
        self.assertEqual(self.scene_vars.getNumMachines(), 1)

    def test_debug_pixel(self):
        self.assertIsNone(self.scene_vars.getDebugPixel())
        self.scene_vars.set("debug_pixel", [10, 20])
        self.assertEqual(self.scene_vars.get("debug_pixel").toList(), [10, 20])
        self.assertEqual(self.scene_vars.getDebugPixel().toList(), [10, 20])

    def test_sub_viewport(self):
        self.assertIsNone(self.scene_vars.getSubViewport())
        self.scene_vars.set("sub_viewport", [0, 0, 9, 19])
        viewport = self.scene_vars.getSubViewport()
        self.assertIsInstance(viewport, scene_rdl2.HalfOpenViewport)
        self.assertEqual((viewport.minX, viewport.minY, viewport.maxX, viewport.maxY),
                         (0, 0, 9, 19))
        self.scene_vars.disableSubViewport()
        self.assertIsNone(self.scene_vars.getSubViewport())

    def test_rezed_windows(self):
        self.scene_vars.set("image_width", 640)
        self.scene_vars.set("image_height", 480)
        self.scene_vars.set("res", 2.0)
        full = scene_rdl2.HalfOpenViewport(0, 0, 320, 240)
        self.assertEqual(self.scene_vars.getRezedApertureWindow(), full)
        self.assertEqual(self.scene_vars.getRezedRegionWindow(), full)
        self.assertEqual(self.scene_vars.getRezedSubViewport(), full)
        self.scene_vars.set("debug_pixel", [10, 20])
        self.assertEqual(self.scene_vars.getRezedSubViewport(),
                         scene_rdl2.HalfOpenViewport(10, 20, 11, 21))

    def test_half_open_viewport(self):
        viewport = scene_rdl2.HalfOpenViewport(scene_rdl2.Vec2i(4, 2), scene_rdl2.Vec2i(0, 0))
        self.assertEqual((viewport.width(), viewport.height()), (4, 2))
        self.assertTrue(viewport.contains(3, 1))
        self.assertFalse(viewport.contains(4, 1))
        self.assertEqual(viewport.min().toList(), [0, 0])
        self.assertNotEqual(viewport, scene_rdl2.HalfOpenViewport(0, 0, 4, 3))

    def test_viewport_from_vectors(self):
        viewport = scene_rdl2.Viewport(scene_rdl2.Vec2i(0, 0), scene_rdl2.Vec2i(3, 1))
        self.assertEqual((viewport.width(), viewport.height()), (4, 2))
        self.assertTrue(viewport.contains(3, 1))
        self.assertEqual(viewport, scene_rdl2.Viewport(0, 0, 3, 1))

    def test_camera(self):
        context = make_context(proxy_mode=True)
        scene_vars = context.getSceneVariables()
        camera = context.createSceneObject("LibLadenCamera", "camera")
        scene_vars.set("camera", camera)
        self.assertEqual(scene_vars.get("camera").getName(), "camera")
        self.assertEqual(context.getPrimaryCamera().getName(), "camera")

        not_a_camera = context.createSceneObject("UserData", "data")
        with self.assertRaises(RuntimeError):
            scene_vars.set("camera", not_a_camera)


if __name__ == "__main__":
    unittest.main()
