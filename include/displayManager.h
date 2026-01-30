#ifndef DISPLAY
#define DISPLAY

#include <Interface.h>
#include <dynamic.h>
#include <ftxui/screen/screen.hpp>
#include <ftxui/screen/color.hpp>
#include "ftxui/component/captured_mouse.hpp"  // for ftxui
#include "ftxui/component/component.hpp"  // for Button, Horizontal, Renderer
#include "ftxui/component/component_base.hpp"      // for ComponentBase
#include "ftxui/component/screen_interactive.hpp"  // for ScreenInteractive
#include "ftxui/dom/elements.hpp"  // for separator, gauge, text, Element, operator|, vbox, border

/*
1. base renderer rerenders each component
*/


//static class to manage the display of the program
class displayManager {
    private:
        //deleting constructors
        displayManager() = delete;
        displayManager(const displayManager&) = delete;
        displayManager& operator=(const displayManager&) = delete;

    public:
        //dynamic components
        static dynamicHorizontal displayComponents;

        //status text
        static std::string statusText_t;
        static ftxui::Color statusText_color;

        //command line interface
        CLI::Interface CLI;

        //initializes screen
        static ftxui::Component initialize();

        
};

#endif