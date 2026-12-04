// Copyright 2023-2024 DreamWorks Animation LLC
// SPDX-License-Identifier: Apache-2.0

#include "boost_python.h"
#include "py_scene_rdl2.h"

// scene_rdl2
#include <scene_rdl2/scene/rdl2/Displacement.h>
#include <scene_rdl2/scene/rdl2/Geometry.h>
#include <scene_rdl2/scene/rdl2/Layer.h>
#include <scene_rdl2/scene/rdl2/LightFilterSet.h>
#include <scene_rdl2/scene/rdl2/LightSet.h>
#include <scene_rdl2/scene/rdl2/Material.h>
#include <scene_rdl2/scene/rdl2/ShadowReceiverSet.h>
#include <scene_rdl2/scene/rdl2/ShadowSet.h>
#include <scene_rdl2/scene/rdl2/TraceSet.h>
#include <scene_rdl2/scene/rdl2/VolumeShader.h>

#include <algorithm>
using namespace scene_rdl2;

namespace py_scene_rdl2
{

    //------------------------------------
    // rdl2::Layer
    //------------------------------------

    // A Python reference to an object owned by the SceneContext, or None.
    template <typename T>
    bp::object
    PyLayer_toPy(const T* object)
    {
        return object ? bp::object(boost::cref(*object)) : bp::object();
    }

    // Some of the C++ single lookups (lookupLightSet, lookupLightFilterSet,
    // ...) only check the assignment ID with a debug assertion, so check it
    // here for all of them.
    void
    PyLayer_checkAssignmentId(const rdl2::Layer& self, int32_t assignmentId)
    {
        if (assignmentId < 0 || assignmentId >= self.getAssignmentCount()) {
            const std::string message = "Assignment ID " + std::to_string(assignmentId) +
                    " on layer '" + self.getName() + "' is out of range (contains " +
                    std::to_string(self.getAssignmentCount()) + " assignments)";
            PyErr_SetString(PyExc_IndexError, message.c_str());
            bp::throw_error_already_set();
        }
    }

    int32_t
    PyLayer_assign(rdl2::Layer& self,
                   rdl2::Geometry& geometry,
                   const std::string& partName,
                   rdl2::Material* material,
                   rdl2::LightSet* lightSet,
                   rdl2::Displacement* displacement,
                   rdl2::VolumeShader* volumeShader,
                   rdl2::LightFilterSet* lightFilterSet,
                   rdl2::ShadowSet* shadowSet,
                   rdl2::ShadowReceiverSet* shadowReceiverSet)
    {
        rdl2::LayerAssignment layerAssignment;
        layerAssignment.mMaterial = material;
        layerAssignment.mLightSet = lightSet;
        layerAssignment.mDisplacement = displacement;
        layerAssignment.mVolumeShader = volumeShader;
        layerAssignment.mLightFilterSet = lightFilterSet;
        layerAssignment.mShadowSet = shadowSet;
        layerAssignment.mShadowReceiverSet = shadowReceiverSet;
        return self.assign(&geometry, partName, layerAssignment);
    }

    bp::tuple
    PyLayer_lookupPair(const rdl2::Layer::MaterialLightSetPair& pair)
    {
        return bp::make_tuple(PyLayer_toPy(pair.first), PyLayer_toPy(pair.second));
    }

    bp::tuple
    PyLayer_lookupById(const rdl2::Layer& self, int32_t assignmentId)
    {
        return PyLayer_lookupPair(self.lookup(assignmentId));
    }

    bp::tuple
    PyLayer_lookupByGeometryAndPart(const rdl2::Layer& self,
                                    const rdl2::Geometry& geometry,
                                    const std::string& partName)
    {
        return PyLayer_lookupPair(self.lookup(&geometry, partName));
    }

    bp::object
    PyLayer_lookupMaterial(const rdl2::Layer& self, int32_t assignmentId)
    {
        PyLayer_checkAssignmentId(self, assignmentId);
        return PyLayer_toPy(self.lookupMaterial(assignmentId));
    }

    bp::object
    PyLayer_lookupLightSet(const rdl2::Layer& self, int32_t assignmentId)
    {
        PyLayer_checkAssignmentId(self, assignmentId);
        return PyLayer_toPy(self.lookupLightSet(assignmentId));
    }

    bp::object
    PyLayer_lookupDisplacement(const rdl2::Layer& self, int32_t assignmentId)
    {
        PyLayer_checkAssignmentId(self, assignmentId);
        return PyLayer_toPy(self.lookupDisplacement(assignmentId));
    }

    bp::object
    PyLayer_lookupLightFilterSet(const rdl2::Layer& self, int32_t assignmentId)
    {
        PyLayer_checkAssignmentId(self, assignmentId);
        return PyLayer_toPy(self.lookupLightFilterSet(assignmentId));
    }

    bp::object
    PyLayer_lookupShadowSet(const rdl2::Layer& self, int32_t assignmentId)
    {
        PyLayer_checkAssignmentId(self, assignmentId);
        return PyLayer_toPy(self.lookupShadowSet(assignmentId));
    }

    bp::object
    PyLayer_lookupShadowReceiverSet(const rdl2::Layer& self, int32_t assignmentId)
    {
        PyLayer_checkAssignmentId(self, assignmentId);
        return PyLayer_toPy(self.lookupShadowReceiverSet(assignmentId));
    }

    bp::object
    PyLayer_lookupVolumeShader(const rdl2::Layer& self, int32_t assignmentId)
    {
        PyLayer_checkAssignmentId(self, assignmentId);
        return PyLayer_toPy(self.lookupVolumeShader(assignmentId));
    }

    // The ids of the assignments that use the given object, like iterating from
    // begin(object) to end(object) in C++.
    template <typename T>
    bp::list
    PyLayer_getAssignmentIds(const rdl2::Layer& self, const T& object)
    {
        bp::list result;
        for (auto it = self.begin(&object); it != self.end(&object); ++it) {
            result.append(static_cast<int32_t>(*it));
        }
        return result;
    }

    // Returns the objects of a C++ set as a Python list sorted by name, so the
    // order is stable.
    template <typename Set>
    bp::list
    PyLayer_sortedList(const Set& objects)
    {
        std::vector<typename Set::value_type> sorted(objects.begin(), objects.end());
        std::sort(sorted.begin(), sorted.end(),
                  [](const auto* a, const auto* b) { return a->getName() < b->getName(); });
        bp::list result;
        for (const auto* object : sorted) {
            result.append(boost::cref(*object));
        }
        return result;
    }

    bp::list
    PyLayer_getAllGeometries(const rdl2::Layer& self)
    {
        rdl2::Layer::GeometrySet geometries;
        self.getAllGeometries(geometries);
        return PyLayer_sortedList(geometries);
    }

    bp::list
    PyLayer_getAllMaterials(rdl2::Layer& self)
    {
        rdl2::Layer::MaterialSet materials;
        self.getAllMaterials(materials);
        return PyLayer_sortedList(materials);
    }

    bp::list
    PyLayer_getAllLightSets(const rdl2::Layer& self)
    {
        rdl2::Layer::LightSetSet lightSets;
        self.getAllLightSets(lightSets);
        return PyLayer_sortedList(lightSets);
    }

    bp::list
    PyLayer_getAllRootShaders(rdl2::Layer& self)
    {
        rdl2::Layer::RootShaderSet rootShaders;
        self.getAllRootShaders(rootShaders);
        return PyLayer_sortedList(rootShaders);
    }

    void
    registerLayerPyBinding()
    {
        using PyLayerClass_t = bp::class_<rdl2::Layer,
                                          std::shared_ptr<rdl2::Layer>,
                                          bp::bases<rdl2::TraceSet>,
                                          boost::noncopyable>;

        PyLayerClass_t("Layer", bp::no_init)
            .def(bp::init<const rdl2::SceneClass&, const std::string&>( (bp::arg("sceneClass"), bp::arg("name")) ))

            .def("declare",
                 &rdl2::Layer::declare,
                 bp::arg("sceneClass"))
            .staticmethod("declare")

            .def("getSceneClass",
                 &rdl2::Layer::getSceneClass,
                 bp::return_internal_reference<>(),
                 "Retrieves a the SceneClass to which this SceneObject belongs.")

            .def("getName",
                 &rdl2::Layer::getName,
                 bp::return_value_policy<bp::copy_const_reference>(),
                 "Retrieves the name of this SceneObject.")

            .def("getType",
                 &rdl2::Layer::getType,
                 "Retrieves the object type bitmask. This value may not be one of the enum "
                 "options, but rather a bitwise combination of them, so you'll need to use "
                 "bitwise operators to check for a specific interface.")

            .def("resetToDefault",
                 ( void (rdl2::Layer::*) (const std::string&) ) &rdl2::Layer::resetToDefault,
                 bp::arg("name"),
                 "Convenience function to reset an attribute value to its default value by name rather "
                 "than by AttributeKey. If no default value is supplied by the SceneClass, a "
                 "reasonable default is supplied for you (0, empty string, null, etc.)"
                 "\n"
                 "Inputs:    name    The name of an attribute which you want to reset to its default value.")

            .def("resetAllToDefault",
                 &rdl2::Layer::resetAllToDefault,
                 "Resets all attributes in the SceneObject to their default values. If no default value "
                 "is supplied for an attribute by the SceneClass, a reasonable default is supplied for "
                 "you (0, empty string, null, etc.)")

            .def("clear",
                 &rdl2::Layer::clear,
                 "Completely empties the Layer so that it doesn't contain anything.")

            .def("assign",
                 &PyLayer_assign,
                 ( bp::arg("geometry"), bp::arg("partName"), bp::arg("material"), bp::arg("lightSet"),
                   bp::arg("displacement") = bp::object(), bp::arg("volumeShader") = bp::object(),
                   bp::arg("lightFilterSet") = bp::object(), bp::arg("shadowSet") = bp::object(),
                   bp::arg("shadowReceiverSet") = bp::object() ),
                 "Makes a new assignment in the layer, or reassigns the Material, LightSet, Displacement, "
                 "VolumeShader, LightFilterSet, ShadowSet and ShadowReceiverSet of a previous one; the Geometry and part name form the key. Any of the "
                 "assigned objects may be None. Note that an assignment with a VolumeShader applies to the "
                 "whole geometry: its part name is dropped. Must be called between beginUpdate() and "
                 "endUpdate(). Returns the assignment ID, which can be used for fast lookups.")

            .def("lookup",
                 &PyLayer_lookupById,
                 bp::arg("assignmentId"),
                 "Returns the (Material, LightSet) of the given assignment ID. Raises IndexError if the ID "
                 "is out of range.")

            .def("lookup",
                 &PyLayer_lookupByGeometryAndPart,
                 ( bp::arg("geometry"), bp::arg("partName") ),
                 "Returns the (Material, LightSet) assigned to the given Geometry and part name, falling "
                 "back to the Geometry's default (\"\") part assignment. Raises IndexError if there is "
                 "none.")

            .def("lookupMaterial",
                 &PyLayer_lookupMaterial,
                 bp::arg("assignmentId"),
                 "Returns the Material of the given assignment ID, or None. Raises IndexError if the ID "
                 "is out of range.")

            .def("lookupLightSet",
                 &PyLayer_lookupLightSet,
                 bp::arg("assignmentId"),
                 "Returns the LightSet of the given assignment ID, or None. Raises IndexError if the ID "
                 "is out of range.")

            .def("lookupDisplacement",
                 &PyLayer_lookupDisplacement,
                 bp::arg("assignmentId"),
                 "Returns the Displacement of the given assignment ID, or None. Raises IndexError if "
                 "the ID is out of range.")

            .def("lookupLightFilterSet",
                 &PyLayer_lookupLightFilterSet,
                 bp::arg("assignmentId"),
                 "Returns the LightFilterSet of the given assignment ID, or None. Raises IndexError if "
                 "the ID is out of range.")

            .def("lookupShadowSet",
                 &PyLayer_lookupShadowSet,
                 bp::arg("assignmentId"),
                 "Returns the ShadowSet of the given assignment ID, or None. Raises IndexError if the "
                 "ID is out of range.")

            .def("lookupShadowReceiverSet",
                 &PyLayer_lookupShadowReceiverSet,
                 bp::arg("assignmentId"),
                 "Returns the ShadowReceiverSet of the given assignment ID, or None. Raises IndexError "
                 "if the ID is out of range.")

            .def("lookupVolumeShader",
                 &PyLayer_lookupVolumeShader,
                 bp::arg("assignmentId"),
                 "Returns the VolumeShader of the given assignment ID, or None. Raises IndexError if "
                 "the ID is out of range.")

            // Overloads are tried in reverse order, so the RootShader overload
            // comes first: Displacement and VolumeShader are RootShaders too.
            .def("getAssignmentIds",
                 &PyLayer_getAssignmentIds<rdl2::RootShader>,
                 bp::arg("sceneObject"),
                 "(Python only) Returns the IDs of the assignments that use the given Geometry, "
                 "Material (or other surface RootShader), LightSet, Displacement or VolumeShader, like "
                 "iterating from begin(object) to end(object) in C++.")
            .def("getAssignmentIds", &PyLayer_getAssignmentIds<rdl2::Geometry>, bp::arg("sceneObject"))
            .def("getAssignmentIds", &PyLayer_getAssignmentIds<rdl2::LightSet>, bp::arg("sceneObject"))
            .def("getAssignmentIds", &PyLayer_getAssignmentIds<rdl2::Displacement>, bp::arg("sceneObject"))
            .def("getAssignmentIds", &PyLayer_getAssignmentIds<rdl2::VolumeShader>, bp::arg("sceneObject"))

            .def("getAllGeometries",
                 &PyLayer_getAllGeometries,
                 "Returns a list of the Geometries in the layer, sorted by name.")

            .def("getAllMaterials",
                 &PyLayer_getAllMaterials,
                 "Returns a list of the Materials in the layer, sorted by name.")

            .def("getAllLightSets",
                 &PyLayer_getAllLightSets,
                 "Returns a list of the LightSets in the layer, sorted by name.")

            .def("getAllRootShaders",
                 &PyLayer_getAllRootShaders,
                 "Returns a list of the RootShaders the layer uses, directly or through bindings, "
                 "sorted by name.")
            ;
    }

} // namespace py_scene_rdl2

