#include "displayManager.h"

dynamicHorizontal displayManager::displayComponents;


ftxui::Component displayManager::initialize() {

    //adding initial display text
    auto initialText = ftxui::Renderer([] {return ftxui::text("Welcome to your TODO list");}) | ftxui::border;
    displayComponents.components.push_back(initialText);
    
    
    auto displayContainer = displayComponents.render();

    //adding error text
    ftxui::Color statusText_color = ftxui::Color::White;
    std::string statusText_t = "test text";
    auto statusText = ftxui::Renderer([&statusText_t, &statusText_color] {return ftxui::paragraph(statusText_t) | color(statusText_color);}) | ftxui::border | ftxui::flex;
    
    auto statusContainer = ftxui::Container::Horizontal({statusText});

    auto baseComponents = ftxui::Container::Vertical({displayContainer, statusContainer});
    return baseComponents;
}