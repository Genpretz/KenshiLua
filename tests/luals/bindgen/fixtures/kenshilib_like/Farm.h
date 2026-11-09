// Parser fixture in the KenshiLib dialect: RVA, vtable and offset comments,
// _NV_/_CONSTRUCTOR pairs, a FastArray field and a static member.
#pragma once

namespace Ogre
{
    class Vector3
    {
    public:
        float x, y, z;
        Vector3() : x(0), y(0), z(0) {}
        Vector3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    };

    template <typename T>
    class FastArray
    {
    public:
        void clear();
    };
}

class GameData;
class Character;
class StaticBoxEntity;

enum CropType
{
    CROP_NULL,
    CROP_GREEN
};

class Base
{
public:
    virtual ~Base();// public RVA = 0x1000 vtable offset = 0x0
    virtual void update();// public RVA = 0x1020 vtable offset = 0x0
    void baseThing();// public RVA = 0x1010
    int baseField; // 0x8 Member
};

class Farm : public Base
{
public:
    // Base offset = 0x0, length = 0x10
    Farm(GameData* data, const Ogre::Vector3& position);// public RVA = 0xE83E0
    Farm* _CONSTRUCTOR(GameData* data, const Ogre::Vector3& position);// public RVA = 0xE83E0
    virtual ~Farm();// public RVA = 0xE4410 vtable offset = 0x0
    void _DESTRUCTOR();// public RVA = 0xE4410 vtable offset = 0x0
    virtual void update() override;// public RVA = 0xE5540 vtable offset = 0x0
    void _NV_update();// public RVA = 0xE5540 vtable offset = 0x0
    void operate(Character* who, float amount);// public RVA = 0xE59A0
    bool destroyAPlant();// public RVA = 0xE47C0
    float getCropMult(CropType typ);// public RVA = 0xF53A0
    static float getFertilityMultiplier(float resourceLevel, GameData* farmData);// public RVA = 0xE42E0
    void noAddress();// public
    Ogre::FastArray<Character*> workers; // 0x10 Member
    Ogre::FastArray<float> weights; // 0x28 Member
    Ogre::Vector3 position; // 0x40 Member
    StaticBoxEntity* clickHull; // 0x50 Member
    float rate; // 0x58 Member
    bool isHydroponic; // 0x5C Member
    static int farmCount; // RVA = 0x1C0A810 Static Member
};
