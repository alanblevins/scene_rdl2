# Copyright 2026 DreamWorks Animation LLC
# SPDX-License-Identifier: Apache-2.0

"""Geometry getters. There is no C++ test file for this class. The test camera
DSO loads only as a proxy, so these use a proxy-mode context."""

import unittest

import scene_rdl2
from rdl2_test_util import Rdl2TestCase, make_context


class TestGeometry(Rdl2TestCase):

    def setUp(self):
        self.context = make_context(proxy_mode=True)
        self.geometry = self.context.createSceneObject("FakeTeapot", "teapot").toGeometry()

    def test_defaults(self):
        self.assertFalse(self.geometry.getReverseNormals())
        self.assertEqual(self.geometry.getRayEpsilon(), 0.0)
        self.assertEqual(self.geometry.getShadowRayEpsilon(), 0.0)
        self.assertEqual(self.geometry.getShadowReceiverLabel(), "")
        self.assertEqual(self.geometry.getShadowExclusionMappings(), "")
        self.assertIsNone(self.geometry.getDicingCamera())
        self.assertFalse(self.geometry.getUseLocalMotionBlur())
        self.assertFalse(self.geometry.getUseLocalCameraMotionBlur())

    def test_getters_follow_attributes(self):
        camera = self.context.createSceneObject("LibLadenCamera", "camera")
        geometry = self.geometry
        geometry.set("reverse_normals", True)
        geometry.set("ray_epsilon", 0.25)
        geometry.set("shadow_ray_epsilon", 0.5)
        geometry.set("shadow_receiver_label", "receiver")
        geometry.set("shadow_exclusion_mappings", "a:b")
        geometry.set("dicing_camera", camera)
        geometry.set("use_local_motion_blur", True)
        geometry.set("use_local_camera_motion_blur", True)
        self.assertTrue(geometry.getReverseNormals())
        self.assertEqual(geometry.getRayEpsilon(), 0.25)
        self.assertEqual(geometry.getShadowRayEpsilon(), 0.5)
        self.assertEqual(geometry.getShadowReceiverLabel(), "receiver")
        self.assertEqual(geometry.getShadowExclusionMappings(), "a:b")
        self.assertEqual(geometry.getDicingCamera().getName(), "camera")
        self.assertTrue(geometry.getUseLocalMotionBlur())
        self.assertTrue(geometry.getUseLocalCameraMotionBlur())


if __name__ == "__main__":
    unittest.main()
