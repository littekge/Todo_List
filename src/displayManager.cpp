#include "displayManager.h"

dynamicHorizontal displayManager::displayComponents;
std::string displayManager::statusText_t;
ftxui::Color displayManager::statusText_color;


ftxui::Component displayManager::initialize() {

    //adding initial display text
    auto initialText = ftxui::Renderer([] {return ftxui::text("Welcome to your TODO list");}) | ftxui::flex | ftxui::border;
    displayComponents.components.push_back(initialText);
    
    auto displayContainer = displayComponents.render() | ftxui::flex;

    //adding error text
    statusText_color = ftxui::Color::White;
    statusText_t = "test text";
    auto statusText = ftxui::Renderer([] {return ftxui::paragraph(statusText_t) | color(statusText_color);}) | ftxui::border | ftxui::flex;
    
    auto statusContainer = ftxui::Container::Horizontal({statusText}) | ftxui::flex;

    auto baseComponents = ftxui::Container::Vertical({displayContainer, statusContainer});
    return baseComponents;
}