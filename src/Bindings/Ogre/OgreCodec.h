#pragma once
// LuaCodec specializations for Ogre types. Lua/LuaCodec.h includes this file after the primary
// template so every translation unit sees the same specializations.
#include "Lua/LuaCodec.h"
#include "Lua/BindingHelpers.h"
#include "Bindings/Ogre/OgreBindings.h"
#include "Bindings/Ogre/MovableObjectBinding.h"
#include "Bindings/Ogre/NodeBinding.h"
#include "Bindings/Ogre/ResourceBinding.h"

#include <ogre/OgreVector2.h>
#include <ogre/OgreVector3.h>
#include <ogre/OgreVector4.h>
#include <ogre/OgreQuaternion.h>
#include <ogre/OgreColourValue.h>

namespace KenshiLua
{
    // Polymorphic engine pointers. These explicit specializations take precedence over the generic
    // pointer codec, so a MovableObject*, Node* or Resource* stored in a container or returned by a
    // Kenshi method is pushed with its most-derived registered metatable (OgreBindings.h). Reads
    // accept the base metatable and every registered derived one through the metatable chain.
    template <>
    struct LuaCodec<Ogre::MovableObject*>
    {
        static void push(lua_State* L, Ogre::MovableObject* val, const char* /*meta*/)
        {
            OgreBindings::pushMovableObject(L, val);
        }

        static Ogre::MovableObject* read(lua_State* L, int idx, const char* meta)
        {
            return checkObject<Ogre::MovableObject>(L, idx, meta ? meta : MovableObjectBinding::getMetatableName());
        }
    };

    template <>
    struct LuaCodec<Ogre::Node*>
    {
        static void push(lua_State* L, Ogre::Node* val, const char* /*meta*/)
        {
            OgreBindings::pushNode(L, val);
        }

        static Ogre::Node* read(lua_State* L, int idx, const char* meta)
        {
            return checkObject<Ogre::Node>(L, idx, meta ? meta : NodeBinding::getMetatableName());
        }
    };

    template <>
    struct LuaCodec<Ogre::Resource*>
    {
        static void push(lua_State* L, Ogre::Resource* val, const char* /*meta*/)
        {
            OgreBindings::pushResource(L, val);
        }

        static Ogre::Resource* read(lua_State* L, int idx, const char* meta)
        {
            return checkObject<Ogre::Resource>(L, idx, meta ? meta : ResourceBinding::getMetatableName());
        }
    };

    // Math value types travel as Lua tables (Lua/BindingHelpers.h push and check helpers).
    template <>
    struct LuaCodec<Ogre::Vector2>
    {
        static void push(lua_State* L, const Ogre::Vector2& val, const char* meta)
        {
            pushVector2(L, val);
        }

        static Ogre::Vector2 read(lua_State* L, int idx, const char* meta)
        {
            Ogre::Vector2 v(0.0f, 0.0f);
            checkVector2(L, idx, v);
            return v;
        }
    };

    template <>
    struct LuaCodec<Ogre::Vector3>
    {
        static void push(lua_State* L, const Ogre::Vector3& val, const char* meta)
        {
            pushVector3(L, val);
        }

        static Ogre::Vector3 read(lua_State* L, int idx, const char* meta)
        {
            Ogre::Vector3 v(0.0f, 0.0f, 0.0f);
            checkVector3(L, idx, v);
            return v;
        }
    };

    template <>
    struct LuaCodec<Ogre::Vector4>
    {
        static void push(lua_State* L, const Ogre::Vector4& val, const char* meta)
        {
            pushVector4(L, val);
        }

        static Ogre::Vector4 read(lua_State* L, int idx, const char* meta)
        {
            Ogre::Vector4 v(0.0f, 0.0f, 0.0f, 0.0f);
            checkVector4(L, idx, v);
            return v;
        }
    };

    template <>
    struct LuaCodec<Ogre::Quaternion>
    {
        static void push(lua_State* L, const Ogre::Quaternion& val, const char* meta)
        {
            pushQuaternion(L, val);
        }

        static Ogre::Quaternion read(lua_State* L, int idx, const char* meta)
        {
            Ogre::Quaternion q(1.0f, 0.0f, 0.0f, 0.0f);
            checkQuaternion(L, idx, q);
            return q;
        }
    };

    template <>
    struct LuaCodec<Ogre::ColourValue>
    {
        static void push(lua_State* L, const Ogre::ColourValue& val, const char* meta)
        {
            pushColourValue(L, val);
        }

        static Ogre::ColourValue read(lua_State* L, int idx, const char* meta)
        {
            Ogre::ColourValue c(0.0f, 0.0f, 0.0f, 1.0f);
            checkColourValue(L, idx, c);
            return c;
        }
    };
}
