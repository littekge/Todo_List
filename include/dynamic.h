#ifndef DYNAMIC
#define DYNAMIC

#include <ftxui/screen/screen.hpp>
#include <ftxui/screen/color.hpp>
#include "ftxui/component/captured_mouse.hpp"  // for ftxui
#include "ftxui/component/component.hpp"  // for Button, Horizontal, Renderer
#include "ftxui/component/component_base.hpp"      // for ComponentBase
#include "ftxui/component/screen_interactive.hpp"  // for ScreenInteractive
#include "ftxui/dom/elements.hpp"  // for separator, gauge, text, Element, operator|, vbox, border

class dynamicHorizontal {
    private:
        ftxui::Component container;
    public:
        ftxui::Components components;
        dynamicHorizontal();
        ftxui::Component render();
};

class dynamicVertical {
    private:
        ftxui::Component container;
    public:
        ftxui::Components components;
        dynamicVertical();
        ftxui::Component render();
};

struct dynamicComponent {
    ftxui::Component component;
    dynamicComponent();
    dynamicComponent(ftxui::Component c);
    ftxui::Component render();
};

#endif