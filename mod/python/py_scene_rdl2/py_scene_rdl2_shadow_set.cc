// Copyright 2026 DreamWorks Animation LLC
// SPDX-License-Identifier: Apache-2.0

#include "boost_python.h"
#include "py_scene_rdl2.h"

// scene_rdl2
#include <scene_rdl2/scene/rdl2/LightSet.h>
#include <scene_rdl2/scene/rdl2/ShadowSet.h>
using namespace scene_rdl2;

namespace py_scene_rdl2
{
    //------------------------------------
    // rdl2::ShadowSet
    //------------------------------------

    void
    registerShadowSetPyBinding()
    {
        // ShadowSet adds no methods of its own: it is a LightSet whose lights
        // cast no shadows on the geometry it is assigned to in a Layer.
        bp::class_<rdl2::ShadowSet,
                   std::shared_ptr<rdl2::ShadowSet>,
                   bp::bases<rdl2::LightSet>,
                   boost::noncopyable>("ShadowSet",
                                       "A LightSet whose lights cast no shadows on the geometry it is "
                                       "assigned to in a Layer.",
                                       bp::no_init)

            .def(bp::init<const rdl2::SceneClass&, const std::string&>( (bp::arg("sceneClass"), bp::arg("name")) ))

            .def("declare",
                 &rdl2::ShadowSet::declare,
                 bp::arg("sceneClass"))
            .staticmethod("declare");
    }

} // namespace py_scene_rdl2

