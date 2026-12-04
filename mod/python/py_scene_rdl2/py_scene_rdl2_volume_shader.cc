// Copyright 2026 DreamWorks Animation LLC
// SPDX-License-Identifier: Apache-2.0

#include "boost_python.h"
#include "py_scene_rdl2.h"

// scene_rdl2
#include <scene_rdl2/scene/rdl2/VolumeShader.h>
using namespace scene_rdl2;

namespace py_scene_rdl2
{
    //------------------------------------
    // rdl2::VolumeShader
    //------------------------------------

    void
    registerVolumeShaderPyBinding()
    {
        // VolumeShader is abstract (its shading functions are implemented by
        // DSOs), so it has no Python constructor: get one from
        // SceneContext.createSceneObject() and SceneObject.toVolumeShader().
        bp::class_<rdl2::VolumeShader,
                   std::shared_ptr<rdl2::VolumeShader>,
                   bp::bases<rdl2::RootShader>,
                   boost::noncopyable>("VolumeShader",
                                       "A RootShader that shades volumes. VolumeShaders are assigned to "
                                       "geometry in a Layer.",
                                       bp::no_init)

            .def("declare",
                 &rdl2::VolumeShader::declare,
                 bp::arg("sceneClass"))
            .staticmethod("declare")

            .def("getBakeResolutionMode",
                 &rdl2::VolumeShader::getBakeResolutionMode,
                 "How the resolution of the baked volume grid is chosen (the \"bake_resolution_mode\" "
                 "attribute).")

            .def("getBakeDivisions",
                 &rdl2::VolumeShader::getBakeDivisions,
                 "The number of divisions of the baked volume grid (the \"bake_divisions\" attribute).")

            .def("getBakeVoxelSize",
                 &rdl2::VolumeShader::getBakeVoxelSize,
                 "The voxel size of the baked volume grid (the \"bake_voxel_size\" attribute).")

            .def("surfaceOpacityThreshold",
                 &rdl2::VolumeShader::surfaceOpacityThreshold,
                 "The accumulated opacity at which a volume is treated as a surface (the "
                 "\"surface_opacity_threshold\" attribute).")

            .def("isCutout",
                 &rdl2::VolumeShader::isCutout,
                 "True if this volume shader cuts out the volumes behind it.");
    }

} // namespace py_scene_rdl2

