# Copyright 2026 DreamWorks Animation LLC
# SPDX-License-Identifier: Apache-2.0

"""Metadata. There is no C++ test file for this class; TestAscii and TestBinary
cover its serialization."""

import unittest

import scene_rdl2
from rdl2_test_util import Rdl2TestCase, read_scene, write_scene


class TestMetadata(Rdl2TestCase):

    def test_attributes(self):
        context = scene_rdl2.SceneContext()
        metadata = context.createSceneObject("Metadata", "metadata").toMetadata()
        metadata.setAttributes(["frame", "artist"], ["int", "string"], ["12", "me"])
        self.assertEqual(metadata.getAttributeNames().toList(), ["frame", "artist"])
        self.assertEqual(metadata.getAttributeTypes().toList(), ["int", "string"])
        self.assertEqual(metadata.getAttributeValues().toList(), ["12", "me"])

    def test_attributes_set_directly_are_tracked(self):
        context = scene_rdl2.SceneContext()
        metadata = context.createSceneObject("Metadata", "metadata")
        context.commitAllChanges()
        metadata.set("name", ["frame"])
        metadata.set("type", ["int"])
        metadata.set("value", ["12"])
        writer = scene_rdl2.AsciiWriter(context)
        writer.setDeltaEncoding(True)
        self.assertIn('Metadata("metadata")', writer.toString())

    def test_set_attributes_is_tracked(self):
        context = scene_rdl2.SceneContext()
        metadata = context.createSceneObject("Metadata", "metadata").toMetadata()
        context.commitAllChanges()
        metadata.setAttributes(["frame"], ["int"], ["12"])
        writer = scene_rdl2.AsciiWriter(context)
        writer.setDeltaEncoding(True)
        self.assertIn('Metadata("metadata")', writer.toString())

    def test_set_attributes_survives_binary_round_trip(self):
        # BinaryWriter skips attributes it considers unset.
        context = scene_rdl2.SceneContext()
        metadata = context.createSceneObject("Metadata", "metadata").toMetadata()
        metadata.setAttributes(["frame", "artist"], ["int", "string"], ["12", "me"])
        path = self.temp_path("metadata.rdlb")
        write_scene(context, path)
        result = scene_rdl2.SceneContext()
        read_scene(result, path)
        copy = result.getSceneObject("metadata").toMetadata()
        self.assertEqual(copy.getAttributeNames().toList(), ["frame", "artist"])
        self.assertEqual(copy.getAttributeValues().toList(), ["12", "me"])

if __name__ == "__main__":
    unittest.main()
