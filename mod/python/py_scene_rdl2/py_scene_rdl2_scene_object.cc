// Copyright 2023-2024 DreamWorks Animation LLC
// SPDX-License-Identifier: Apache-2.0

#include "boost_python.h"
#include "py_scene_rdl2.h"
#include "py_scene_rdl2_helpers.h"

// scene_rdl2
#include <scene_rdl2/scene/rdl2/SceneObject.h>
#include <scene_rdl2/scene/rdl2/Camera.h>
#include <scene_rdl2/scene/rdl2/Displacement.h>
#include <scene_rdl2/scene/rdl2/DisplayFilter.h>
#include <scene_rdl2/scene/rdl2/EnvMap.h>
#include <scene_rdl2/scene/rdl2/Geometry.h>
#include <scene_rdl2/scene/rdl2/GeometrySet.h>
#include <scene_rdl2/scene/rdl2/Joint.h>
#include <scene_rdl2/scene/rdl2/Layer.h>
#include <scene_rdl2/scene/rdl2/Light.h>
#include <scene_rdl2/scene/rdl2/LightFilter.h>
#include <scene_rdl2/scene/rdl2/LightFilterSet.h>
#include <scene_rdl2/scene/rdl2/LightSet.h>
#include <scene_rdl2/scene/rdl2/Map.h>
#include <scene_rdl2/scene/rdl2/Material.h>
#include <scene_rdl2/scene/rdl2/Metadata.h>
#include <scene_rdl2/scene/rdl2/Node.h>
#include <scene_rdl2/scene/rdl2/NormalMap.h>
#include <scene_rdl2/scene/rdl2/RenderOutput.h>
#include <scene_rdl2/scene/rdl2/RootShader.h>
#include <scene_rdl2/scene/rdl2/Shader.h>
#include <scene_rdl2/scene/rdl2/ShadowReceiverSet.h>
#include <scene_rdl2/scene/rdl2/ShadowSet.h>
#include <scene_rdl2/scene/rdl2/TraceSet.h>
#include <scene_rdl2/scene/rdl2/UserData.h>
#include <scene_rdl2/scene/rdl2/VolumeShader.h>

#include <scene_rdl2/scene/rdl2/Proxies.h>
using namespace scene_rdl2;

namespace py_scene_rdl2
{
    //------------------------------------
    // rdl2::SceneObject
    //------------------------------------

    rdl2::Displacement*
    PySceneObject_toDisplacement(rdl2::SceneObject& self)
    {
        return self.isA<rdl2::Displacement>() ? static_cast<rdl2::Displacement*>(&self) : nullptr;
    }

    rdl2::VolumeShader*
    PySceneObject_toVolumeShader(rdl2::SceneObject& self)
    {
        return self.isA<rdl2::VolumeShader>() ? static_cast<rdl2::VolumeShader*>(&self) : nullptr;
    }

    rdl2::TraceSet*
    PySceneObject_toTraceSet(rdl2::SceneObject& self)
    {
        return self.isA<rdl2::TraceSet>() ? static_cast<rdl2::TraceSet*>(&self) : nullptr;
    }

    rdl2::Joint*
    PySceneObject_toJoint(rdl2::SceneObject& self)
    {
        return self.isA<rdl2::Joint>() ? static_cast<rdl2::Joint*>(&self) : nullptr;
    }

    rdl2::DisplayFilter*
    PySceneObject_toDisplayFilter(rdl2::SceneObject& self)
    {
        return self.isA<rdl2::DisplayFilter>() ? static_cast<rdl2::DisplayFilter*>(&self) : nullptr;
    }

    rdl2::LightFilterSet*
    PySceneObject_toLightFilterSet(rdl2::SceneObject& self)
    {
        return self.isA<rdl2::LightFilterSet>() ? static_cast<rdl2::LightFilterSet*>(&self) : nullptr;
    }

    rdl2::ShadowSet*
    PySceneObject_toShadowSet(rdl2::SceneObject& self)
    {
        return self.isA<rdl2::ShadowSet>() ? static_cast<rdl2::ShadowSet*>(&self) : nullptr;
    }

    rdl2::ShadowReceiverSet*
    PySceneObject_toShadowReceiverSet(rdl2::SceneObject& self)
    {
        return self.isA<rdl2::ShadowReceiverSet>() ? static_cast<rdl2::ShadowReceiverSet*>(&self) : nullptr;
    }

    rdl2::Map*
    PySceneObject_toMap(rdl2::SceneObject& self)
    {
        return self.isA<rdl2::Map>() ? static_cast<rdl2::Map*>(&self) : nullptr;
    }

    rdl2::NormalMap*
    PySceneObject_toNormalMap(rdl2::SceneObject& self)
    {
        return self.isA<rdl2::NormalMap>() ? static_cast<rdl2::NormalMap*>(&self) : nullptr;
    }

    rdl2::Metadata*
    PySceneObject_toMetadata(rdl2::SceneObject& self)
    {
        return self.isA<rdl2::Metadata>() ? static_cast<rdl2::Metadata*>(&self) : nullptr;
    }

    rdl2::UserData*
    PySceneObject_toUserData(rdl2::SceneObject& self)
    {
        return self.isA<rdl2::UserData>() ? static_cast<rdl2::UserData*>(&self) : nullptr;
    }

    rdl2::RenderOutput*
    PySceneObject_toRenderOutput(rdl2::SceneObject& self)
    {
        return self.isA<rdl2::RenderOutput>() ? static_cast<rdl2::RenderOutput*>(&self) : nullptr;
    }

    rdl2::Node*
    PySceneObject_toNode(rdl2::SceneObject& self)
    {
        return self.isA<rdl2::Node>() ? static_cast<rdl2::Node*>(&self) : nullptr;
    }

    rdl2::EnvMap*
    PySceneObject_toEnvMap(rdl2::SceneObject& self)
    {
        return self.isA<rdl2::EnvMap>() ? static_cast<rdl2::EnvMap*>(&self) : nullptr;
    }

    rdl2::Material*
    PySceneObject_toMaterial(rdl2::SceneObject& self)
    {
        return self.isA<rdl2::Material>() ? static_cast<rdl2::Material*>(&self) : nullptr;
    }

    rdl2::Light*
    PySceneObject_toLight(rdl2::SceneObject& self)
    {
        return self.isA<rdl2::Light>() ? static_cast<rdl2::Light*>(&self) : nullptr;
    }

    rdl2::LightSet*
    PySceneObject_toLightSet(rdl2::SceneObject& self)
    {
        return self.isA<rdl2::LightSet>() ? static_cast<rdl2::LightSet*>(&self) : nullptr;
    }

    rdl2::LightFilter*
    PySceneObject_toLightFilter(rdl2::SceneObject& self)
    {
        return self.isA<rdl2::LightFilter>() ? static_cast<rdl2::LightFilter*>(&self) : nullptr;
    }

    rdl2::Geometry*
    PySceneObject_toGeometry(rdl2::SceneObject& self)
    {
        return self.isA<rdl2::Geometry>() ? static_cast<rdl2::Geometry*>(&self) : nullptr;
    }

    rdl2::Camera*
    PySceneObject_toCamera(rdl2::SceneObject& self)
    {
        return self.isA<rdl2::Camera>() ? static_cast<rdl2::Camera*>(&self) : nullptr;
    }

    rdl2::Layer*
    PySceneObject_toLayer(rdl2::SceneObject& self)
    {
        return self.isA<rdl2::Layer>() ? static_cast<rdl2::Layer*>(&self) : nullptr;
    }

    rdl2::GeometrySet*
    PySceneObject_toGeometrySet(rdl2::SceneObject& self)
    {
        return self.isA<rdl2::GeometrySet>() ? static_cast<rdl2::GeometrySet*>(&self) : nullptr;
    }

    bp::list
    PySceneObject_getAttributeGroupNames(rdl2::SceneObject& self)
    {
        const rdl2::SceneClass& sc = self.getSceneClass();
        return getAttributeGroupNames(const_cast<rdl2::SceneClass&>(sc));
    }

    const rdl2::Attribute*
    PySceneObject_getAttributeFromGroup(rdl2::SceneObject& self, const std::string& groupName, int i)
    {
        const rdl2::SceneClass& sc = self.getSceneClass();
        return getAttributeFromGroup(const_cast<rdl2::SceneClass&>(sc), groupName, i);
    }

    std::size_t
    PySceneObject_getAttributeGroupSize(rdl2::SceneObject& self, const std::string& groupName)
    {
        const rdl2::SceneClass& sc = self.getSceneClass();
        return getAttributeGroupSize(const_cast<rdl2::SceneClass&>(sc), groupName);
    }

    std::size_t
    PySceneObject_getAttributeCount(rdl2::SceneObject& self)
    {
        const rdl2::SceneClass& sc = self.getSceneClass();
        return getAttributeCount(const_cast<rdl2::SceneClass&>(sc));
    }

    bp::list
    PySceneObject_getAttributeNames(rdl2::SceneObject& self)
    {
        const rdl2::SceneClass& sc = self.getSceneClass();
        return getAttributeNames(const_cast<rdl2::SceneClass&>(sc));
    }

    bp::dict
    PySceneObject_getAttributeNamesAndIndices(rdl2::SceneObject& self)
    {
        const rdl2::SceneClass& sc = self.getSceneClass();
        return getAttributeNamesAndIndices(const_cast<rdl2::SceneClass&>(sc));
    }

    const rdl2::Attribute*
    PySceneObject_getAttributeAt(rdl2::SceneObject& self, int index)
    {
        const rdl2::SceneClass& sc = self.getSceneClass();
        return getAttributeAt(const_cast<rdl2::SceneClass&>(sc), index);
    }

    bp::dict
    PySceneObject_getAttributeNamesAndTypes(rdl2::SceneObject& self)
    {
        const rdl2::SceneClass& sc = self.getSceneClass();
        return getAttributeNamesAndTypes(const_cast<rdl2::SceneClass&>(sc));
    }

    // The state queries take an attribute name or an Attribute. An Attribute
    // must belong to this object's SceneClass, since the queries index this
    // object's per-attribute masks with it.
    const rdl2::Attribute&
    PySceneObject_resolveAttribute(const rdl2::SceneObject& self, const bp::object& attribute)
    {
        const rdl2::SceneClass& sc = self.getSceneClass();
        bp::extract<std::string> name(attribute);
        if (name.check()) {
            return *sc.getAttribute(name());
        }
        bp::extract<const rdl2::Attribute&> attr(attribute);
        if (!attr.check()) {
            PyErr_SetString(PyExc_TypeError, "Expected an attribute name or an Attribute");
            bp::throw_error_already_set();
        }
        const rdl2::Attribute& result = attr();
        if (!const_cast<rdl2::SceneClass&>(sc).hasAttribute(result.getName()) ||
            sc.getAttribute(result.getName()) != &result) {
            const std::string message = "Attribute '" + result.getName() +
                    "' does not belong to SceneClass '" + sc.getName() + "'";
            PyErr_SetString(PyExc_ValueError, message.c_str());
            bp::throw_error_already_set();
        }
        return result;
    }

    void
    registerSceneObjectPyBinding()
    {
        using PySceneObjectClass_t = bp::class_<rdl2::SceneObject,
                                                std::shared_ptr<rdl2::SceneObject>,
                                                boost::noncopyable>;

        PySceneObjectClass_t("SceneObject", bp::no_init)

            .def("getSceneClass",
                 &rdl2::SceneObject::getSceneClass,
                 bp::return_internal_reference<>(),
                 "Retrieves a the SceneClass to which this SceneObject belongs.")

            .def("getName",
                 &rdl2::SceneObject::getName,
                 bp::return_value_policy<bp::copy_const_reference>(),
                 "Retrieves the name of this SceneObject.")

            .def("getType",
                 &rdl2::SceneObject::getType,
                 "Retrieves the object type bitmask. This value may not be one of the enum "
                 "options, but rather a bitwise combination of them, so you'll need to use "
                 "bitwise operators to check for a specific interface.")

            .def("getTypeName",
                 &getSceneObjectTypeName,
                 "Retrieves the object type name as a string.")

            .def("resetToDefault",
                 ( void (rdl2::SceneObject::*) (const std::string&) ) &rdl2::SceneObject::resetToDefault,
                 bp::arg("name"),
                 "Convenience function to reset an attribute value to its default value by name rather "
                 "than by AttributeKey. If no default value is supplied by the SceneClass, a "
                 "reasonable default is supplied for you (0, empty string, null, etc.)"
                 "\n"
                 "Inputs:    name    The name of an attribute which you want to reset to its default value.")

            .def("resetAllToDefault",
                 &rdl2::SceneObject::resetAllToDefault,
                 "Resets all attributes in the SceneObject to their default values. If no default value "
                 "is supplied for an attribute by the SceneClass, a reasonable default is supplied for "
                 "you (0, empty string, null, etc.)")

            .def("commitChanges",
                 &rdl2::SceneObject::commitChanges,
                 "Clear the changed flag on all attributes and mark it clean")

            .def("markAttributeChanged",
                 &markAttributeChanged,
                 "mark the attribute as changed, and mark the object dirty")

            //------------------------------------------------
            // Query object and attribute state

            .def("isA",
                 +[](const rdl2::SceneObject& self, int interfaceType) {
                     return (self.getType() & interfaceType) != 0;
                 },
                 bp::arg("interfaceType"),
                 "True if this object implements the given SceneObjectInterface, e.g.\n"
                 "obj.isA(SceneObjectInterface.GEOMETRY). The Python counterpart of the\n"
                 "C++ isA<T>() template.")

            .def("isAttributeSet",
                 +[](const rdl2::SceneObject& self, const bp::object& attribute) {
                     return self.isAttributeSet(&PySceneObject_resolveAttribute(self, attribute));
                 },
                 bp::arg("attribute"),
                 "True if the attribute (a name or an Attribute) was set to a new value, or\n"
                 "reset to its default, since the last commitChanges().")

            .def("isDefault",
                 +[](const rdl2::SceneObject& self, const bp::object& attribute) {
                     return self.isDefault(PySceneObject_resolveAttribute(self, attribute));
                 },
                 bp::arg("attribute"),
                 "True if the attribute's (a name or an Attribute) value equals its default\n"
                 "at all timesteps.")

            .def("isDefaultAndUnbound",
                 +[](const rdl2::SceneObject& self, const bp::object& attribute) {
                     return self.isDefaultAndUnbound(PySceneObject_resolveAttribute(self, attribute));
                 },
                 bp::arg("attribute"),
                 "True if the attribute (a name or an Attribute) is unbound and its value\n"
                 "equals its default at all timesteps.")

            .def("hasChanged",
                 +[](const rdl2::SceneObject& self, const bp::object& attribute) {
                     return self.hasChanged(&PySceneObject_resolveAttribute(self, attribute));
                 },
                 bp::arg("attribute"),
                 "True if the attribute's (a name or an Attribute) value changed since the\n"
                 "renderer last processed updates. A new object reports every attribute\n"
                 "as changed.")

            .def("hasBindingChanged",
                 +[](const rdl2::SceneObject& self, const bp::object& attribute) {
                     return self.hasBindingChanged(&PySceneObject_resolveAttribute(self, attribute));
                 },
                 bp::arg("attribute"),
                 "True if the attribute's (a name or an Attribute) binding changed since the\n"
                 "renderer last processed updates.")

            .def("isDirty",
                 &rdl2::SceneObject::isDirty,
                 "True if any attribute was set since the last commitChanges(). A new\n"
                 "object is dirty.")

            //------------------------------------------------
            // Get information on class Attributes

            .def("getAttributeGroupNames",
                 &PySceneObject_getAttributeGroupNames,
                 "WRITE HELP LATER")

            .def("getAttributeGroupSize",
                 &PySceneObject_getAttributeGroupSize,
                 bp::arg("groupName"),
                 "WRITE HELP LATER")

            .def("getAttributeFromGroup",
                 &PySceneObject_getAttributeFromGroup,
                 ( bp::arg("groupName"), bp::arg("index") ),
                 bp::return_internal_reference<>(),
                 "WRITE HELP LATER")

            .def("getAttributeCount",
                 &PySceneObject_getAttributeCount,
                 "WRITE HELP LATER")

            .def("getAttributeAt",
                 &PySceneObject_getAttributeAt,
                 bp::arg("index"),
                 bp::return_internal_reference<>(),
                 "WRITE HELP LATER")

            .def("getAttributeNamesAndIndices",
                 &PySceneObject_getAttributeNamesAndIndices,
                 "WRITE HELP LATER")

            .def("getAttributeNames",
                 &PySceneObject_getAttributeNames,
                 "WRITE HELP LATER")

            //------------------------------------------------
            // Get Attribute values

            .def("getAttributeNamesAndTypes",
                 &PySceneObject_getAttributeNamesAndTypes,
                 "(Python Only) Returns a dictionary containing all Attribute names and their rdl2 types.")

            .def("get",
                 &getAttributeValueByName,
                 bp::arg("attrName"),
                 "WRITE HELP LATER")

            .def("get",
                 &getAttributeValueByNameAtTimestep,
                 (bp::arg("attrName"), bp::arg("timestep")),
                 "Get the value of an attribute at a specific timestep.\n"
                 "For blurrable attributes, use AttributeTimestep.TIMESTEP_BEGIN (0)\n"
                 "or AttributeTimestep.TIMESTEP_END (1) to retrieve the value at\n"
                 "each end of the motion blur interval.")

            .def("getBinding",
                 +[](scene_rdl2::rdl2::SceneObject& self, const std::string& attrName) -> bp::object {
                     const scene_rdl2::rdl2::SceneClass& sc = self.getSceneClass();
                     const scene_rdl2::rdl2::Attribute* attr = sc.getAttribute(attrName);
                     if (!attr) {
                         throw std::runtime_error("Attribute '" + attrName + "' not found");
                     }
                     scene_rdl2::rdl2::SceneObject* binding = self.getBinding(*attr);
                     if (binding) {
                         return bp::object(boost::cref(*binding));
                     } else {
                         return bp::object();  // Python None
                     }
                 },
                 bp::arg("attrName"),
                 "Get the bound SceneObject for an attribute, or None if not bound")

             //------------------------------------------------
             // Set Attribute values

            .def("set",
                 &extractAndSetAttributeValue,
                 (bp::arg("attrName"), bp::arg("attrValue")),
                 "Set the value of an attribute (at both timesteps, for blurrable attributes).\n"
                 "Opens and closes its own update unless one is already active, so it can be\n"
                 "called standalone or batched between beginUpdate() and endUpdate().")

            .def("set",
                 &extractAndSetAttributeValueAtTimestep,
                 (bp::arg("attrName"), bp::arg("attrValue"), bp::arg("timestep")),
                 "Set the value of an attribute at a specific timestep.\n"
                 "For blurrable attributes, use AttributeTimestep.TIMESTEP_BEGIN (0)\n"
                 "or AttributeTimestep.TIMESTEP_END (1). Other attributes hold a single\n"
                 "value and ignore the timestep, as in C++.\n"
                 "Opens and closes its own update unless one is already active, so it can be\n"
                 "called standalone or batched between beginUpdate() and endUpdate().")

            .def("setBinding",
                 +[](scene_rdl2::rdl2::SceneObject& self, const std::string& attrName, scene_rdl2::rdl2::SceneObject* binding) {
                     const scene_rdl2::rdl2::SceneClass& sc = self.getSceneClass();
                     const scene_rdl2::rdl2::Attribute* attr = sc.getAttribute(attrName);
                     if (!attr) {
                         throw std::runtime_error("Attribute '" + attrName + "' not found");
                     }
                     if (!attr->isBindable()) {
                         throw std::runtime_error("Attribute '" + attrName + "' is not bindable");
                     }
                     ImplicitUpdateGuard guard(self);
                     self.setBinding(*attr, binding);
                 },
                 (bp::arg("attrName"), bp::arg("binding")),
                 "Set the binding for an attribute to a SceneObject (map), or None to unbind.\n"
                 "Opens and closes its own update unless one is already active, so it can be\n"
                 "called standalone or batched between beginUpdate() and endUpdate().")

            .def("beginUpdate",
                 +[](rdl2::SceneObject& self) {
                     if (self.isUpdateActive()) {
                         throw std::runtime_error("beginUpdate() called on '" + self.getName() +
                                                  "' while an update is already active");
                     }
                     self.beginUpdate();
                 },
                 "Begins an update, for batching set() and setBinding() calls. Some calls, such\n"
                 "as resetToDefault(), must be made inside one. Raises RuntimeError if an\n"
                 "update is already active.")

            .def("endUpdate",
                 +[](rdl2::SceneObject& self) {
                     if (!self.isUpdateActive()) {
                         throw std::runtime_error("endUpdate() called on '" + self.getName() +
                                                  "' without a matching beginUpdate()");
                     }
                     self.endUpdate();
                 },
                 "Ends the update started with beginUpdate(). Raises RuntimeError if no update\n"
                 "is active.")

            .def("isUpdateActive",
                 &rdl2::SceneObject::isUpdateActive,
                 "True between beginUpdate() and endUpdate().")

            //------------------------------------------------
            // Downcasting to derived types:

            .def("toDisplacement",
                 &PySceneObject_toDisplacement,
                 bp::return_internal_reference<>(),
                 "Downcast SceneObject to scene_rdl2.Displacement, only if this object is of type "
                 "scene_rdl2.SceneObjectInterface.DISPLACEMENT (1024).")

            .def("toVolumeShader",
                 &PySceneObject_toVolumeShader,
                 bp::return_internal_reference<>(),
                 "Downcast SceneObject to scene_rdl2.VolumeShader, only if this object is of type "
                 "scene_rdl2.SceneObjectInterface.VOLUMESHADER (16384).")

            .def("toTraceSet",
                 &PySceneObject_toTraceSet,
                 bp::return_internal_reference<>(),
                 "Downcast SceneObject to scene_rdl2.TraceSet, only if this object is of type "
                 "scene_rdl2.SceneObjectInterface.TRACESET (4194304). A Layer is a TraceSet.")

            .def("toJoint",
                 &PySceneObject_toJoint,
                 bp::return_internal_reference<>(),
                 "Downcast SceneObject to scene_rdl2.Joint, only if this object is of type "
                 "scene_rdl2.SceneObjectInterface.JOINT (8388608).")

            .def("toDisplayFilter",
                 &PySceneObject_toDisplayFilter,
                 bp::return_internal_reference<>(),
                 "Downcast SceneObject to scene_rdl2.DisplayFilter, only if this object is of type "
                 "scene_rdl2.SceneObjectInterface.DISPLAYFILTER (134217728).")

            .def("toLightFilterSet",
                 &PySceneObject_toLightFilterSet,
                 bp::return_internal_reference<>(),
                 "Downcast SceneObject to scene_rdl2.LightFilterSet, only if this object is of type "
                 "scene_rdl2.SceneObjectInterface.LIGHTFILTERSET (16777216).")

            .def("toShadowSet",
                 &PySceneObject_toShadowSet,
                 bp::return_internal_reference<>(),
                 "Downcast SceneObject to scene_rdl2.ShadowSet, only if this object is of type "
                 "scene_rdl2.SceneObjectInterface.SHADOWSET (33554432). A ShadowSet is a LightSet.")

            .def("toShadowReceiverSet",
                 &PySceneObject_toShadowReceiverSet,
                 bp::return_internal_reference<>(),
                 "Downcast SceneObject to scene_rdl2.ShadowReceiverSet, only if this object is of type "
                 "scene_rdl2.SceneObjectInterface.SHADOWRECEIVERSET (268435456). A ShadowReceiverSet "
                 "is a GeometrySet.")

            .def("toMap",
                 &PySceneObject_toMap,
                 bp::return_internal_reference<>(),
                 "Downcast SceneObject to scene_rdl2.Map, only if this object is of type "
                 "scene_rdl2.SceneObjectInterface.MAP (2048).")

            .def("toNormalMap",
                 &PySceneObject_toNormalMap,
                 bp::return_internal_reference<>(),
                 "Downcast SceneObject to scene_rdl2.NormalMap, only if this object is of type "
                 "scene_rdl2.SceneObjectInterface.NORMALMAP (67108864).")

            .def("toMetadata",
                 &PySceneObject_toMetadata,
                 bp::return_internal_reference<>(),
                 "Downcast SceneObject to scene_rdl2.Metadata, only if this object is of type "
                 "scene_rdl2.SceneObjectInterface.METADATA (262144).")

            .def("toUserData",
                 &PySceneObject_toUserData,
                 bp::return_internal_reference<>(),
                 "Downcast SceneObject to scene_rdl2.UserData, only if this object is of type "
                 "scene_rdl2.SceneObjectInterface.USERDATA (65536).")

            .def("toRenderOutput",
                 &PySceneObject_toRenderOutput,
                 bp::return_internal_reference<>(),
                 "Downcast SceneObject to scene_rdl2.RenderOutput, only if this object is of type "
                 "scene_rdl2.SceneObjectInterface.RENDEROUTPUT (32768).")

            .def("toNode",
                 &PySceneObject_toNode,
                 bp::return_internal_reference<>(),
                 "Downcast SceneObject to scene_rdl2.Node, only if this object is of type "
                 "scene_rdl2.SceneObjectInterface.NODE (16).")

            .def("toEnvMap",
                 &PySceneObject_toEnvMap,
                 bp::return_internal_reference<>(),
                 "Downcast SceneObject to scene_rdl2.EnvMap, only if this object is of type "
                 "scene_rdl2.SceneObjectInterface.ENVMAP (64).")

            .def("toMaterial",
                 &PySceneObject_toMaterial,
                 bp::return_internal_reference<>(),
                 "Downcast SceneObject to scene_rdl2.Material, only if this object is of type "
                 "scene_rdl2.SceneObjectInterface.MATERIAL (8192).")

            .def("toLight",
                 &PySceneObject_toLight,
                 bp::return_internal_reference<>(),
                 "Downcast SceneObject to scene_rdl2.Light, only if this object is of type "
                 "scene_rdl2.SceneObjectInterface.LIGHT (256).")

            .def("toLightSet",
                 &PySceneObject_toLightSet,
                 bp::return_internal_reference<>(),
                 "Downcast SceneObject to scene_rdl2.LightSet, only if this object is of type "
                 "scene_rdl2.SceneObjectInterface.LIGHTSET (8).")

            .def("toLightFilter",
                 &PySceneObject_toLightFilter,
                 bp::return_internal_reference<>(),
                 "Downcast SceneObject to scene_rdl2.LightFilter, only if this object is of type "
                 "scene_rdl2.SceneObjectInterface.LIGHT_FILTER (524288).")

            .def("toGeometry",
                 &PySceneObject_toGeometry,
                 bp::return_internal_reference<>(),
                 "Downcast SceneObject to scene_rdl2.Geometry, only if this object is of type "
                 "scene_rdl2.SceneObjectInterface.GEOMETRY (128).")

            .def("toCamera",
                 &PySceneObject_toCamera,
                 bp::return_internal_reference<>(),
                 "Downcast SceneObject to scene_rdl2.Camera, only if this object is of type "
                 "scene_rdl2.SceneObjectInterface.CAMERA (32).")

            .def("toLayer",
                 &PySceneObject_toLayer,
                 bp::return_internal_reference<>(),
                 "Downcast SceneObject to scene_rdl2.Layer, only if this object is of type "
                 "scene_rdl2.SceneObjectInterface.LAYER (4).")

            .def("toGeometrySet",
                 &PySceneObject_toGeometrySet,
                 bp::return_internal_reference<>(),
                 "Downcast SceneObject to scene_rdl2.GeometrySet, only if this object is of type "
                 "scene_rdl2.SceneObjectInterface.GEOMETRYSET (2).")
                 ;
    }

} // namespace py_scene_rdl2

