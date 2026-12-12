#include "GridDeco.hpp"

#include <hyprland/src/Compositor.hpp>
#include <hyprland/src/desktop/view/window/Window.hpp>
#include <hyprland/src/desktop/view/window/WindowPresentation.hpp>
#include <hyprland/src/managers/fullscreen/FullscreenController.hpp>
#include <hyprland/src/render/OpenGL.hpp>
#include <hyprland/src/render/Renderer.hpp>
#include <hyprland/src/render/Context.hpp>
#include <hyprland/src/render/pass/TexPassElement.hpp>
#include <hyprland/src/output/Monitor.hpp>

#include <GLES3/gl32.h>
#include <cairo/cairo.h>
#include <algorithm>
#include <cmath>

CGridDeco::CGridDeco(PHLWINDOW w) : IHyprWindowDecoration(w), m_window(w) {}

SDecorationPositioningInfo CGridDeco::getPositioningInfo() {
    // Absolute and non-solid: draws inside the window, reserves nothing.
    SDecorationPositioningInfo info;
    info.policy   = DECORATION_POSITION_ABSOLUTE;
    info.reserved = false;
    return info;
}

void CGridDeco::onPositioningReply(const SDecorationPositioningReply&) {}

std::string CGridDeco::getDisplayName() {
    return "BlotterGrid";
}

eDecorationType CGridDeco::getDecorationType() {
    return DECORATION_CUSTOM;
}

eDecorationLayer CGridDeco::getDecorationLayer() {
    // over the window's surface; the border is added first, so it covers our edge lines
    return DECORATION_LAYER_OVER;
}

uint64_t CGridDeco::getDecorationFlags() {
    return DECORATION_NON_SOLID;
}

PHLWINDOW CGridDeco::getOwner() {
    return m_window.lock();
}

void CGridDeco::updateWindow(PHLWINDOW) {
    damageEntire();
}

void CGridDeco::damageEntire() {
    const auto W = m_window.lock();
    if (!W || !validMapped(W))
        return;
    g_pHyprRenderer->damageBox(W->getWindowMainSurfaceBox());
}

bool CGridDeco::shouldShow(PHLWINDOW w) {
    if (!g_pGlobalState->config.grid->value())
        return false;
    if (Fullscreen::controller()->getFullscreenModes(w).internal == Fullscreen::FSMODE_FULLSCREEN)
        return false;
    return true;
}

void CGridDeco::draw(Render::CRenderContext& ctx, PHLMONITOR, const float& a, const Render::SWindowRenderPresentation& presentation) {
    const auto W = m_window.lock();
    if (!W || !validMapped(W) || !shouldShow(W))
        return;
    g_pHyprRenderer->addPassElement(ctx, makeUnique<CGridPassElement>(CGridPassElement::SData{m_self, a, presentation}));
}

// One cell of the grid: a dashed line down its left edge and along its top
// edge (8 on, 5 off, like the wallpaper's perforations). Tiled with REPEAT, so
// the whole window is one draw.
void CGridDeco::ensureTile(int w, int h, uint64_t ink) {
    if (m_tile && m_tileKey.w == w && m_tileKey.h == h && m_tileKey.ink == ink)
        return;
    m_tileKey = {w, h, ink};

    const CHyprColor C{ink};
    auto*            surface = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, w, h);
    auto*            cr      = cairo_create(surface);
    cairo_set_antialias(cr, CAIRO_ANTIALIAS_GOOD);
    cairo_set_source_rgba(cr, C.r, C.g, C.b, 1.0);
    const double LW = std::max(1.0, std::round(w / 48.0));
    cairo_set_line_width(cr, LW);
    const double dash[] = {8.0 * w / 64.0, 5.0 * w / 64.0};
    cairo_set_dash(cr, dash, 2, 0);
    cairo_move_to(cr, LW / 2.0, 0);
    cairo_line_to(cr, LW / 2.0, h);
    cairo_stroke(cr);
    const double dashY[] = {8.0 * h / 64.0, 5.0 * h / 64.0};
    cairo_set_dash(cr, dashY, 2, 0);
    cairo_move_to(cr, 0, LW / 2.0);
    cairo_line_to(cr, w, LW / 2.0);
    cairo_stroke(cr);
    cairo_surface_flush(surface);

    m_tile = g_pHyprRenderer->createTexture(surface);

    cairo_destroy(cr);
    cairo_surface_destroy(surface);
}

void CGridDeco::renderPass(Render::CRenderContext& ctx, PHLMONITOR mon, float a, const Render::SWindowRenderPresentation& presentation) {
    const auto W = m_window.lock();
    if (!W || !mon || !validMapped(W) || !shouldShow(W))
        return;

    CBox box = W->getWindowMainSurfaceBox();
    box.translate(presentation.workspaceOffset + presentation.floatingOffset);
    box.translate(-mon->m_position).scale(mon->m_scale).round();
    if (box.w < 8 || box.h < 8)
        return;

    // whole squares only: as many ~pitch cells as fit, stretched to fill exactly
    const double PITCH = std::max<double>(16.0, g_pGlobalState->config.pitch->value()) * mon->m_scale;
    const int    NX    = std::max(1, (int)std::lround(box.w / PITCH));
    const int    NY    = std::max(1, (int)std::lround(box.h / PITCH));
    const int    TW    = std::max(4, (int)std::lround(box.w / NX));
    const int    TH    = std::max(4, (int)std::lround(box.h / NY));

    ensureTile(TW, TH, g_pGlobalState->config.ink->value());
    if (!m_tile || m_tile->m_texID == 0)
        return;

    Render::GL::CHyprOpenGLImpl::STextureRenderData data;
    data.a                           = a;
    data.allowDim                    = false;
    data.allowCustomUV               = true;
    data.wrapX                       = WRAP_REPEAT;
    data.wrapY                       = WRAP_REPEAT;
    data.primarySurfaceUVTopLeft     = {0.0, 0.0};
    data.primarySurfaceUVBottomRight = {(double)NX, (double)NY};

    // lighten only: each channel becomes max(window, line)
    glBlendEquation(GL_MAX);
    Render::GL::g_pHyprOpenGL->renderTexture(ctx, m_tile, box, data);
    glBlendEquation(GL_FUNC_ADD);
}

std::vector<UP<IPassElement>> CGridPassElement::draw(Render::CRenderContext& ctx) {
    if (const auto D = m_data.deco.lock())
        D->renderPass(ctx, ctx.m_data.pMonitor.lock(), m_data.a, m_data.presentation);
    return {};
}
