// Copyright 2026 DreamWorks Animation LLC
// SPDX-License-Identifier: Apache-2.0

#include "boost_python.h"
#include "py_scene_rdl2.h"

// scene_rdl2
#include <scene_rdl2/scene/rdl2/DisplayFilter.h>
using namespace scene_rdl2;

namespace py_scene_rdl2
{
    //------------------------------------
    // rdl2::DisplayFilter
    //------------------------------------

    void
    registerDisplayFilterPyBinding()
    {
        // DisplayFilter is abstract (its filtering is implemented by DSOs), so it
        // has no Python constructor: get one from SceneContext.createSceneObject()
        // and SceneObject.toDisplayFilter().
        bp::class_<rdl2::DisplayFilter,
                   std::shared_ptr<rdl2::DisplayFilter>,
                   bp::bases<rdl2::SceneObject>,
                   boost::noncopyable>("DisplayFilter",
                                       "A filter applied to render outputs to produce a new image. Its "
                                       "filtering is implemented by a DSO.",
                                       bp::no_init)

            .def("declare",
                 &rdl2::DisplayFilter::declare,
                 bp::arg("sceneClass"))
            .staticmethod("declare");
    }

} // namespace py_scene_rdl2

