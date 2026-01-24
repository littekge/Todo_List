#include "dynamic.h"

/* ---------- dynamicHorizontal ---------- */

dynamicHorizontal::dynamicHorizontal() {
    components = {};
}

ftxui::Component dynamicHorizontal::getRendered() {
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

dynamicVertical::dynamicVertical() {
    components = {};
}

ftxui::Component dynamicVertical::getRendered() {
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
