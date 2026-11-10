#include "pch.h"
#include "kenshi\gui\PortraitManager.h"
#include "PortraitManagerBinding.h"
#include "Lua/BindingHelpers.h"
#include "Bindings/Kenshi/ActivePlatoonBinding.h"
#include "Bindings/Kenshi/CharacterBinding.h"
#include "Bindings/Kenshi/Gui/PortraitDataBinding.h"
#include "Bindings/Kenshi/Gui/PortraitImageBinding.h"
#include "Bindings/Kenshi/Util/iVector2Binding.h"
#include "Bindings/Kenshi/Util/HandBinding.h"
#include "Bindings/MyGUI/ImageBoxBinding.h"
#include "Bindings/Ogre/TexturePtrBinding.h"

namespace KenshiLua
{

static PortraitManager* getInstance(lua_State* L, int idx)
{
    return checkObject<PortraitManager>(L, idx, PortraitManagerBinding::getMetatableName());
}

// --- Getters for PortraitManager ---
static int PortraitManager_get_textureSize(lua_State* L)
{
    PortraitManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "PortraitManager is nil");
    return pushObject<iVector2>(L, &instance->textureSize, iVector2Binding::getMetatableName());
}

static int PortraitManager_get_textureName(lua_State* L)
{
    PortraitManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "PortraitManager is nil");
    lua_pushstring(L, instance->textureName.c_str());
    return 1;
}

static int PortraitManager_get_texturePortraitSize(lua_State* L)
{
    PortraitManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "PortraitManager is nil");
    return pushObject<iVector2>(L, &instance->texturePortraitSize, iVector2Binding::getMetatableName());
}

static int PortraitManager_get_maxIndex(lua_State* L)
{
    PortraitManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "PortraitManager is nil");
    lua_pushinteger(L, instance->maxIndex);
    return 1;
}

static int PortraitManager_get_imagesIndices(lua_State* L)
{
    PortraitManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "PortraitManager is nil");
    lua_pushlightuserdata(L, (void*)instance->imagesIndices);
    return 1;
}

static int PortraitManager_get_disableUpdate(lua_State* L)
{
    PortraitManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "PortraitManager is nil");
    lua_pushboolean(L, instance->disableUpdate ? 1 : 0);
    return 1;
}

// --- Setters for PortraitManager ---
static int PortraitManager_set_textureSize(lua_State* L)
{
    PortraitManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "PortraitManager is nil");
    instance->textureSize = *checkObject<iVector2>(L, 2, iVector2Binding::getMetatableName());
    return 0;
}

static int PortraitManager_set_textureName(lua_State* L)
{
    PortraitManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "PortraitManager is nil");
    instance->textureName = luaL_checkstring(L, 2);
    return 0;
}

static int PortraitManager_set_texturePortraitSize(lua_State* L)
{
    PortraitManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "PortraitManager is nil");
    instance->texturePortraitSize = *checkObject<iVector2>(L, 2, iVector2Binding::getMetatableName());
    return 0;
}

static int PortraitManager_set_maxIndex(lua_State* L)
{
    PortraitManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "PortraitManager is nil");
    instance->maxIndex = (unsigned short)luaL_checkinteger(L, 2);
    return 0;
}

static int PortraitManager_set_disableUpdate(lua_State* L)
{
    PortraitManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "PortraitManager is nil");
    instance->disableUpdate = lua_toboolean(L, 2) != 0;
    return 0;
}

static int PortraitManager_get_texture(lua_State* L)
{
    PortraitManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "PortraitManager is nil");
    return pushValue<Ogre::SharedPtr<Ogre::Texture> >(L, instance->texture, TexturePtrBinding::getMetatableName());
}

static int PortraitManager_set_texture(lua_State* L)
{
    PortraitManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "PortraitManager is nil");
    instance->texture = *checkObject<Ogre::SharedPtr<Ogre::Texture> >(L, 2, TexturePtrBinding::getMetatableName());
    return 0;
}

int PortraitManagerBinding::init(lua_State* L)
{
    PortraitManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "PortraitManager is nil");

    instance->init();
    return 0;
}

int PortraitManagerBinding::destroy(lua_State* L)
{
    PortraitManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "PortraitManager is nil");

    instance->destroy();
    return 0;
}

int PortraitManagerBinding::setUpdateEnabled(lua_State* L)
{
    PortraitManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "PortraitManager is nil");

    bool enabled = lua_toboolean(L, 2) != 0;
    instance->setUpdateEnabled(enabled);
    return 0;
}

int PortraitManagerBinding::reloadPortraits(lua_State* L)
{
    PortraitManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "PortraitManager is nil");

    instance->reloadPortraits();
    return 0;
}

int PortraitManagerBinding::reloadTexture(lua_State* L)
{
    PortraitManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "PortraitManager is nil");

    instance->reloadTexture();
    return 0;
}

int PortraitManagerBinding::saveTexture(lua_State* L)
{
    PortraitManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "PortraitManager is nil");

    instance->saveTexture();
    return 0;
}

int PortraitManagerBinding::clearPortraits(lua_State* L)
{
    PortraitManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "PortraitManager is nil");

    bool loadTexture = lua_toboolean(L, 2) != 0;
    instance->clearPortraits(loadTexture);
    return 0;
}

int PortraitManagerBinding::getCharacterFlashing(lua_State* L)
{
    PortraitManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "PortraitManager is nil");

    Character* character = checkObject<Character>(L, 2, CharacterBinding::getMetatableName());
    bool result = instance->getCharacterFlashing(character);
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int PortraitManagerBinding::getCharacterInCombat(lua_State* L)
{
    PortraitManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "PortraitManager is nil");

    Character* character = checkObject<Character>(L, 2, CharacterBinding::getMetatableName());
    bool result = instance->getCharacterInCombat(character);
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int PortraitManagerBinding::getCharacterDown(lua_State* L)
{
    PortraitManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "PortraitManager is nil");

    Character* character = checkObject<Character>(L, 2, CharacterBinding::getMetatableName());
    bool result = instance->getCharacterDown(character);
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int PortraitManagerBinding::getSquadFlashing(lua_State* L)
{
    PortraitManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "PortraitManager is nil");

    ActivePlatoon* platoon = checkObject<ActivePlatoon>(L, 2, ActivePlatoonBinding::getMetatableName());
    bool result = instance->getSquadFlashing(platoon);
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int PortraitManagerBinding::getInstanceMethod(lua_State* L)
{
    PortraitManager* result = PortraitManager::getInstance();
    return pushObject<PortraitManager>(L, result, PortraitManagerBinding::getMetatableName());
}

int PortraitManagerBinding::getPortrait(lua_State* L)
{
    PortraitManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "PortraitManager is nil");

    hand* characterHandle = checkObject<hand>(L, 2, HandBinding::getMetatableName());
    if (!characterHandle) return luaL_error(L, "Argument 2 to getPortrait must be hand");
    PortraitData* result = instance->getPortrait(*characterHandle);
    return pushObject<PortraitData>(L, result, PortraitDataBinding::getMetatableName());
}

int PortraitManagerBinding::updatePortrait(lua_State* L)
{
    PortraitManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "PortraitManager is nil");

    hand* oldHandle = checkObject<hand>(L, 2, HandBinding::getMetatableName());
    hand* newHandle = checkObject<hand>(L, 3, HandBinding::getMetatableName());
    if (!oldHandle || !newHandle) return luaL_error(L, "Arguments to updatePortrait must be hand");
    instance->updatePortrait(*oldHandle, *newHandle);
    return 0;
}

int PortraitManagerBinding::updatePortraitImage(lua_State* L)
{
    PortraitManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "PortraitManager is nil");

    hand* characterHandle = checkObject<hand>(L, 2, HandBinding::getMetatableName());
    if (!characterHandle) return luaL_error(L, "Argument 2 to updatePortraitImage must be hand");
    bool result = instance->updatePortraitImage(*characterHandle);
    lua_pushboolean(L, result ? 1 : 0);
    return 1;
}

int PortraitManagerBinding::setImageWidget(lua_State* L)
{
    PortraitManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "PortraitManager is nil");

    hand* characterHandle = checkObject<hand>(L, 2, HandBinding::getMetatableName());
    if (!characterHandle) return luaL_error(L, "Argument 2 to setImageWidget must be hand");
    MyGUI::ImageBox* imgBox = checkObject<MyGUI::ImageBox>(L, 3, ImageBoxBinding::getMetatableName());
    bool force = lua_toboolean(L, 4) != 0;
    instance->setImageWidget(*characterHandle, imgBox, force);
    return 0;
}

int PortraitManagerBinding::setImageWidgetNPC(lua_State* L)
{
    PortraitManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "PortraitManager is nil");

    Character* character = checkObject<Character>(L, 2, CharacterBinding::getMetatableName());
    if (!character) return luaL_error(L, "Argument 2 to setImageWidgetNPC must be Character");
    MyGUI::ImageBox* imgBox = checkObject<MyGUI::ImageBox>(L, 3, ImageBoxBinding::getMetatableName());
    if (!imgBox) return luaL_error(L, "Argument 3 to setImageWidgetNPC must be MyGUI::ImageBox");
    instance->setImageWidgetNPC(character, imgBox);
    return 0;
}

int PortraitManagerBinding::createPortraitImage(lua_State* L)
{
    PortraitManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "PortraitManager is nil");

    Character* character = checkObject<Character>(L, 2, CharacterBinding::getMetatableName());
    PortraitImage* portraitImage = nullptr;
    bool result = instance->createPortraitImage(portraitImage, character);
    lua_pushboolean(L, result ? 1 : 0);
    pushObject<PortraitImage>(L, portraitImage, PortraitImageBinding::getMetatableName());
    return 2;
}

int PortraitManagerBinding::getNextIndices(lua_State* L)
{
    PortraitManager* instance = getInstance(L, 1);
    if (!instance) return luaL_error(L, "PortraitManager is nil");

    unsigned char indexX = 0;
    unsigned char indexY = 0;
    instance->getNextIndices(indexX, indexY);
    lua_pushinteger(L, (lua_Integer)indexX);
    lua_pushinteger(L, (lua_Integer)indexY);
    return 2;
}

/*
LIGHTUSERDATA DEPENDENCIES:
  - PortraitManager_get_imagesIndices: bool* (unbound pointer)
*/

/*
Skipped properties needing manual binding:
  line 68: images (std::vector<std::pair<bool, PortraitImage*>, Ogre::STLAllocator<std::pair<bool, PortraitImage*>, Ogre::GeneralAllocPolicy > >) - unsupported type
  line 69: characterPortraits (std::map<hand, std::pair<PortraitData*, PortraitImage*>, std::less<hand>, Ogre::STLAllocator<std::pair<hand const, std::pair<PortraitData*, PortraitImage*> >, Ogre::GeneralAllocPolicy > >) - unsupported type
*/

int PortraitManagerBinding::gc(lua_State* L)
{
    // Implementation depends on ownership model
    return 0;
}

int PortraitManagerBinding::tostring(lua_State* L)
{
    lua_pushstring(L, "KenshiLua.PortraitManager object");
    return 1;
}

void PortraitManagerBinding::registerBinding(lua_State* L)
{
    static const luaL_Reg meta[] = {
        { "__gc",       PortraitManagerBinding::gc },
        { "__tostring", PortraitManagerBinding::tostring },
        { 0, 0 }
    };

    static const luaL_Reg methods[] = {
        { "init", PortraitManagerBinding::init },
        { "destroy", PortraitManagerBinding::destroy },
        { "setUpdateEnabled", PortraitManagerBinding::setUpdateEnabled },
        { "reloadPortraits", PortraitManagerBinding::reloadPortraits },
        { "reloadTexture", PortraitManagerBinding::reloadTexture },
        { "saveTexture", PortraitManagerBinding::saveTexture },
        { "clearPortraits", PortraitManagerBinding::clearPortraits },
        { "getCharacterFlashing", PortraitManagerBinding::getCharacterFlashing },
        { "getCharacterInCombat", PortraitManagerBinding::getCharacterInCombat },
        { "getCharacterDown", PortraitManagerBinding::getCharacterDown },
        { "getSquadFlashing", PortraitManagerBinding::getSquadFlashing },
        { "getPortrait", PortraitManagerBinding::getPortrait },
        { "updatePortrait", PortraitManagerBinding::updatePortrait },
        { "updatePortraitImage", PortraitManagerBinding::updatePortraitImage },
        { "setImageWidget", PortraitManagerBinding::setImageWidget },
        { "setImageWidgetNPC", PortraitManagerBinding::setImageWidgetNPC },
        { "getInstance", PortraitManagerBinding::getInstanceMethod },
        { "createPortraitImage", PortraitManagerBinding::createPortraitImage },
        { "getNextIndices", PortraitManagerBinding::getNextIndices },
        { 0, 0 }
    };

    registerClass(
        L, 
        PortraitManagerBinding::getMetatableName(), 
        meta, 
        methods, 
        genericPropertyIndex, 
        genericPropertyNewIndex
    );

    luaL_getmetatable(L, PortraitManagerBinding::getMetatableName());
    lua_newtable(L); // Create __getters table
    registerGetter(L, "textureSize", PortraitManager_get_textureSize);
    registerGetter(L, "textureName", PortraitManager_get_textureName);
    registerGetter(L, "texturePortraitSize", PortraitManager_get_texturePortraitSize);
    registerGetter(L, "maxIndex", PortraitManager_get_maxIndex);
    registerGetter(L, "imagesIndices", PortraitManager_get_imagesIndices);
    registerGetter(L, "disableUpdate", PortraitManager_get_disableUpdate);
    registerGetter(L, "texture", PortraitManager_get_texture);
    lua_setfield(L, -2, "__getters"); // Bind to metatable

    lua_newtable(L); // Create __setters table
    registerSetter(L, "textureSize", PortraitManager_set_textureSize);
    registerSetter(L, "textureName", PortraitManager_set_textureName);
    registerSetter(L, "texturePortraitSize", PortraitManager_set_texturePortraitSize);
    registerSetter(L, "maxIndex", PortraitManager_set_maxIndex);
    registerSetter(L, "disableUpdate", PortraitManager_set_disableUpdate);
    registerSetter(L, "texture", PortraitManager_set_texture);
    lua_setfield(L, -2, "__setters"); // Bind to metatable

    lua_pop(L, 1); // Pop the metatable off the stack

    // Register global class table for static methods
    pushGlobalTable(L, "PortraitManager");
    registerStaticMethod(L, "getInstance", PortraitManagerBinding::getInstanceMethod);
    lua_setglobal(L, "PortraitManager");
}

} // namespace KenshiLua