#pragma once

#define WLR_USE_UNSTABLE

#include <hyprland/src/render/decorations/IHyprWindowDecoration.hpp>
#include <hyprland/src/render/pass/PassElement.hpp>
#include <hyprland/src/render/WindowRenderPresentation.hpp>
#include <hyprland/src/render/Texture.hpp>

#include "globals.hpp"

// Each window is a scrap torn from a sheet of blotter: a grid of dashed
// perforations, whole squares only. The square size is stretched a little per
// window so the grid starts and ends exactly on the window's edges. Drawn with
// a MAX blend, so the faint violet lines only show where the window is darker
// than them (terminal and app backgrounds); text and images stay untouched.
class CGridDeco : public IHyprWindowDecoration {
  public:
    CGridDeco(PHLWINDOW);
    virtual ~CGridDeco() = default;

    virtual SDecorationPositioningInfo getPositioningInfo() override;
    virtual void                       onPositioningReply(const SDecorationPositioningReply& reply) override;
    virtual void                       draw(Render::CRenderContext& ctx, PHLMONITOR, const float& a, const Render::SWindowRenderPresentation& presentation) override;
    virtual eDecorationType            getDecorationType() override;
    virtual void                       updateWindow(PHLWINDOW) override;
    virtual void                       damageEntire() override;
    virtual eDecorationLayer           getDecorationLayer() override;
    virtual uint64_t                   getDecorationFlags() override;
    virtual std::string                getDisplayName() override;

    PHLWINDOW                          getOwner();
    void                               renderPass(Render::CRenderContext& ctx, PHLMONITOR, float a, const Render::SWindowRenderPresentation& presentation);

    WP<CGridDeco>                      m_self;

  private:
    PHLWINDOWREF         m_window;
    SP<Render::ITexture> m_tile;
    struct {
        int      w = 0, h = 0;
        uint64_t ink = 0;
    } m_tileKey;

    bool shouldShow(PHLWINDOW w);
    void ensureTile(int w, int h, uint64_t ink);
};

class CGridPassElement : public IPassElement {
  public:
    struct SData {
        WP<CGridDeco>                     deco;
        float                             a = 1.F;
        Render::SWindowRenderPresentation presentation;
    };

    CGridPassElement(const SData& d) : m_data(d) {}
    virtual ~CGridPassElement() = default;

    virtual std::vector<UP<IPassElement>> draw(Render::CRenderContext& ctx) override;
    virtual bool                          needsLiveBlur(Render::CRenderContext&) override { return false; }
    virtual bool                          needsPrecomputeBlur(Render::CRenderContext&) override { return false; }
    virtual const char*                   passName() override { return "CBlotterGridPassElement"; }
    virtual ePassElementType              type() override { return EK_CUSTOM; }

  private:
    SData m_data;
};
