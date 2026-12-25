#include "main.hpp"

#include "beatsaber-hook/shared/utils/hooking.hpp"
#include "bsml/shared/BSML.hpp"
#include "bsml/shared/BSML-Lite.hpp"
#include "config-utils/shared/config-utils.hpp"

#include "GlobalNamespace/SaberBurnMarkArea.hpp"
#include "GlobalNamespace/SaberBurnMarkSparkles.hpp"
#include "HMUI/ViewController.hpp"
#include "UnityEngine/Transform.hpp"
#include "UnityEngine/UI/VerticalLayoutGroup.hpp"

DECLARE_CONFIG(BurnConfig) {
    CONFIG_VALUE(Enabled, bool, "Floor burn marks", true);
};

// SaberBurnMarkArea::LateUpdate is present in the Quest bindings, but Unity
// does not appear to dispatch it on this build. Use the already-running
// SaberBurnMarkSparkles LateUpdate as a per-frame driver instead.
static GlobalNamespace::SaberBurnMarkArea* burnArea = nullptr;
static bool areaStartLogged = false;
static bool manualUpdateLogged = false;
static bool sparklesStartLogged = false;
static bool sparklesUpdateLogged = false;
static uint32_t sparklesFrameCount = 0;
static uint32_t manualUpdateCount = 0;

MAKE_HOOK_MATCH(BurnArea_Start, &GlobalNamespace::SaberBurnMarkArea::Start,
                void, GlobalNamespace::SaberBurnMarkArea* self) {
    BurnArea_Start(self);

    // Keep the initialized component only after the game's Start completed,
    // because Start creates the render textures, camera and line renderers.
    burnArea = self;
    if (!areaStartLogged) {
        areaStartLogged = true;
        PaperLogger.info("[BurnMarks] SaberBurnMarkArea initialized; manual frame driver ready");
    }
}

MAKE_HOOK_MATCH(BurnArea_OnDestroy, &GlobalNamespace::SaberBurnMarkArea::OnDestroy,
                void, GlobalNamespace::SaberBurnMarkArea* self) {
    if (burnArea == self) {
        burnArea = nullptr;
        PaperLogger.info("[BurnMarks] SaberBurnMarkArea destroyed; manual driver cleared");
    }
    BurnArea_OnDestroy(self);
}

MAKE_HOOK_MATCH(BurnSparkles_Start, &GlobalNamespace::SaberBurnMarkSparkles::Start,
                void, GlobalNamespace::SaberBurnMarkSparkles* self) {
    if (!sparklesStartLogged) {
        sparklesStartLogged = true;
        PaperLogger.info("[BurnMarks] SaberBurnMarkSparkles::Start reached");
    }
    BurnSparkles_Start(self);
}

MAKE_HOOK_MATCH(BurnSparkles_LateUpdate, &GlobalNamespace::SaberBurnMarkSparkles::LateUpdate,
                void, GlobalNamespace::SaberBurnMarkSparkles* self) {
    BurnSparkles_LateUpdate(self);

    ++sparklesFrameCount;

    if (!sparklesUpdateLogged) {
        sparklesUpdateLogged = true;
        PaperLogger.info("[BurnMarks] SaberBurnMarkSparkles::LateUpdate running; enabled={}",
                         getBurnConfig().Enabled.GetValue());
    }

    if (getBurnConfig().Enabled.GetValue() && burnArea) {
        // Invoke the game's own drawing routine once per frame. This routine
        // reads the real saber positions and updates the game's render textures.
        burnArea->LateUpdate();
        ++manualUpdateCount;

        if (!manualUpdateLogged) {
            manualUpdateLogged = true;
            PaperLogger.info("[BurnMarks] Manually invoked SaberBurnMarkArea::LateUpdate");
        }
    }

    // Periodic counters distinguish a one-time call from a stable per-frame loop.
    if (sparklesFrameCount % 300 == 0) {
        PaperLogger.info("[BurnMarks] Frame report: sparkleFrames={}, manualAreaCalls={}, areaPresent={}, enabled={}",
                         sparklesFrameCount, manualUpdateCount, burnArea != nullptr,
                         getBurnConfig().Enabled.GetValue());
    }
}

static void DidActivate(HMUI::ViewController* self, bool firstActivation, bool, bool) {
    if (!firstActivation) return;

    auto layout = BSML::Lite::CreateVerticalLayoutGroup(self->get_transform());
    BSML::Lite::CreateToggle(
        layout->get_transform(),
        "Floor burn marks",
        getBurnConfig().Enabled.GetValue(),
        [](bool value) {
            getBurnConfig().Enabled.SetValue(value);
            PaperLogger.info("[BurnMarks] Floor burn marks enabled={}", value);
        }
    );
}

void InstallBurnMarks(modloader::ModInfo const& info) {
    getBurnConfig().Init(info);
    PaperLogger.info("[BurnMarks] Initializing; enabled={}", getBurnConfig().Enabled.GetValue());
    BSML::Init();
    BSML::Register::RegisterSettingsMenu("Burn Marks", DidActivate, false);
    INSTALL_HOOK(PaperLogger, BurnArea_Start);
    INSTALL_HOOK(PaperLogger, BurnArea_OnDestroy);
    INSTALL_HOOK(PaperLogger, BurnSparkles_Start);
    INSTALL_HOOK(PaperLogger, BurnSparkles_LateUpdate);
}
