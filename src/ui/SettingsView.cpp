#include "UI/SettingsView.hpp"
#include "assets.hpp"
#include "logging.hpp"
#include "GlobalNamespace/OVRPlugin.hpp"
#include "bsml/shared/BSML.hpp"
#include "bsml/shared/BSML/Components/Backgroundable.hpp"
#include "UnityEngine/Resources.hpp"
#include "UnityEngine/Color.hpp"
#include "sombrero/shared/FastColor.hpp"
#include "GlobalNamespace/OVRPlugin.hpp"
#include "GlobalNamespace/ConditionalActivation.hpp"
#include "GlobalNamespace/ShockwaveEffect.hpp"
#include "GlobalNamespace/MenuShockwave.hpp"
#include "bsml/shared/BSML/MainThreadScheduler.hpp"
#include "GlobalNamespace/OVRPlugin.hpp"
#include "Unity/XR/Oculus/NativeMethods.hpp"
#include "GraphicsTweaksConfig.hpp"
#include "main.hpp"
#include "FPSCounter.hpp"
#include "bsml/shared/BSML/SharedCoroutineStarter.hpp"
#include "bsml/shared/BSML-Lite/Creation/Text.hpp"
#include "TMPro/TextMeshProUGUI.hpp"
#include "UI/Formatters.hpp"
#include "GlobalNamespace/OVRManager.hpp"
#include "PlatformDetector.hpp"

DEFINE_TYPE(GraphicsTweaks::UI, SettingsView);

using namespace UnityEngine;
using namespace GlobalNamespace;
using namespace GraphicsTweaks;

const bool instantlySave = true;

UnityEngine::Sprite* GetBGSprite(std::string str)
{
    return UnityEngine::Resources::FindObjectsOfTypeAll<UnityEngine::Sprite*>()->First([str](UnityEngine::Sprite* x) {
        return x->get_name() == str;
    });
}

void GraphicsTweaks::UI::SettingsView::DidActivate(bool firstActivation, bool addedToHeirarchy, bool screenSystemDisabling)
{
    if (!firstActivation)
        return;

    // Create lists
    systemDisplayFrequenciesAvailableValues = ListW<float>::New();
    systemDisplayFrequenciesAvailableLabels = ListW<StringW>::New();

    if (!predefinedRefreshRates.empty()) {
        for (const auto refreshRate : predefinedRefreshRates) {
            systemDisplayFrequenciesAvailableValues->Add(refreshRate);
            systemDisplayFrequenciesAvailableLabels->Add(fmt::format("{}", refreshRate));
        }
    } else {
        auto frequencies = GlobalNamespace::OVRPlugin::get_systemDisplayFrequenciesAvailable();
        for (const auto refreshRate : frequencies) {
            systemDisplayFrequenciesAvailableValues->Add(refreshRate);
            systemDisplayFrequenciesAvailableLabels->Add(fmt::format("{}", refreshRate));
        }
    }

    wallQualityOptionsLabels = ListW<StringW>::New();
    if (!isQuest1) {
        wallQualityOptionsLabels->Add("透明");
        wallQualityOptionsLabels->Add("纹理");
        wallQualityOptionsLabels->Add("扭曲");
    } else {
        wallQualityOptionsLabels->Add("透明");
        wallQualityOptionsLabels->Add("纹理");
    }

    BSML::parse_and_construct(Assets::SettingsView_bsml, this->get_transform(), this);

    #ifdef HotReload
        fileWatcher->checkInterval = 0.5f;
        fileWatcher->filePath = "/sdcard/bsml/GraphicsTweaks/SettingsView.bsml";
    #endif
};

void GraphicsTweaks::UI::SettingsView::PostParse() {
    DEBUG("SettingsView PostParse");

    auto txt = BSML::Lite::CreateText(this, "<br><color=#D1ACFF>灵感来源：Anytweaks（已废弃）by Kaitlyn", {0, 0}, {50, 10});
    auto trans = txt->get_transform();
    trans->set_position({0, 0.01f, 2.5});
    trans->set_rotation(UnityEngine::Quaternion::Euler(90, 0, 0));
    txt->set_overflowMode(TMPro::TextOverflowModes::Overflow);
    txt->set_enableWordWrapping(false);
    txt->set_richText(true);

    
    // Remove skew from all backgroundable elements
    auto getBgSprite = GetBGSprite("RoundRect10BorderFade");
    auto backgroundables = GetComponentsInChildren<BSML::Backgroundable*>();
    for (auto & backgroundable : backgroundables) {
        auto imageView = backgroundable->GetComponent<HMUI::ImageView*>();
        if (!imageView || !imageView->get_color0().Equals(UnityEngine::Color::get_white()) || imageView->get_sprite()->get_name() != "RoundRect10") {
            continue;
        }
        imageView->____skew = 0.0f;
        imageView->set_overrideSprite(nullptr);
        imageView->set_sprite(getBgSprite);
        imageView->set_color(UnityEngine::Color(0.8f, 0.67f, 1.0f, 0.4f));
    }

    if (shockwaveParticlesCountElement) shockwaveParticlesCountElement->formatter = &GraphicsTweaks::Formatters::FormatIncrementAsIntegers;
    if (resolutionLevelElementGame) resolutionLevelElementGame->formatter = &GraphicsTweaks::Formatters::FormatTextureResolution;
    if (resolutionLevelElementMenu) resolutionLevelElementMenu->formatter = &GraphicsTweaks::Formatters::FormatTextureResolution;
    
    // Refresh all values to run formatters
    Formatters::FormatSetting(shockwaveParticlesCountElement);
    Formatters::FormatSetting(resolutionLevelElementGame);
    Formatters::FormatSetting(resolutionLevelElementMenu);

    // Quest 1 handles the resolution change badly so we hide the split ui
    if (isQuest1) {
        // Quest 1 does not support the things
        shockwaveParticlesCountElement->get_gameObject()->SetActive(false);
        if (menuShockwavesElement) menuShockwavesElement->get_gameObject()->SetActive(false);
        if (gameShockwavesElement) gameShockwavesElement->get_gameObject()->SetActive(false);
        
        // perfTabSelector->TabSelected(perfTabSelector->textSegmentedControl, 1); // Select the second tab
        // perfTabSelector->get_gameObject()->SetActive(false); // Hide the tab selector
        // perfTabSelectorTitle->set_text("<color=#ffffff>Settings");
    }
    
}

void GraphicsTweaks::UI::SettingsView::UpdateGraphicsSettings() {

    
}

// shockwaveParticlesValue
float GraphicsTweaks::UI::SettingsView::get_shockwaveParticlesValue() {
   return getGraphicsTweaksConfig().NumShockwaves.GetValue();
}
void GraphicsTweaks::UI::SettingsView::set_shockwaveParticlesValue(float value) {
    getGraphicsTweaksConfig().NumShockwaves.SetValue(value, instantlySave);
}

// foveationLevelValueMenu
StringW GraphicsTweaks::UI::SettingsView::get_foveationLevelValueMenu() {
    auto value = getGraphicsTweaksConfig().MenuFoveatedRenderingLevel.GetValue();
    switch(value) {
        case 0:
            return "关闭";
        case 1:
            return "低";
        case 2:
            return "中";
        case 3:
            return "高";
        case 4:
            return "极高";
    }
    return "关闭";
}
void GraphicsTweaks::UI::SettingsView::set_foveationLevelValueMenu(StringW value) {
    if(value == "关闭") {
        getGraphicsTweaksConfig().MenuFoveatedRenderingLevel.SetValue(0, instantlySave);
    } else if(value == "低") {
        getGraphicsTweaksConfig().MenuFoveatedRenderingLevel.SetValue(1, instantlySave);
    } else if(value == "中") {
        getGraphicsTweaksConfig().MenuFoveatedRenderingLevel.SetValue(2, instantlySave);
    } else if(value == "高") {
        getGraphicsTweaksConfig().MenuFoveatedRenderingLevel.SetValue(3, instantlySave);
    } else if(value == "极高") {
        getGraphicsTweaksConfig().MenuFoveatedRenderingLevel.SetValue(4, instantlySave);
    }
    GraphicsTweaks::VRRenderingParamsSetup::Reload();
}

// foveationLevelValueGame
StringW GraphicsTweaks::UI::SettingsView::get_foveationLevelValueGame() {
    auto value = getGraphicsTweaksConfig().InGameFoveatedRenderingLevel.GetValue();
    switch(value) {
        case 0:
            return "关闭";
        case 1:
            return "低";
        case 2:
            return "中";
        case 3:
            return "高";
        case 4:
            return "极高";
    }
    return "关闭";
}
void GraphicsTweaks::UI::SettingsView::set_foveationLevelValueGame(StringW value) {
    if(value == "关闭") {
        getGraphicsTweaksConfig().InGameFoveatedRenderingLevel.SetValue(0, instantlySave);
    } else if(value == "低") {
        getGraphicsTweaksConfig().InGameFoveatedRenderingLevel.SetValue(1, instantlySave);
    } else if(value == "中") {
        getGraphicsTweaksConfig().InGameFoveatedRenderingLevel.SetValue(2, instantlySave);
    } else if(value == "高") {
        getGraphicsTweaksConfig().InGameFoveatedRenderingLevel.SetValue(3, instantlySave);
    } else if(value == "极高") {
        getGraphicsTweaksConfig().InGameFoveatedRenderingLevel.SetValue(4, instantlySave);
    }
    GraphicsTweaks::VRRenderingParamsSetup::Reload();
}

// mirrorValue
StringW GraphicsTweaks::UI::SettingsView::get_mirrorValue() {
    if (getGraphicsTweaksConfig().Mirror.GetValue() == 0) {
        return "关闭";
    } else if (getGraphicsTweaksConfig().Mirror.GetValue() == 1) {
        return "低";
    } else if (getGraphicsTweaksConfig().Mirror.GetValue() == 2) {
        return "中";
    } else if (getGraphicsTweaksConfig().Mirror.GetValue() == 3) {
        return "高";
    }
    return "关闭";
}
void GraphicsTweaks::UI::SettingsView::set_mirrorValue(StringW value) {
    auto numberValue = 0;
    
    if (value == "关闭") {
        numberValue = 0;
    } else if (value == "低") {
        numberValue = 1;
    } else if (value == "中") {
        numberValue = 2;
    } else if (value == "高") {
        numberValue = 3;
    }
    getGraphicsTweaksConfig().Mirror.SetValue(numberValue, false);

    GraphicsTweaks::PerformancePreset::ApplySettings();
    GraphicsTweaks::VRRenderingParamsSetup::Reload();
}

// antiAliasingValue
StringW GraphicsTweaks::UI::SettingsView::get_antiAliasingValue() {
    if (getGraphicsTweaksConfig().AntiAliasing.GetValue() == 0) {
        return "关闭";
    } else if (getGraphicsTweaksConfig().AntiAliasing.GetValue() == 1) {
        return "2x";
    } else if (getGraphicsTweaksConfig().AntiAliasing.GetValue() == 2) {
        return "4x";
    } else if (getGraphicsTweaksConfig().AntiAliasing.GetValue() == 4) {
        return "8x";
    }
    return "关闭";
}
void GraphicsTweaks::UI::SettingsView::set_antiAliasingValue(StringW value) {
    int intValue = 0;
    if(value == "关闭") {
        intValue = 0;
    } else if(value == "2x") {
        intValue = 1;
    } else if(value == "4x") {
        intValue = 2;
    }
    getGraphicsTweaksConfig().AntiAliasing.SetValue(intValue, instantlySave);
    // Apply to set anti-aliasing
    GraphicsTweaks::VRRenderingParamsSetup::Reload();
}

// bloomQualityValue
StringW GraphicsTweaks::UI::SettingsView::get_bloomQualityValue() {
    if (getGraphicsTweaksConfig().Bloom.GetValue() == false) {
        return "关闭";
    } else if (getGraphicsTweaksConfig().BloomQuality.GetValue() == 1) {
        return "开启";
    } else if (getGraphicsTweaksConfig().BloomQuality.GetValue() >= 2) {
        return "开启";
    }
    return "关闭";
}
void GraphicsTweaks::UI::SettingsView::set_bloomQualityValue(StringW value) {
    if(value == "关闭") {
        getGraphicsTweaksConfig().Bloom.SetValue(false, instantlySave);
        getGraphicsTweaksConfig().BloomQuality.SetValue(0, instantlySave);
    } else if(value == "开启") {
        getGraphicsTweaksConfig().Bloom.SetValue(true, instantlySave);
        getGraphicsTweaksConfig().BloomQuality.SetValue(1, instantlySave);
    }

    GraphicsTweaks::PerformancePreset::ApplySettings();
    GraphicsTweaks::VRRenderingParamsSetup::Reload();

    auto conditionalActivations = UnityEngine::Resources::FindObjectsOfTypeAll<GlobalNamespace::ConditionalActivation*>();
    for (auto & conditionalActivation : conditionalActivations) {
        conditionalActivation->Awake();
    }
}

// smokeQualityValue
StringW GraphicsTweaks::UI::SettingsView::get_smokeQualityValue() {
    if (getGraphicsTweaksConfig().SmokeQuality.GetValue() == 0) {
        return "关闭";
    } else if (getGraphicsTweaksConfig().SmokeQuality.GetValue() == 1) {
        return "低";
    } else if (getGraphicsTweaksConfig().SmokeQuality.GetValue() == 2) {
        return "高";
    }
    return "关闭";
}
void GraphicsTweaks::UI::SettingsView::set_smokeQualityValue(StringW value) {
    if(value == "关闭") {
        getGraphicsTweaksConfig().SmokeQuality.SetValue(0, instantlySave);
    } else if(value == "低") {
        getGraphicsTweaksConfig().SmokeQuality.SetValue(1, instantlySave);
    } else if(value == "高") {
        getGraphicsTweaksConfig().SmokeQuality.SetValue(2, instantlySave);
    }

    GraphicsTweaks::PerformancePreset::ApplySettings();
    GraphicsTweaks::VRRenderingParamsSetup::Reload();
    
    auto conditionalActivations = UnityEngine::Resources::FindObjectsOfTypeAll<GlobalNamespace::ConditionalActivation*>();
    for (auto & conditionalActivation : conditionalActivations) {
        conditionalActivation->Awake();
    }
}

// wallQualityValue
StringW GraphicsTweaks::UI::SettingsView::get_wallQualityValue() {
    if (getGraphicsTweaksConfig().WallQuality.GetValue() == 0) {
        return "透明";
    } else if (getGraphicsTweaksConfig().WallQuality.GetValue() == 1) {
        return "纹理";
    } else if (getGraphicsTweaksConfig().WallQuality.GetValue() == 2) {
        return "扭曲";
    }
    return "透明";
}
void GraphicsTweaks::UI::SettingsView::set_wallQualityValue(StringW value) {
    if(value == "透明") {
        getGraphicsTweaksConfig().WallQuality.SetValue(0, instantlySave);
    } else if(value == "纹理") {
        getGraphicsTweaksConfig().WallQuality.SetValue(1, instantlySave);
    } else if(value == "扭曲") {
        getGraphicsTweaksConfig().WallQuality.SetValue(2, instantlySave);
    }

    GraphicsTweaks::PerformancePreset::ApplySettings();
    GraphicsTweaks::VRRenderingParamsSetup::Reload();
}


// resolutionLevelValueMenu
float GraphicsTweaks::UI::SettingsView::get_resolutionLevelValueMenu() {
    return getGraphicsTweaksConfig().MenuResolution.GetValue();
}

void GraphicsTweaks::UI::SettingsView::set_resolutionLevelValueMenu(float value) {
    getGraphicsTweaksConfig().MenuResolution.SetValue(value, instantlySave);
    GraphicsTweaks::VRRenderingParamsSetup::Reload();
}

// resolutionLevelValueGame
float GraphicsTweaks::UI::SettingsView::get_resolutionLevelValueGame() {
    return getGraphicsTweaksConfig().GameResolution.GetValue();
}
void GraphicsTweaks::UI::SettingsView::set_resolutionLevelValueGame(float value) {
    getGraphicsTweaksConfig().GameResolution.SetValue(value, instantlySave);
    GraphicsTweaks::VRRenderingParamsSetup::Reload();
}

// targetFPSValueMenu
StringW GraphicsTweaks::UI::SettingsView::get_targetFPSValueMenu() {
    auto value = getGraphicsTweaksConfig().MenuRefreshRate.GetValue();
    
    auto index = this->systemDisplayFrequenciesAvailableValues->IndexOf(value);
    if (index >= 0) {
        return this->systemDisplayFrequenciesAvailableLabels->get_Item(index);
    } else {
        return "未知";
    }
}
void GraphicsTweaks::UI::SettingsView::set_targetFPSValueMenu(StringW value) {
    
    auto index = this->systemDisplayFrequenciesAvailableLabels->IndexOf(value);

    if (index >= 0) {
        DEBUG("Setting refresh rate to {}", value);
        auto item = this->systemDisplayFrequenciesAvailableValues->get_Item(index);
        getGraphicsTweaksConfig().MenuRefreshRate.SetValue(item, instantlySave);
        GraphicsTweaks::VRRenderingParamsSetup::Reload();
    }
}

// targetFPSValueGame
StringW GraphicsTweaks::UI::SettingsView::get_targetFPSValueGame() {
    auto value = getGraphicsTweaksConfig().GameRefreshRate.GetValue();
    
    auto index = this->systemDisplayFrequenciesAvailableValues->IndexOf(value);
    if (index >= 0) {
        return this->systemDisplayFrequenciesAvailableLabels->get_Item(index);
    } else {
        return "未知";
    }
}
void GraphicsTweaks::UI::SettingsView::set_targetFPSValueGame(StringW value) {
    auto index = this->systemDisplayFrequenciesAvailableLabels->IndexOf(value);

    if (index >= 0) {
        auto item = this->systemDisplayFrequenciesAvailableValues->get_Item(index);
        getGraphicsTweaksConfig().GameRefreshRate.SetValue(item, instantlySave);
        GraphicsTweaks::VRRenderingParamsSetup::Reload();
    }
}

// menuScreenDistortionValue
bool GraphicsTweaks::UI::SettingsView::get_menuScreenDistortionValue() {
    return getGraphicsTweaksConfig().MenuShockwaves.GetValue();
}
void GraphicsTweaks::UI::SettingsView::set_menuScreenDistortionValue(bool value) {
    getGraphicsTweaksConfig().MenuShockwaves.SetValue(value, instantlySave);

    // Apply to disable anti-aliasing
    GraphicsTweaks::PerformancePreset::ApplySettings();
    GraphicsTweaks::VRRenderingParamsSetup::Reload();
}

// bool GraphicsTweaks::UI::SettingsView::get_dynamicResolutionValue() {
//     return getGraphicsTweaksConfig().DynamicResolution.GetValue();
// }
// void GraphicsTweaks::UI::SettingsView::set_dynamicResolutionValue(bool value) {
//     getGraphicsTweaksConfig().DynamicResolution.SetValue(value, instantlySave);
//     OVRManager::get_instance()->enableDynamicResolution = value;
// }

// gameScreenDistortionValue
bool GraphicsTweaks::UI::SettingsView::get_gameScreenDistortionValue() {
    return getGraphicsTweaksConfig().GameShockwaves.GetValue();
}
void GraphicsTweaks::UI::SettingsView::set_gameScreenDistortionValue(bool value) {
    getGraphicsTweaksConfig().GameShockwaves.SetValue(value, instantlySave);

    // Apply to disable anti-aliasing
    GraphicsTweaks::VRRenderingParamsSetup::Reload();
}

// burnMarksValue
bool GraphicsTweaks::UI::SettingsView::get_burnMarksValue() {
    return getGraphicsTweaksConfig().Burnmarks.GetValue();
}
void GraphicsTweaks::UI::SettingsView::set_burnMarksValue(bool value) {
    getGraphicsTweaksConfig().Burnmarks.SetValue(value, instantlySave);
    GraphicsTweaks::PerformancePreset::ApplySettings();
    GraphicsTweaks::VRRenderingParamsSetup::Reload();
}

StringW GraphicsTweaks::UI::SettingsView::get_gpuPerfLevelValue() {
    if (getGraphicsTweaksConfig().GpuPerfLevel.GetValue() == 0) {
        return "省电";
    } else if (getGraphicsTweaksConfig().GpuPerfLevel.GetValue() == 1) {
        return "持续低";
    } else if (getGraphicsTweaksConfig().GpuPerfLevel.GetValue() == 2) {
        return "持续高";
    }
    return "持续高";
}
void GraphicsTweaks::UI::SettingsView::set_gpuPerfLevelValue(StringW value) {
    if(value == "省电") {
        getGraphicsTweaksConfig().GpuPerfLevel.SetValue(0, instantlySave);
    } else if(value == "持续低") {
        getGraphicsTweaksConfig().GpuPerfLevel.SetValue(1, instantlySave);
    } else if(value == "持续高") {
        getGraphicsTweaksConfig().GpuPerfLevel.SetValue(2, instantlySave);
    }
    GraphicsTweaks::VRRenderingParamsSetup::Reload();
}

// cpuPerfLevelValue
StringW GraphicsTweaks::UI::SettingsView::get_cpuPerfLevelValue() {
    if (getGraphicsTweaksConfig().CpuPerfLevel.GetValue() == 0) {
        return "省电";
    } else if (getGraphicsTweaksConfig().CpuPerfLevel.GetValue() == 1) {
        return "持续低";
    } else if (getGraphicsTweaksConfig().CpuPerfLevel.GetValue() == 2) {
        return "持续高";
    }
    return "持续高";
}
void GraphicsTweaks::UI::SettingsView::set_cpuPerfLevelValue(StringW value) {
    if(value == "省电") {
        getGraphicsTweaksConfig().CpuPerfLevel.SetValue(0, instantlySave);
    } else if(value == "持续低") {
        getGraphicsTweaksConfig().CpuPerfLevel.SetValue(1, instantlySave);
    } else if(value == "持续高") {
        getGraphicsTweaksConfig().CpuPerfLevel.SetValue(2, instantlySave);
    }
    GraphicsTweaks::VRRenderingParamsSetup::Reload();
}

// FPSCounterValue
bool GraphicsTweaks::UI::SettingsView::get_FPSCounterValue() {
    DEBUG("Getting FPS Counter {}", getGraphicsTweaksConfig().FpsCounter.GetValue());
    return getGraphicsTweaksConfig().FpsCounter.GetValue();
}
void GraphicsTweaks::UI::SettingsView::set_FPSCounterValue(bool value) {
    DEBUG("Setting FPS Counter {}", value);
    getGraphicsTweaksConfig().FpsCounter.SetValue(value, instantlySave);
}

// FPSCounterAdvancedValue
bool GraphicsTweaks::UI::SettingsView::get_FPSCounterAdvancedValue() {
    DEBUG("Getting Advanced FPS Counter {}", getGraphicsTweaksConfig().FpsCounterAdvanced.GetValue());
    return getGraphicsTweaksConfig().FpsCounterAdvanced.GetValue();
}

void GraphicsTweaks::UI::SettingsView::set_FPSCounterAdvancedValue(bool value) {
    DEBUG("Setting Advanced FPS Counter {}", value);
    getGraphicsTweaksConfig().FpsCounterAdvanced.SetValue(value, instantlySave);
    
    // Load the FPS counter if it's not loaded 
    if (value && !FPSCounter::counter) {
        BSML::SharedCoroutineStarter::get_instance()->StartCoroutine(custom_types::Helpers::CoroutineHelper::New(FPSCounter::LoadBund()));
    }

    // If the counter is not loaded, it will set the active state when it's loaded, otherwise set it now
    if (FPSCounter::counter) {
        FPSCounter::counter->SetActive(value);
    }
}

// colorSpaceValue
StringW GraphicsTweaks::UI::SettingsView::get_colorSpaceValue() {
    auto value = getGraphicsTweaksConfig().ColorSpace.GetValue();
    switch(value) {
        case 0:
            return "未知";
        case 1:
            return "非托管";
        case 2:
            return "Rec.2020";
        case 3:
            return "Rec.709";
        case 4:
            return "Rift CV1";
        case 5:
            return "Rift S";
        case 6:
            return "Quest";
        case 7:
            return "P3";
        case 8:
            return "Adobe RGB";
    }
    return "未知";
}

void GraphicsTweaks::UI::SettingsView::set_colorSpaceValue(StringW value) {
    int intValue = 0;
    if(value == "未知") {
        intValue = 0;
    } else if(value == "非托管") {
        intValue = 1;
    } else if(value == "Rec.2020") {
        intValue = 2;
    } else if(value == "Rec.709") {
        intValue = 3;
    } else if(value == "Rift CV1") {
        intValue = 4;
    } else if(value == "Rift S") {
        intValue = 5;
    } else if(value == "Quest") {
        intValue = 6;
    } else if(value == "P3") {
        intValue = 7;
    } else if(value == "Adobe RGB") {
        intValue = 8;
    }
    
    getGraphicsTweaksConfig().ColorSpace.SetValue(intValue, instantlySave);
    GraphicsTweaks::VRRenderingParamsSetup::Reload();
}
