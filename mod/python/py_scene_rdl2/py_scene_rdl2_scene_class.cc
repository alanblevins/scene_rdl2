// Copyright 2023-2024 DreamWorks Animation LLC
// SPDX-License-Identifier: Apache-2.0

#include "boost_python.h"
#include "py_scene_rdl2.h"
#include "py_scene_rdl2_helpers.h"

// scene_rdl2
#include <scene_rdl2/scene/rdl2/Attribute.h>
#include <scene_rdl2/scene/rdl2/AttributeKey.h>
#include <scene_rdl2/scene/rdl2/Camera.h>
#include <scene_rdl2/scene/rdl2/SceneClass.h>
#include <scene_rdl2/scene/rdl2/SceneContext.h>
#include <scene_rdl2/scene/rdl2/Types.h>
using namespace scene_rdl2;

namespace py_scene_rdl2
{

    //------------------------------------
    // rdl2::SceneClass
    //------------------------------------

    using PySceneClassClass_t = bp::class_<rdl2::SceneClass,
                                           std::shared_ptr<rdl2::SceneClass>,
                                           boost::noncopyable>;

    // Every attribute type with a Python AttributeKey class, as
    // X(AttributeType enumerator, C++ type).
    #define PY_SCENE_RDL2_ATTRIBUTE_TYPES(X) \
        X(TYPE_BOOL, rdl2::Bool) \
        X(TYPE_INT, rdl2::Int) \
        X(TYPE_LONG, rdl2::Long) \
        X(TYPE_FLOAT, rdl2::Float) \
        X(TYPE_DOUBLE, rdl2::Double) \
        X(TYPE_STRING, rdl2::String) \
        X(TYPE_RGB, rdl2::Rgb) \
        X(TYPE_RGBA, rdl2::Rgba) \
        X(TYPE_VEC2F, rdl2::Vec2f) \
        X(TYPE_VEC2D, rdl2::Vec2d) \
        X(TYPE_VEC3F, rdl2::Vec3f) \
        X(TYPE_VEC3D, rdl2::Vec3d) \
        X(TYPE_VEC4F, rdl2::Vec4f) \
        X(TYPE_VEC4D, rdl2::Vec4d) \
        X(TYPE_MAT3F, rdl2::Mat3f) \
        X(TYPE_MAT3D, rdl2::Mat3d) \
        X(TYPE_MAT4F, rdl2::Mat4f) \
        X(TYPE_MAT4D, rdl2::Mat4d) \
        X(TYPE_SCENE_OBJECT, rdl2::SceneObject*) \
        X(TYPE_BOOL_VECTOR, rdl2::BoolVector) \
        X(TYPE_INT_VECTOR, rdl2::IntVector) \
        X(TYPE_LONG_VECTOR, rdl2::LongVector) \
        X(TYPE_FLOAT_VECTOR, rdl2::FloatVector) \
        X(TYPE_DOUBLE_VECTOR, rdl2::DoubleVector) \
        X(TYPE_STRING_VECTOR, rdl2::StringVector) \
        X(TYPE_RGB_VECTOR, rdl2::RgbVector) \
        X(TYPE_RGBA_VECTOR, rdl2::RgbaVector) \
        X(TYPE_VEC2F_VECTOR, rdl2::Vec2fVector) \
        X(TYPE_VEC2D_VECTOR, rdl2::Vec2dVector) \
        X(TYPE_VEC3F_VECTOR, rdl2::Vec3fVector) \
        X(TYPE_VEC3D_VECTOR, rdl2::Vec3dVector) \
        X(TYPE_VEC4F_VECTOR, rdl2::Vec4fVector) \
        X(TYPE_VEC4D_VECTOR, rdl2::Vec4dVector) \
        X(TYPE_MAT3F_VECTOR, rdl2::Mat3fVector) \
        X(TYPE_MAT3D_VECTOR, rdl2::Mat3dVector) \
        X(TYPE_MAT4F_VECTOR, rdl2::Mat4fVector) \
        X(TYPE_MAT4D_VECTOR, rdl2::Mat4dVector) \
        X(TYPE_SCENE_OBJECT_VECTOR, rdl2::SceneObjectVector) \
        X(TYPE_SCENE_OBJECT_INDEXABLE, rdl2::SceneObjectIndexable)

    template <typename T>
    bp::detail::keywords<5>
    generateDeclareAttrDefaultArgs()
    {
        return ( bp::arg("name"),
                 bp::arg("defaultValue"),
                 bp::arg("flags") = rdl2::FLAGS_NONE,
                 bp::arg("objectType") = rdl2::INTERFACE_GENERIC,
                 bp::arg("aliases") = bp::list() );
    }

    template <typename T>
    rdl2::AttributeKey<T>
    PySceneClass_declareAttribute(rdl2::SceneClass& self,
                                  const std::string& name,
                                  const T& defaultValue,
                                  rdl2::AttributeFlags flags,
                                  rdl2::SceneObjectInterface objectType,
                                  const bp::object& aliases)
    {
        // aliases may be any iterable of strings, such as a list or tuple.
        std::vector<std::string> aliasVector;
        for (bp::stl_input_iterator<std::string> it(aliases), end; it != end; ++it) {
            aliasVector.push_back(*it);
        }
        return self.declareAttribute<T>(name, defaultValue, flags, objectType, aliasVector);
    }

    // SceneClass::getAttribute(key) indexes its attribute vector without
    // checking the key, so an invalid key or one from another SceneClass would
    // read out of bounds. Find the attribute the key refers to instead.
    template <typename T>
    rdl2::Attribute*
    PySceneClass_getAttributeByKey(rdl2::SceneClass& self, const rdl2::AttributeKey<T>& key)
    {
        if (key.isValid()) {
            for (auto it = self.beginAttributes(); it != self.endAttributes(); ++it) {
                if ((*it)->getType() == rdl2::attributeType<T>() &&
                    rdl2::AttributeKey<T>(**it) == key) {
                    return *it;
                }
            }
        }
        const std::string message = "AttributeKey is invalid or does not belong to SceneClass '" +
                self.getName() + "'";
        PyErr_SetString(PyExc_ValueError, message.c_str());
        bp::throw_error_already_set();
        return nullptr;
    }

    template <typename T>
    void
    defGetAttributeByKey(PySceneClassClass_t& pyClass)
    {
        pyClass.def("getAttribute",
                    &PySceneClass_getAttributeByKey<T>,
                    bp::arg("key"),
                    bp::return_internal_reference<>(),
                    "Retrieves the full Attribute object for the given AttributeKey. Raises\n"
                    "ValueError if the key is invalid or belongs to another SceneClass.");
    }

    // Returns an AttributeKey of the class matching the attribute's type.
    bp::object
    PySceneClass_getAttributeKey(const rdl2::SceneClass& self, const std::string& name)
    {
        const rdl2::Attribute* attribute = self.getAttribute(name);
        switch (attribute->getType()) {
    #define PY_SCENE_RDL2_KEY_CASE(TYPE, T) \
        case rdl2::TYPE: return bp::object(self.getAttributeKey<T>(name));
        PY_SCENE_RDL2_ATTRIBUTE_TYPES(PY_SCENE_RDL2_KEY_CASE)
    #undef PY_SCENE_RDL2_KEY_CASE
        default:
            throw std::runtime_error("Attribute '" + name + "' has an unknown type");
        }
    }

    inline std::string
    createDeclareAttrDocstr(const std::string& typeName)
    {
        return  std::string(
                "NOTE: Python binding for rdl2::SceneClass::declareAttribute<" + typeName + ">(...)"
                "\n"
                "Declares an attribute of type '" + typeName + "'."
                "\n"
                "The flags may include things like whether the attribute is blurrable or "
                "bindable. Blurrable attributes store multiple values (one per timestep). "
                "Bindable attributes can have other SceneObjects bound to them in "
                "addition to having a value."
                "\n"
                "The objectType is optional, and only relevant if the attribute's type is "
                "SceneObject* or SceneObjectVector. In that case, the objectType defines interface "
                "constraints on what kinds of SceneObjects can be set as a value."
                "\n"
                "The aliases are optional. If non-empty, attribute aliases will be set for this "
                "attribute.  The aliases must not collide with any other attribute name or alias "
                "in the SceneClass."
                "\n"
                "The initial value of this attribute will be a sane default for the type, "
                "such as 0 for numeric types, '' for strings (empty string), etc."
                "\n"
                "Inputs:   name          The name of the attribute. \n"
                "          defaultValue  The default value for this attribute in new SceneObjects."
                "          flags         Attribute flags, such as blurrable or bindable. \n"
                "          objectType    The type of SceneObjects that can be set ONLY if the "
                "attribute type '" + typeName + "' is SceneObject* or SceneObjectVector. \n"
                "Returns an AttributeKey for fast, type safe gets and sets on any SceneObject of this SceneClass.");
    }

    void
    registerSceneClassPyBinding()
    {
        static const std::string rdl2SceneClassDocstring =
                 "The SceneClass represents all the metadata and structure of SceneObjects of a particular type. "
                 "It is analogous to a C++ class for render objects that are declared at runtime."
                 "\n"
                 "In addition to allowing the declaration of attributes, it also handles a lot of the messy "
                 "details around stamping out SceneObjects and accessing specific attribute values. Those "
                 "are all internal details to RDL though, and aren't exposed through the public API."
                 "\n"
                 "Once the SceneClass is 'complete', no more attribute declarations can occur. The SceneContext "
                 "will handle this for you automatically, just be aware that the only place you can declare "
                 "attributes is inside your declaration function (rdl_declare() for DSOs, ClassDeclareFunc "
                 "for builtins)."
                 "\n"
                 "Thread Safety: \n"
                 "  - The model is very similar to much of the rest of RDL. The read-only API is explicitly "
                 "defined by const methods, and reading from multiple threads is safe."
                 "\n"
                 "  - If anyone is writing to a SceneClass (such as declaring new attributes or modifying "
                 "metadata in the attributes themselves), while you're reading it... game over. "
                 "RDL does not synchronize that for you.";

        PySceneClassClass_t pySceneClass("SceneClass", rdl2SceneClassDocstring.c_str(), bp::no_init);

        pySceneClass

            .def("getName",
                 &rdl2::SceneClass::getName,
                 bp::return_value_policy<bp::copy_const_reference>(),
                 "Returns the name of the SceneClass.")

            .def("getDeclaredInterface",
                 &rdl2::SceneClass::getDeclaredInterface,
                 "Returns the declared interface of SceneObjects of this class. "
                 "Only valid after declare() has been called.")

            .def("getSourcePath",
                 &rdl2::SceneClass::getSourcePath,
                 "Returns the path to where this SceneClass came from. If it came from a DSO or proxy DSO, "
                 "it returns the file system path to that DSO. If it is a built-in SceneClass, it returns "
                 "an empty string."
                 "\n"
                 "Returns file system path to the source of this SceneClass or an empty string if it's built-in.")

            .def("getSceneContext", &rdl2::SceneClass::getSceneContext, bp::return_internal_reference<>())

            .def("setComplete",
                 &rdl2::SceneClass::setComplete,
                 "Indicates that attribute declaration is finished and no more attributes will be declared.")

             //----------------------
             // provide all rdl2::SceneClass::declareAttribute<T> overloads

            .def("declareBoolAttr",
                 &PySceneClass_declareAttribute<rdl2::Bool>,
                 generateDeclareAttrDefaultArgs<rdl2::Bool>(),
                 createDeclareAttrDocstr("Bool").c_str())

            .def("declareIntAttr",
                 &PySceneClass_declareAttribute<rdl2::Int>,
                 generateDeclareAttrDefaultArgs<rdl2::Int>(),
                 createDeclareAttrDocstr("Int").c_str())

            .def("declareLongAttr",
                 &PySceneClass_declareAttribute<rdl2::Long>,
                 generateDeclareAttrDefaultArgs<rdl2::Long>(),
                 createDeclareAttrDocstr("Long").c_str())

            .def("declareFloatAttr",
                 &PySceneClass_declareAttribute<rdl2::Float>,
                 generateDeclareAttrDefaultArgs<rdl2::Float>(),
                 createDeclareAttrDocstr("Float").c_str())

            .def("declareDoubleAttr",
                 &PySceneClass_declareAttribute<rdl2::Double>,
                 generateDeclareAttrDefaultArgs<rdl2::Double>(),
                 createDeclareAttrDocstr("Double").c_str())

            .def("declareStringAttr",
                 &PySceneClass_declareAttribute<rdl2::String>,
                 generateDeclareAttrDefaultArgs<rdl2::String>(),
                 createDeclareAttrDocstr("String").c_str())

            .def("declareRgbAttr",
                 &PySceneClass_declareAttribute<rdl2::Rgb>,
                 generateDeclareAttrDefaultArgs<rdl2::Rgb>(),
                 createDeclareAttrDocstr("Rgb").c_str())

            .def("declareRgbaAttr",
                 &PySceneClass_declareAttribute<rdl2::Rgba>,
                 generateDeclareAttrDefaultArgs<rdl2::Rgba>(),
                 createDeclareAttrDocstr("Rgba").c_str())

            .def("declareVec2fAttr",
                 &PySceneClass_declareAttribute<rdl2::Vec2f>,
                 generateDeclareAttrDefaultArgs<rdl2::Vec2f>(),
                 createDeclareAttrDocstr("Vec2f").c_str())

            .def("declareVec2dAttr",
                 &PySceneClass_declareAttribute<rdl2::Vec2d>,
                 generateDeclareAttrDefaultArgs<rdl2::Vec2d>(),
                 createDeclareAttrDocstr("Vec2d").c_str())

            .def("declareVec3fAttr",
                 &PySceneClass_declareAttribute<rdl2::Vec3f>,
                 generateDeclareAttrDefaultArgs<rdl2::Vec3f>(),
                 createDeclareAttrDocstr("Vec3f").c_str())

            .def("declareVec3dAttr",
                 &PySceneClass_declareAttribute<rdl2::Vec3d>,
                 generateDeclareAttrDefaultArgs<rdl2::Vec3d>(),
                 createDeclareAttrDocstr("Vec3d").c_str())

            .def("declareVec4fAttr",
                 &PySceneClass_declareAttribute<rdl2::Vec4f>,
                 generateDeclareAttrDefaultArgs<rdl2::Vec4f>(),
                 createDeclareAttrDocstr("Vec4f").c_str())

            .def("declareVec4dAttr",
                 &PySceneClass_declareAttribute<rdl2::Vec4d>,
                 generateDeclareAttrDefaultArgs<rdl2::Vec4d>(),
                 createDeclareAttrDocstr("Vec4d").c_str())

            .def("declareMat4fAttr",
                 &PySceneClass_declareAttribute<rdl2::Mat4f>,
                 generateDeclareAttrDefaultArgs<rdl2::Mat4f>(),
                 createDeclareAttrDocstr("Mat4f").c_str())

            .def("declareMat4dAttr",
                 &PySceneClass_declareAttribute<rdl2::Mat4d>,
                 generateDeclareAttrDefaultArgs<rdl2::Mat4d>(),
                 createDeclareAttrDocstr("Mat4d").c_str())

            //----------------------

            .def("getAttribute",
                 ( rdl2::Attribute* (rdl2::SceneClass::*) (const std::string&) ) &rdl2::SceneClass::getAttribute,
                 bp::arg("name"),
                 bp::return_internal_reference<>(),
                 "Retrieves the full Attribute object for the attribute with the given name. This can be used "
                 "to get more details about an attribute (such as its metadata, etc.) if you only know the "
                 "name. \n"
                 "\n"
                 "Inputs:    name    The name of the attribute you want. \n"
                 "Returns:     A read-only version of the Attribute object.")

            .def("getAttributeKey",
                 &PySceneClass_getAttributeKey,
                 bp::arg("name"),
                 "Retrieves the AttributeKey for the attribute with the given name, as the\n"
                 "AttributeKey class matching the attribute's type (e.g. AttributeKeyFloat).")

            .def("getAttributeNamesAndTypes",
                 &getAttributeNamesAndTypes,
                 "(Python Only) Returns a dictionary containing all Attribute names and their rdl2 types.")

            .def("getAttributeGroupNames",
                 &getAttributeGroupNames,
                 "WRITE HELP LATER")

            .def("getAttributeGroupSize",
                 &getAttributeGroupSize,
                 bp::arg("groupName"),
                 "WRITE HELP LATER")

            .def("getAttributeFromGroup",
                 &getAttributeFromGroup,
                 ( bp::arg("groupName"), bp::arg("index") ),
                 bp::return_internal_reference<>(),
                 "WRITE HELP LATER")

            .def("getAttributeCount",
                 &getAttributeCount,
                 "WRITE HELP LATER")

            .def("getAttributeAt",
                 &getAttributeAt,
                 bp::arg("index"),
                 bp::return_internal_reference<>(),
                 "WRITE HELP LATER")

            .def("getAttributeNamesAndIndices",
                 &getAttributeNamesAndIndices,
                 "WRITE HELP LATER")

            .def("getAttributeNames",
                 &getAttributeNames,
                 "WRITE HELP LATER")
                    ;

        // getAttribute(key) overloads, one per AttributeKey class.
    #define PY_SCENE_RDL2_DEF_GET_ATTRIBUTE(TYPE, T) defGetAttributeByKey<T>(pySceneClass);
        PY_SCENE_RDL2_ATTRIBUTE_TYPES(PY_SCENE_RDL2_DEF_GET_ATTRIBUTE)
    #undef PY_SCENE_RDL2_DEF_GET_ATTRIBUTE

        // TODO: provide bindings for rest of the methods, or expose any maps/vectors, etc.
    }

} // namespace py_scene_rdl2

