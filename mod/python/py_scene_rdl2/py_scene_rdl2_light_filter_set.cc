// Copyright 2026 DreamWorks Animation LLC
// SPDX-License-Identifier: Apache-2.0

#include "boost_python.h"
#include "py_scene_rdl2.h"
#include "py_scene_rdl2_helpers.h"

// scene_rdl2
#include <scene_rdl2/scene/rdl2/LightFilter.h>
#include <scene_rdl2/scene/rdl2/LightFilterSet.h>
using namespace scene_rdl2;

namespace py_scene_rdl2
{
    //------------------------------------
    // rdl2::LightFilterSet
    //------------------------------------

    SceneObjectVectorWrapper
    PyLightFilterSet_getLightFilters(rdl2::LightFilterSet& self)
    {
        return SceneObjectVectorWrapper{ self.getLightFilters() };
    }

    void
    registerLightFilterSetPyBinding()
    {
        bp::class_<rdl2::LightFilterSet,
                   std::shared_ptr<rdl2::LightFilterSet>,
                   bp::bases<rdl2::SceneObject>,
                   boost::noncopyable>("LightFilterSet",
                                       "A set of LightFilters, assigned to geometry in a Layer.",
                                       bp::no_init)

            .def(bp::init<const rdl2::SceneClass&, const std::string&>( (bp::arg("sceneClass"), bp::arg("name")) ))

            .def("declare",
                 &rdl2::LightFilterSet::declare,
                 bp::arg("sceneClass"))
            .staticmethod("declare")

            .def("getLightFilters",
                 &PyLightFilterSet_getLightFilters,
                 "Retrieves the set of unique LightFilters in this LightFilterSet, as a SceneObjectVector.")

            .def("add",
                 &rdl2::LightFilterSet::add,
                 bp::arg("lightFilter"),
                 "Adds the given LightFilter to the set, if it is not already a member. Must be called "
                 "between beginUpdate() and endUpdate().")

            .def("remove",
                 &rdl2::LightFilterSet::remove,
                 bp::arg("lightFilter"),
                 "Removes the given LightFilter from the set, if it is a member. Must be called between "
                 "beginUpdate() and endUpdate().")

            .def("contains",
                 &rdl2::LightFilterSet::contains,
                 bp::arg("lightFilter"),
                 "Returns true if the given LightFilter is a member of the set.")

            .def("clear",
                 &rdl2::LightFilterSet::clear,
                 "Completely empties the set. Must be called between beginUpdate() and endUpdate().");
    }

} // namespace py_scene_rdl2

