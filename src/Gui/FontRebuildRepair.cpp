#include "pch.h"
#include "Gui/FontRebuildRepair.h"
#include "Logger.h"

#include <MyGUI_EditBox.h>
#include <MyGUI_EditText.h>
#include <MyGUI_Enumerator.h>
#include <MyGUI_Gui.h>
#include <MyGUI_IFont.h>
#include <MyGUI_ISubWidgetText.h>
#include <MyGUI_TextBox.h>
#include <MyGUI_Widget.h>
#include <exception>
#include <string>

namespace
{
	// MyGUI has no public way to list a widget's skin children, to reach the text an
	// EditBox draws, or to read the font and texture a text holds. An explicit template
	// instantiation is allowed to name a non-public member, so each tag below yields a
	// pointer to one such member.
	template <typename Tag, typename Tag::type Member>
	struct MemberAccess
	{
		friend typename Tag::type memberOf(Tag) { return Member; }
	};

	struct WidgetChildren
	{
		typedef MyGUI::VectorWidgetPtr MyGUI::Widget::*type;
		friend type memberOf(WidgetChildren);
	};
	template struct MemberAccess<WidgetChildren, &MyGUI::Widget::mWidgetChild>;

	struct WidgetSkinChildren
	{
		typedef MyGUI::VectorWidgetPtr MyGUI::Widget::*type;
		friend type memberOf(WidgetSkinChildren);
	};
	template struct MemberAccess<WidgetSkinChildren, &MyGUI::Widget::mWidgetChildSkin>;

	struct EditBoxClientText
	{
		typedef MyGUI::ISubWidgetText* MyGUI::EditBox::*type;
		friend type memberOf(EditBoxClientText);
	};
	template struct MemberAccess<EditBoxClientText, &MyGUI::EditBox::mClientText>;

	struct EditTextFont
	{
		typedef MyGUI::IFont* MyGUI::EditText::*type;
		friend type memberOf(EditTextFont);
	};
	template struct MemberAccess<EditTextFont, &MyGUI::EditText::mFont>;

	struct EditTextTexture
	{
		typedef MyGUI::ITexture* MyGUI::EditText::*type;
		friend type memberOf(EditTextTexture);
	};
	template struct MemberAccess<EditTextTexture, &MyGUI::EditText::mTexture>;

	// KenshiLib 0.5.0 ships a MyGUI_EditText.h that declares a member, mCurrentAlphaNative,
	// which MyGUI::EditText in the game's MyGUIEngine_x64.dll does not have. That header
	// places mFont and mTexture 8 bytes too high and makes the class 0x180 bytes.
	static_assert(sizeof(MyGUI::EditText) == 0x178, "MyGUI::EditText size does not match the game");

	// The font a text draws with, or nullptr when it has none.
	MyGUI::IFont* fontOf(MyGUI::EditText* text)
	{
		// EditText::getFontName returns the name stored in its font. If that is not the
		// name of the object read here, the header's layout is not the layout of the
		// game's DLL, and the pointer must not be used.
		MyGUI::IFont* font = text->*memberOf(EditTextFont());
		if (!font || &text->getFontName() != &font->getResourceName())
			return nullptr;
		return font;
	}

	// True when the text holds a texture other than the current texture of its font.
	// fontName then receives the name to set again.
	bool hasStaleFontTexture(MyGUI::ISubWidgetText* subWidgetText, std::string& fontName)
	{
		MyGUI::EditText* text = subWidgetText ? subWidgetText->castType<MyGUI::EditText>(false) : nullptr;
		if (!text)
			return false;

		MyGUI::IFont* font = fontOf(text);
		if (!font || text->*memberOf(EditTextTexture()) == font->getTextureFont())
			return false;

		fontName = font->getResourceName();
		return true;
	}

	MyGUI::ISubWidgetText* clientTextOf(MyGUI::EditBox* editBox)
	{
		return editBox->*memberOf(EditBoxClientText());
	}

	void collectWidgets(MyGUI::Widget* widget, MyGUI::VectorWidgetPtr& widgets)
	{
		widgets.push_back(widget);

		const MyGUI::VectorWidgetPtr& skinChildren = widget->*memberOf(WidgetSkinChildren());
		for (size_t i = 0; i < skinChildren.size(); ++i)
			collectWidgets(skinChildren[i], widgets);

		const MyGUI::VectorWidgetPtr& children = widget->*memberOf(WidgetChildren());
		for (size_t i = 0; i < children.size(); ++i)
			collectWidgets(children[i], widgets);
	}

	// Every widget, skin children included. Collected before anything is changed, so
	// that nothing a font change triggers can invalidate a list while it is walked.
	MyGUI::VectorWidgetPtr allWidgets()
	{
		MyGUI::VectorWidgetPtr widgets;
		MyGUI::Gui* gui = MyGUI::Gui::getInstancePtr();
		if (!gui)
			return widgets;

		MyGUI::EnumeratorWidgetPtr enumerator = gui->getEnumerator();
		while (enumerator.next())
			collectWidgets(enumerator.current(), widgets);
		return widgets;
	}

	size_t refreshWidget(MyGUI::Widget* widget)
	{
		size_t refreshed = 0;
		std::string fontName;

		// An EditBox draws through the text of its client widget and re-measures its
		// view when the font is set on the EditBox itself.
		MyGUI::EditBox* editBox = widget->castType<MyGUI::EditBox>(false);
		if (editBox && hasStaleFontTexture(clientTextOf(editBox), fontName))
		{
			editBox->setFontName(fontName);
			++refreshed;
		}

		MyGUI::ISubWidgetText* text = widget->getSubWidgetText();
		if (hasStaleFontTexture(text, fontName))
		{
			MyGUI::TextBox* textBox = editBox ? nullptr : widget->castType<MyGUI::TextBox>(false);
			if (textBox)
				textBox->setFontName(fontName);
			else
				text->setFontName(fontName);
			++refreshed;
		}

		return refreshed;
	}
}

namespace KenshiLua
{
	namespace GuiHelpers
	{
		size_t refreshStaleFontTextures()
		{
			size_t refreshed = 0;
			try
			{
				const MyGUI::VectorWidgetPtr widgets = allWidgets();
				for (size_t i = 0; i < widgets.size(); ++i)
					refreshed += refreshWidget(widgets[i]);
			}
			catch (const std::exception& e)
			{
				logToFileErrorf("Font texture refresh failed: %s", e.what());
			}

			if (refreshed > 0)
				logToFileDebugf("Font rebuild: re-applied the font on %u text widget(s) left on a destroyed texture", (unsigned)refreshed);

			return refreshed;
		}
	} // namespace GuiHelpers
} // namespace KenshiLua
