// Copyright 2026 DreamWorks Animation LLC
// SPDX-License-Identifier: Apache-2.0

#include "boost_python.h"
#include "py_scene_rdl2.h"

// scene_rdl2
#include <scene_rdl2/scene/rdl2/Joint.h>
using namespace scene_rdl2;

namespace py_scene_rdl2
{
    //------------------------------------
    // rdl2::Joint
    //------------------------------------

    void
    registerJointPyBinding()
    {
        // Joint adds no methods of its own: it is a Node whose transform is
        // its "node_xform" attribute.
        bp::class_<rdl2::Joint,
                   std::shared_ptr<rdl2::Joint>,
                   bp::bases<rdl2::Node>,
                   boost::noncopyable>("Joint",
                                       "A Node in a skeleton hierarchy.",
                                       bp::no_init)

            .def(bp::init<const rdl2::SceneClass&, const std::string&>( (bp::arg("sceneClass"), bp::arg("name")) ))

            .def("declare",
                 &rdl2::Joint::declare,
                 bp::arg("sceneClass"))
            .staticmethod("declare");
    }

} // namespace py_scene_rdl2

