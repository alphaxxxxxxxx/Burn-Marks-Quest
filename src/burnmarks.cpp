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

static bool areaStartLogged = false;
static bool areaUpdateLogged = false;
static bool sparklesStartLogged = false;
static bool sparklesUpdateLogged = false;

MAKE_HOOK_MATCH(BurnArea_Start, &GlobalNamespace::SaberBurnMarkArea::Start,
                void, GlobalNamespace::SaberBurnMarkArea* self) {
    if (!areaStartLogged) {
        areaStartLogged = true;
        PaperLogger.info("[BurnMarks] SaberBurnMarkArea::Start reached");
    }
    BurnArea_Start(self);
}

MAKE_HOOK_MATCH(BurnArea_LateUpdate, &GlobalNamespace::SaberBurnMarkArea::LateUpdate,
                void, GlobalNamespace::SaberBurnMarkArea* self) {
    if (!areaUpdateLogged) {
        areaUpdateLogged = true;
        PaperLogger.info("[BurnMarks] SaberBurnMarkArea::LateUpdate reached; enabled={}",
                         getBurnConfig().Enabled.GetValue());
    }
    if (getBurnConfig().Enabled.GetValue()) BurnArea_LateUpdate(self);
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
    if (!sparklesUpdateLogged) {
        sparklesUpdateLogged = true;
        PaperLogger.info("[BurnMarks] SaberBurnMarkSparkles::LateUpdate reached; enabled={}",
                         getBurnConfig().Enabled.GetValue());
    }
    if (getBurnConfig().Enabled.GetValue()) BurnSparkles_LateUpdate(self);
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
    INSTALL_HOOK(PaperLogger, BurnArea_LateUpdate);
    INSTALL_HOOK(PaperLogger, BurnSparkles_Start);
    INSTALL_HOOK(PaperLogger, BurnSparkles_LateUpdate);
}