#include "dynamic.h"

/* ---------- dynamicHorizontal ---------- */

dynamicHorizontal::dynamicHorizontal() = default;

ftxui::Component dynamicHorizontal::render() {
    container = ftxui::Container::Horizontal({});
    auto render = ftxui::Renderer(container, [this] {
        container->DetachAllChildren();
        for (const auto& child : components) {
            container->Add(child);
        }
        return container->Render();
    });
    return render;
}


/* ---------- dynamicVertical ---------- */

dynamicVertical::dynamicVertical() = default;

ftxui::Component dynamicVertical::render() {
    container = ftxui::Container::Vertical({});
    auto render = ftxui::Renderer(container, [this] {
        container->DetachAllChildren();
        for (const auto& child : components) {
            container->Add(child);
        }
        return container->Render();
    });
    return render;
}

/* ---------- dynamicComponent ---------- */

dynamicComponent::dynamicComponent() = default;

dynamicComponent::dynamicComponent(ftxui::Component c) {
    component = c;
}

ftxui::Component dynamicComponent::render() {
    auto render = ftxui::Renderer(component, [this]{
        return component->Render();
    });
    return render;
}