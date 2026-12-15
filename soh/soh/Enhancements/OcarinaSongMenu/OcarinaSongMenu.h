#pragma once

#include <ship/window/gui/GuiWindow.h>

// Ocarina song menu, opened/closed with D-Pad down while the ocarina is in use.
// Overrides Draw() to NOT draw the default window frame (same pattern as InputViewer).
class OcarinaSongMenuWindow final : public Ship::GuiWindow {
  public:
    using GuiWindow::GuiWindow;

    void Draw() override;
    void InitElement() override{};
    void DrawElement() override;
    void UpdateElement() override{};
};
