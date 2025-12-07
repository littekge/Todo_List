#ifndef OBJECT
#define OBJECT
#include <string>
#include <vector>
#include <memory>
#include <unordered_map>
#include <ftxui/screen/screen.hpp>
#include <ftxui/screen/color.hpp>
#include "ftxui/component/captured_mouse.hpp"  // for ftxui
#include "ftxui/component/component.hpp"  // for Button, Horizontal, Renderer
#include "ftxui/component/component_base.hpp"      // for ComponentBase
#include "ftxui/component/screen_interactive.hpp"  // for ScreenInteractive
#include "ftxui/dom/elements.hpp"  // for separator, gauge, text, Element, operator|, vbox, border

namespace Todo {
    //base container
    class Container {
        public:
            std::string name;
            std::string description;

            Container();
            Container(std::string n, std::string d);
            
            virtual ftxui::Component display();
        protected:
            std::vector<std::unique_ptr<Container>> children;
    };

    class Task : public Container {
        int dueDate;
        int priority;

        ftxui::Component display() override;
    };
} 

#endif

/*
desired data structure:
everything is recursive, only need lowest level of implementation

Container
    Container
        Container
            Object

Container - generic container that can contain objects and other containers
a container should act like a folder???




*/