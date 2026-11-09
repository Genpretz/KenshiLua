// Parser fixture in the shape of the MyGUI headers: export macro, member-injecting
// RTTI macro, delegate event fields, UString-like strings.
#pragma once

#define MG_EXPORT
#define MG_RTTI_DERIVED(Type) \
    public: \
        static const char* getClassTypeName() { return #Type; } \
        virtual const char* getTypeName() const { return getClassTypeName(); } \
    private:

namespace Mg
{
    namespace types
    {
        template <typename T>
        struct TPoint
        {
            T left, top;
            TPoint() : left(0), top(0) {}
            TPoint(T l, T t) : left(l), top(t) {}
        };
    }

    typedef types::TPoint<int> IntPoint;

    namespace delegates
    {
        template <typename P1>
        class CDelegate1
        {
        public:
            void clear();
        };
    }

    class MG_EXPORT UString
    {
    public:
        UString();
        UString(const char* text);
        const char* asUTF8_c_str() const;
    };

    class MG_EXPORT Widget
    {
        MG_RTTI_DERIVED(Widget)
    public:
        Widget();
        virtual ~Widget();
        void setVisible(bool value);
        bool getVisible() const;
        void setPosition(const IntPoint& point);
        void setPosition(int left, int top);
        IntPoint getPosition() const;
        void setCaption(const UString& caption);
        const UString& getCaption() const;
        Widget* getParent() const;
        delegates::CDelegate1<Widget*> eventMouseButtonClick;
    };

    class MG_EXPORT Button : public Widget
    {
        MG_RTTI_DERIVED(Button)
    public:
        Button();
        void setStateSelected(bool value);
        bool getStateSelected() const;
    };
}
