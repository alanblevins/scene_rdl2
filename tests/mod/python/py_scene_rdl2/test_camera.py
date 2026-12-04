# Copyright 2026 DreamWorks Animation LLC
# SPDX-License-Identifier: Apache-2.0

"""Camera methods. There is no C++ test file for this class. The test camera
DSO loads only as a proxy, so these use a proxy-mode context."""

import unittest

import scene_rdl2
from rdl2_test_util import Rdl2TestCase, make_context


class TestCamera(Rdl2TestCase):

    def setUp(self):
        self.context = make_context(proxy_mode=True)
        self.camera = self.context.createSceneObject("LibLadenCamera", "camera").toCamera()

    def test_medium(self):
        self.assertIsNone(self.camera.getMediumMaterial())
        self.assertIsNone(self.camera.getMediumGeometry())
        material = self.context.createSceneObject("FakeMaterial", "material")
        geometry = self.context.createSceneObject("FakeTeapot", "teapot")
        self.camera.set("medium_material", material)
        self.camera.set("medium_geometry", geometry)
        self.assertIsInstance(self.camera.getMediumMaterial(), scene_rdl2.Material)
        self.assertEqual(self.camera.getMediumMaterial().getName(), "material")
        self.assertEqual(self.camera.getMediumGeometry().getName(), "teapot")

    def test_lens_setters(self):
        # The base Camera (and so the proxy) ignores these; camera DSOs that
        # have a focal length or film aperture override them.
        self.camera.setFocalLength(35.0)
        self.camera.setFilmApertureWidth(24.0)


if __name__ == "__main__":
    unittest.main()
