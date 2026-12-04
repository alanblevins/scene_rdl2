// Copyright 2026 DreamWorks Animation LLC
// SPDX-License-Identifier: Apache-2.0

#include "boost_python.h"
#include "py_scene_rdl2.h"

// scene_rdl2
#include <scene_rdl2/scene/rdl2/GeometrySet.h>
#include <scene_rdl2/scene/rdl2/ShadowReceiverSet.h>
using namespace scene_rdl2;

namespace py_scene_rdl2
{
    //------------------------------------
    // rdl2::ShadowReceiverSet
    //------------------------------------

    void
    registerShadowReceiverSetPyBinding()
    {
        // ShadowReceiverSet adds no methods of its own: it is a GeometrySet
        // with a "complement" attribute, read and set with get()/set().
        bp::class_<rdl2::ShadowReceiverSet,
                   std::shared_ptr<rdl2::ShadowReceiverSet>,
                   bp::bases<rdl2::GeometrySet>,
                   boost::noncopyable>("ShadowReceiverSet",
                                       "A GeometrySet of shadow receivers, assigned in a Layer to "
                                       "suppress shadows on the geometry in the set (or, with "
                                       "\"complement\", on the geometry not in it).",
                                       bp::no_init)

            .def(bp::init<const rdl2::SceneClass&, const std::string&>( (bp::arg("sceneClass"), bp::arg("name")) ))

            .def("declare",
                 &rdl2::ShadowReceiverSet::declare,
                 bp::arg("sceneClass"))
            .staticmethod("declare");
    }

} // namespace py_scene_rdl2

