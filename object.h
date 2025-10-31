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


class object {
    protected:
        std::unordered_map<std::string, std::string> data;
    public:
        std::string name;
        std::string description;
        std::vector<std::unique_ptr<object>> children;

        ftxui::Component dispObj();

        template <class Archive> void serialize(Archive & ar, const unsigned int version) {
            ar & name;
            ar & description;
            ar & data;
            ar & children;
        }
};

#endif


/*
desired data structure:
everything is recursive, only need lowest level of implementation

object
    object
        object
            task

object - generic container
    list - has vector of tasks



*/