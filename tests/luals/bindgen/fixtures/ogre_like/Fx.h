// Parser fixture in the shape of the Ogre headers: export macro, inline bodies,
// defaults with static data, overloads, nested enums, operators, templates.
#pragma once

#include <utility>

#define FX_EXPORT
#define FX_DECLARE_IMPL(name) void name##Impl();
#define FX_DEPRECATED __declspec(deprecated)

namespace Fx
{
    typedef float Real;
    typedef unsigned int uint32;

    class Turn;

    class FX_EXPORT Vector3f
    {
    public:
        Real x, y, z;
        inline Vector3f() : x(0), y(0), z(0) {}
        inline Vector3f(const Real fX, const Real fY, const Real fZ) : x(fX), y(fY), z(fZ) {}
        explicit Vector3f(const Real* const r);
        inline Real length() const { return x * x + y * y + z * z; }
        inline Real operator[](const unsigned int i) const { return *(&x + i); }
        inline Vector3f operator+(const Vector3f& rhs) const { return Vector3f(x + rhs.x, y + rhs.y, z + rhs.z); }
        inline Vector3f& operator+=(const Vector3f& rhs) { x += rhs.x; y += rhs.y; z += rhs.z; return *this; }
        inline Vector3f operator*(const Real s) const { return Vector3f(x * s, y * s, z * s); }
        inline Vector3f operator-() const { return Vector3f(-x, -y, -z); }
        inline bool operator==(const Vector3f& rhs) const { return x == rhs.x && y == rhs.y && z == rhs.z; }
        inline bool operator!=(const Vector3f& rhs) const { return !(*this == rhs); }
        inline Real normalise() { Real l = length(); x /= l; y /= l; z /= l; return l; }
        void swap(Vector3f& other);
        static const Vector3f ZERO;
        static const Vector3f UNIT_Y;
        inline friend Vector3f operator*(const Real s, const Vector3f& v) { return Vector3f(v.x * s, v.y * s, v.z * s); }
    };

    class FX_EXPORT Angle
    {
        Real mValue;
    public:
        explicit Angle(Real r = 0) : mValue(r) {}
        Angle(const Turn& t);
        inline Real value() const { return mValue; }
        inline Angle operator+(const Angle& a) const { return Angle(mValue + a.mValue); }
        Angle operator+(const Turn& t) const;
        inline Angle& operator+=(const Angle& a) { mValue += a.mValue; return *this; }
        inline Angle operator*(Real f) const { return Angle(mValue * f); }
        inline bool operator<(const Angle& a) const { return mValue < a.mValue; }
        inline bool operator==(const Angle& a) const { return mValue == a.mValue; }
        Angle& operator=(const Angle& a) { mValue = a.mValue; return *this; }
    };

    class FX_EXPORT Turn
    {
        Real mValue;
    public:
        Turn(Real d = 0) : mValue(d) {}
        inline Real value() const { return mValue; }
    };

    inline Angle operator*(Real f, const Angle& a) { return Angle(f * a.value()); }

    class Alloc
    {
    public:
        void* allocate(unsigned int bytes);
    };

    class FX_EXPORT Thing
    {
        uint32 mId;
    public:
        inline uint32 getId() const { return mId; }
    };

    class Deferred;

    class FX_EXPORT Listener
    {
    public:
        virtual void nodeUpdated(const class Node* node) = 0;
    };

    // Unbound first base: its public members are flattened onto Node.
    class FX_EXPORT Positioned
    {
    public:
        inline Real baseScale() const { return 1.0f; }
    };

    class FX_EXPORT Node : public Alloc, public Positioned, public Thing
    {
    public:
        enum TransformSpace
        {
            TS_LOCAL,
            TS_PARENT,
            TS_WORLD
        };
        Node();
        virtual ~Node();
        void setPosition(const Vector3f& pos);
        void setPosition(Real x, Real y, Real z);
        const Vector3f& getPosition() const;
        void yaw(const Angle& angle, TransformSpace relativeTo = TS_LOCAL);
        void translate(const Vector3f& d, TransformSpace relativeTo = TS_PARENT);
        void look(const Vector3f& target, const Vector3f& up = Vector3f::UNIT_Y);
        void orient(const Vector3f& target, const Vector3f& up = Vector3f::ZERO);
        Node* getParent() const;
        Node* getChild(unsigned int index) const;
        Node* getChild(const char* name) const;
        void setListener(Listener* listener);
        Deferred* getDeferred() const;
        int pick(int a);
        int pick(Real a);
        bool intersects(const Vector3f& point, Real* distance) const;
        inline void getAxes(Vector3f& axis, Angle& angle) const { axis = Vector3f(0, 1, 0); angle = Angle(1.0f); }
        inline std::pair<bool, Real> cast(const Vector3f& direction) const { return std::pair<bool, Real>(direction.x > 0, 2.0f); }
        inline void getExtents(Real& left, Real& right) const { left = -1.0f; right = 1.0f; }
        inline bool isVisible(const Vector3f& point, TransformSpace* space = 0) const { if (space) *space = TS_WORLD; return true; }
        inline void view(const Vector3f& eye, const Angle* tilt = 0) const {}
        inline void getCorners(Vector3f* corners) const {}
        inline bool hit(const Vector3f& point, Real* distance) const { *distance = 1.0f; return true; }
        inline std::pair<bool, Real> hit(const Vector3f& point) const { return std::pair<bool, Real>(true, 1.0f); }
        const char* getName() const;
        void setName(const char* name);
        void setParent(Node* parent = 0);
        template <typename T> T* as();
        void trace(const char* format, ...);
        FX_DEPRECATED void legacy();
        FX_DECLARE_IMPL(hidden)
        void _notifyMoved();
        static Node* find(const char* name);
        static unsigned int count();
        Real scale;
        bool visible;
        Vector3f offset;
        Listener* listener;
    protected:
        void internalUpdate();
    };

    class FX_EXPORT SceneNode : public Node
    {
    public:
        SceneNode();
        void attach(Thing* thing);
        void detach(Thing* thing);
        unsigned int numAttached() const;
        SceneNode* createChild(TransformSpace space = TS_LOCAL, const Vector3f& translate = Vector3f::ZERO);
    };

    class FX_EXPORT Deferred
    {
    public:
        void later();
    };

    enum RenderQueueGroup
    {
        RENDER_QUEUE_BACKGROUND = 0,
        RENDER_QUEUE_MAIN = 50,
        RENDER_QUEUE_OVERLAY = 100
    };
}
