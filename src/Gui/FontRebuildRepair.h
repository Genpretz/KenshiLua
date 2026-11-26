#pragma once
#include <cstddef>

namespace KenshiLua
{
	namespace GuiHelpers
	{
		// Repair for ForgottenGUI::changeFontSize. That function re-creates the texture
		// of every font, then walks the widgets and sets each font again, but only on
		// regular children, window captions and tab buttons. Text in any other skin
		// child, such as the column header buttons of a MultiListBox, keeps a pointer to
		// a destroyed texture and reads freed memory the next time it is drawn.
		//
		// Run after changeFontSize: walks every widget, skin children included, and sets
		// the font again where the texture a text sub widget holds is no longer its
		// font's texture. The font name is not changed, so text the game's own walk
		// reached is left as the game set it. Returns the number of texts it changed.
		size_t refreshStaleFontTextures();
	} // namespace GuiHelpers
} // namespace KenshiLua
