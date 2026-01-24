#ifndef DYNAMIC
#define DYNAMIC

#include <ftxui/screen/screen.hpp>
#include <ftxui/screen/color.hpp>
#include "ftxui/component/captured_mouse.hpp"  // for ftxui
#include "ftxui/component/component.hpp"  // for Button, Horizontal, Renderer
#include "ftxui/component/component_base.hpp"      // for ComponentBase
#include "ftxui/component/screen_interactive.hpp"  // for ScreenInteractive
#include "ftxui/dom/elements.hpp"  // for separator, gauge, text, Element, operator|, vbox, border

struct dynamicHorizontal {
    ftxui::Components components;
    ftxui::Component container;
    dynamicHorizontal();
    ftxui::Component getRendered();
};

struct dynamicVertical {
    ftxui::Components components;
    ftxui::Component container;
    dynamicVertical();
    ftxui::Component getRendered();
};

#endif