    #pragma once

#include "bsml/shared/macros.hpp"
#include "bsml/shared/BSML.hpp"
#include "bsml/shared/BSML/Components/Settings/SliderSetting.hpp"
#include "bsml/shared/BSML/Components/Settings/DropdownListSetting.hpp"
#include "bsml/shared/BSML/Components/Settings/ListSetting.hpp"
#include "bsml/shared/BSML/Components/Settings/StringSetting.hpp"
#include "bsml/shared/BSML/ViewControllers/HotReloadViewController.hpp"
#include "bsml/shared/BSML/Components/ClickableText.hpp"
#include "bsml/shared/BSML/Components/Settings/ToggleSetting.hpp"
#include "UnityEngine/UI/HorizontalLayoutGroup.hpp"
#include "HMUI/ViewController.hpp"
#include "custom-types/shared/coroutine.hpp"
#include "custom-types/shared/macros.hpp"
#include "bsml/shared/BSML/Components/TabSelector.hpp"
#include "HMUI/CurvedTextMeshPro.hpp"



#ifdef HotReload
DECLARE_CLASS_CUSTOM(GraphicsTweaks::UI, SettingsView, BSML::HotReloadViewController) {
#else
DECLARE_CLASS_CODEGEN(GraphicsTweaks::UI, SettingsView, HMUI::ViewController) {
#endif

    DECLARE_SIMPLE_DTOR();
    DECLARE_OVERRIDE_METHOD_MATCH(void, DidActivate, &HMUI::ViewController::DidActivate, bool firstActivation, bool addedToHeirarchy, bool screenSystemDisabling);

    DECLARE_INSTANCE_METHOD(void, PostParse);
    DECLARE_INSTANCE_METHOD(void, UpdateGraphicsSettings);

    DECLARE_INSTANCE_FIELD(ListW<float>, systemDisplayFrequenciesAvailableValues);
    DECLARE_INSTANCE_FIELD(ListW<StringW>, systemDisplayFrequenciesAvailableLabels);
    DECLARE_INSTANCE_FIELD(ListW<StringW>, wallQualityOptionsLabels);

    // UI Elements
    DECLARE_INSTANCE_FIELD(UnityW<BSML::IncrementSetting>, shockwaveParticlesCountElement);
    DECLARE_INSTANCE_FIELD(UnityW<BSML::IncrementSetting>, resolutionLevelElementGame);
    DECLARE_INSTANCE_FIELD(UnityW<BSML::IncrementSetting>, resolutionLevelElementMenu);
    DECLARE_INSTANCE_FIELD(UnityW<BSML::TabSelector>, perfTabSelector);
    DECLARE_INSTANCE_FIELD(UnityW<HMUI::CurvedTextMeshPro>, perfTabSelectorTitle);
    DECLARE_INSTANCE_FIELD(UnityW<BSML::ToggleSetting>, menuShockwavesElement);
    DECLARE_INSTANCE_FIELD(UnityW<BSML::ToggleSetting>, gameShockwavesElement);

    // Field values
    BSML_OPTIONS_LIST_OBJECT(foveationLevelOptions, "关闭", "低", "中", "高", "极高");
    BSML_OPTIONS_LIST_OBJECT(perfLevelOptions, "省电", "持续低", "持续高");
    BSML_OPTIONS_LIST_OBJECT(mirrorOptions, "关闭", "低", "中", "高");
    BSML_OPTIONS_LIST_OBJECT(antiAliasingOptions, "关闭", "2x", "4x");
    BSML_OPTIONS_LIST_OBJECT(bloomQualityOptions, "关闭", "开启");
    BSML_OPTIONS_LIST_OBJECT(smokeQualityOptions, "关闭", "低", "高");
    BSML_OPTIONS_LIST_OBJECT(booleanOptions, "关闭", "开启");
    BSML_OPTIONS_LIST_OBJECT(colorSpaceOptions, "未知", "非托管", "Rec.2020", "Rec.709", "Rift CV1", "Rift S", "Quest", "P3", "Adobe RGB" );

    // Fields
    DECLARE_BSML_PROPERTY(StringW, mirrorValue);
    DECLARE_BSML_PROPERTY(StringW, antiAliasingValue);
    DECLARE_BSML_PROPERTY(StringW, bloomQualityValue);
    DECLARE_BSML_PROPERTY(StringW, smokeQualityValue);
    DECLARE_BSML_PROPERTY(StringW, wallQualityValue);

    DECLARE_BSML_PROPERTY(float, shockwaveParticlesValue);
    DECLARE_BSML_PROPERTY(StringW, foveationLevelValueMenu);
    DECLARE_BSML_PROPERTY(StringW, foveationLevelValueGame);

    DECLARE_BSML_PROPERTY(float, resolutionLevelValueMenu);
    DECLARE_BSML_PROPERTY(float, resolutionLevelValueGame);

    DECLARE_BSML_PROPERTY(StringW, targetFPSValueMenu);
    DECLARE_BSML_PROPERTY(StringW, targetFPSValueGame);



    // Instant settings
    DECLARE_BSML_PROPERTY(bool, menuScreenDistortionValue);
    DECLARE_BSML_PROPERTY(bool, gameScreenDistortionValue);

    // Boolean settings
    DECLARE_BSML_PROPERTY(bool, burnMarksValue);
    DECLARE_BSML_PROPERTY(bool, FPSCounterValue);
    DECLARE_BSML_PROPERTY(bool, FPSCounterAdvancedValue);
    // DECLARE_BSML_PROPERTY(bool, dynamicResolutionValue);

    // Levels
    DECLARE_BSML_PROPERTY(StringW, gpuPerfLevelValue);
    DECLARE_BSML_PROPERTY(StringW, cpuPerfLevelValue);

    // Color space
    DECLARE_BSML_PROPERTY(StringW, colorSpaceValue);
};
