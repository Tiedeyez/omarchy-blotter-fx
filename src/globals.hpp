#pragma once

#include <hyprland/src/plugins/PluginAPI.hpp>
#include <hyprland/src/config/values/types/BoolValue.hpp>
#include <hyprland/src/config/values/types/IntValue.hpp>
#include <hyprland/src/config/values/types/ColorValue.hpp>

#include <vector>

inline HANDLE PHANDLE = nullptr;

class CGridDeco;

struct SGlobalState {
    std::vector<WP<CGridDeco>> decos;

    struct {
        SP<Config::Values::CBoolValue>  grid;      // draw the perforation grid
        SP<Config::Values::CIntValue>   pitch;     // target square size, logical px
        SP<Config::Values::CColorValue> ink;       // line colour; only shows where the window is darker
    } config;
};

inline UP<SGlobalState> g_pGlobalState;
