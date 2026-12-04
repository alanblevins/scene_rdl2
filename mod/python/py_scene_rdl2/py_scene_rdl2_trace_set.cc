// Copyright 2026 DreamWorks Animation LLC
// SPDX-License-Identifier: Apache-2.0

#include "boost_python.h"
#include "py_scene_rdl2.h"

// scene_rdl2
#include <scene_rdl2/scene/rdl2/Geometry.h>
#include <scene_rdl2/scene/rdl2/Layer.h>
#include <scene_rdl2/scene/rdl2/TraceSet.h>
using namespace scene_rdl2;

namespace py_scene_rdl2
{
    //------------------------------------
    // rdl2::TraceSet
    //------------------------------------

    int32_t
    PyTraceSet_assign(rdl2::TraceSet& self, rdl2::Geometry& geometry, const std::string& partName)
    {
        // Layer derives from TraceSet but keeps material, light set, ... arrays
        // parallel to the geometry and part arrays, so a bare TraceSet::assign()
        // on a Layer would leave them out of step.
        if (self.isA<rdl2::Layer>()) {
            PyErr_SetString(PyExc_TypeError,
                            "TraceSet.assign() cannot be used on a Layer; use Layer's own assignments");
            bp::throw_error_already_set();
        }
        return self.assign(&geometry, partName);
    }

    bp::tuple
    PyTraceSet_lookupGeomAndPart(const rdl2::TraceSet& self, int32_t assignmentId)
    {
        const rdl2::TraceSet::GeometryPartPair pair = self.lookupGeomAndPart(assignmentId);
        return bp::make_tuple(bp::object(boost::cref(*pair.first)), pair.second);
    }

    bp::list
    PyTraceSet_getAssignmentIds(const rdl2::TraceSet& self, const rdl2::Geometry& geometry)
    {
        bp::list result;
        for (auto it = self.begin(&geometry); it != self.end(&geometry); ++it) {
            result.append(static_cast<int32_t>(*it));
        }
        return result;
    }

    void
    registerTraceSetPyBinding()
    {
        bp::class_<rdl2::TraceSet,
                   std::shared_ptr<rdl2::TraceSet>,
                   bp::bases<rdl2::SceneObject>,
                   boost::noncopyable>("TraceSet",
                                       "A TraceSet is a set of (Geometry, part name) assignments. Each "
                                       "assignment gets an assignment ID that can be used for fast lookups. "
                                       "Layer derives from TraceSet.",
                                       bp::no_init)

            .def(bp::init<const rdl2::SceneClass&, const std::string&>( (bp::arg("sceneClass"), bp::arg("name")) ))

            .def("declare",
                 &rdl2::TraceSet::declare,
                 bp::arg("sceneClass"))
            .staticmethod("declare")

            .def("getAssignmentCount",
                 &rdl2::TraceSet::getAssignmentCount,
                 "Returns the number of assignments made so far.")

            .def("assign",
                 &PyTraceSet_assign,
                 ( bp::arg("geometry"), bp::arg("partName") ),
                 "Assigns the given Geometry and part name, if not already assigned, and returns its "
                 "assignment ID. Must be called between beginUpdate() and endUpdate().")

            .def("lookupGeomAndPart",
                 &PyTraceSet_lookupGeomAndPart,
                 bp::arg("assignmentId"),
                 "Returns the (Geometry, part name) of the given assignment ID. Raises IndexError if the "
                 "ID is out of range.")

            .def("getAssignmentId",
                 &rdl2::TraceSet::getAssignmentId,
                 ( bp::arg("geometry"), bp::arg("partName") ),
                 "Returns the assignment ID of the given Geometry and part name, falling back to the "
                 "Geometry's default (\"\") part assignment, or -1 if there is none.")

            .def("getAssignmentIds",
                 &PyTraceSet_getAssignmentIds,
                 bp::arg("geometry"),
                 "(Python only) Returns the assignment IDs that use the given Geometry, like iterating "
                 "from begin(geometry) to end(geometry) in C++.")

            .def("contains",
                 &rdl2::TraceSet::contains,
                 bp::arg("geometry"),
                 "Returns true if the given Geometry has any assignment.");
    }

} // namespace py_scene_rdl2

