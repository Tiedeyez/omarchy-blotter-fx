#define WLR_USE_UNSTABLE

#include <hyprland/src/Compositor.hpp>
#include <hyprland/src/desktop/view/window/Window.hpp>
#include <hyprland/src/desktop/view/window/WindowPresentation.hpp>
#include <hyprland/src/desktop/state/WindowState.hpp>
#include <hyprland/src/render/Renderer.hpp>
#include <hyprland/src/event/EventBus.hpp>

#include <algorithm>

#include "GridDeco.hpp"
#include "globals.hpp"

static std::vector<CHyprSignalListener> g_listeners;

APICALL EXPORT std::string PLUGIN_API_VERSION() {
    return HYPRLAND_API_VERSION;
}

static void onNewWindow(PHLWINDOW w) {
    if (std::ranges::any_of(w->presentation().decorations(), [](const auto& d) { return d->getDisplayName() == "BlotterGrid"; }))
        return;
    auto deco = makeShared<CGridDeco>(w);
    g_pGlobalState->decos.emplace_back(deco);
    deco->m_self = deco;
    HyprlandAPI::addWindowDecoration(PHANDLE, w, std::move(deco));
}

static void damageAll() {
    for (auto& d : g_pGlobalState->decos)
        if (const auto D = d.lock())
            D->damageEntire();
}

APICALL EXPORT PLUGIN_DESCRIPTION_INFO PLUGIN_INIT(HANDLE handle) {
    PHANDLE = handle;

    if (std::string(__hyprland_api_get_hash()) != std::string(__hyprland_api_get_client_hash())) {
        HyprlandAPI::addNotification(PHANDLE, "[blotter-fx] built for a different Hyprland; rebuild it (omarchy plugin disable then enable tiedeyez.blotterfx)",
                                     CHyprColor{1.0, 0.2, 0.2, 1.0}, 8000);
        throw std::runtime_error("[blotter-fx] version mismatch");
    }

    g_pGlobalState = makeUnique<SGlobalState>();
    auto& c        = g_pGlobalState->config;
    c.grid  = makeShared<Config::Values::CBoolValue>("plugin:blotterfx:grid", "Draw the torn-off blotter grid inside windows", true);
    c.pitch = makeShared<Config::Values::CIntValue>("plugin:blotterfx:pitch", "Grid square size in logical px (stretched per window to whole squares)", 64);
    c.ink   = makeShared<Config::Values::CColorValue>("plugin:blotterfx:ink", "Grid line colour; shows only where the window is darker", 0xff1f143c);
    for (const auto& v : std::initializer_list<SP<Config::Values::IValue>>{c.grid, c.pitch, c.ink})
        HyprlandAPI::addConfigValueV2(PHANDLE, v);

    auto& bus = Event::bus()->m_events;
    g_listeners.push_back(bus.window.open.listen([](PHLWINDOW w) { onNewWindow(w); }));
    g_listeners.push_back(bus.config.reloaded.listen([] { damageAll(); }));

    for (auto& w : Desktop::windowState()->windows()) {
        if (w->isHidden() || !validMapped(w))
            continue;
        onNewWindow(w);
    }

    HyprlandAPI::reloadConfig();

    return {"blotter-fx", "Torn-off blotter grid inside every window.", "Tiedeyez", "1.0.0"};
}

APICALL EXPORT void PLUGIN_EXIT() {
    g_listeners.clear();
    g_pHyprRenderer->context().m_pass.removeAllOfType("CBlotterGridPassElement");
    // g_pGlobalState stays alive: Hyprland removes our decorations after this returns.
}
