// Focus mode's crosshair (port/src/hooks.h, FocusActive): a small cross over the game while the
// focus button is held. Drawn in the menu's Dear ImGui frame; it takes no input.
#pragma once

namespace App::Ui {

/// Draws the crosshair in the middle of the window sideways, `y_fraction` of the way down (0 top,
/// 1 bottom; mh4u.ini focus_y). Sized by the font, so it follows the window's scale.
void DrawCrosshair(float y_fraction);

} // namespace App::Ui
