#include "settings/controller.hpp"
#include "bsml/shared/BSML.hpp"
#include "settings/config.hpp"
#include "logger.hpp"
#include "UnityEngine/UI/LayoutElement.hpp"
#include "TMPro/TextAlignmentOptions.hpp"

std::vector<std::string_view> TrickSaber::UI::RightControllerButtonChoices = {
    "None",
    "A",
    "B",
    "Right Trigger",
    "Right Grip"
};

std::vector<std::string_view> TrickSaber::UI::LeftControllerButtonChoices = {
    "None",
    "X",
    "Y",
    "Left Trigger",
    "Left Grip"
};


namespace TrickSaber::UI {
    static void CreateSectionHeading(UnityEngine::Transform* parent, const char* title) {
        auto* heading = BSML::Lite::CreateText(parent, title);
        heading->set_alignment(TMPro::TextAlignmentOptions::Center);
        auto* object = heading->get_gameObject();
        auto* layout = object->GetComponent<UnityEngine::UI::LayoutElement*>();
        if (!layout) layout = object->AddComponent<UnityEngine::UI::LayoutElement*>();
        layout->set_minHeight(12.0f);
        layout->set_preferredHeight(12.0f);
        layout->set_flexibleHeight(0.0f);
    }

    static int ButtonIndex(StringW value, const std::vector<std::string_view>& choices) {
        std::string selected = static_cast<std::string>(value);
        for (size_t i = 0; i < choices.size(); ++i) {
            if (selected == choices[i]) {
                getLogger().info("[TS] Settings button '{}' index={}", selected, i);
                return static_cast<int>(i);
            }
        }
        getLogger().error("[TS] Unrecognized button '{}'", selected);
        return -1;
    }

    void SettingsViewControllerDidActivate(
        HMUI::ViewController* self,
        bool firstActivation,
        bool addedToHierarchy,
        bool screenSystemEnabling
    ) {
        if (!firstActivation) {
            return;
        }

        if (!self->get_gameObject()->GetComponent<HMUI::Touchable*>()) {
            self->get_gameObject()->AddComponent<HMUI::Touchable*>();
        }

        UnityEngine::GameObject* container = BSML::Lite::CreateScrollableSettingsContainer(self->get_transform());
        UnityEngine::Transform* parent = container->get_transform();

        BSML::Lite::CreateToggle(parent, "Enable TriickSaber",
         getTrickSaberConfig().ModEnabled.GetValue(), [](bool value){
            getTrickSaberConfig().ModEnabled.SetValue(value); getTrickSaberConfig().Save();
        });


        // Right Saber Settings:
        CreateSectionHeading(parent, "Right Saber Controls");

        BSML::Lite::CreateDropdown(parent, "Spin Button",
            RightControllerButtonChoices[getTrickSaberConfig().RightSaberSpinButton.GetValue()],
            RightControllerButtonChoices,
            [](StringW value) {
                int selectedIndex = ButtonIndex(value, RightControllerButtonChoices);
                if (selectedIndex < 0) return;
                getTrickSaberConfig().RightSaberSpinButton.SetValue(selectedIndex); getTrickSaberConfig().Save();
            }
        );

        BSML::Lite::CreateToggle(parent, "Spin Clockwise",
         getTrickSaberConfig().RightSaberSpinClockwise.GetValue(), [](bool value){
            getTrickSaberConfig().RightSaberSpinClockwise.SetValue(value); getTrickSaberConfig().Save();
        });

        BSML::Lite::CreateIncrementSetting(parent, "Spin Speed", 1, 50.0f,
            getTrickSaberConfig().RightSaberSpinSpeed.GetValue(),
            100.0f, 10000.0f,
            [](float value){
                getTrickSaberConfig().RightSaberSpinSpeed.SetValue(value); getTrickSaberConfig().Save();
        });

        BSML::Lite::CreateIncrementSetting(parent, "Spin Anchor Z-Offset", 2, 0.05f,
            getTrickSaberConfig().RightSaberSpinAnchorZOffset.GetValue(),
            -1.0f, 1.0f,
            [](float value){
                getTrickSaberConfig().RightSaberSpinAnchorZOffset.SetValue(value); getTrickSaberConfig().Save();
        });

        BSML::Lite::CreateIncrementSetting(parent, "Throw Velocity Multiplier", 1, 0.1f,
            getTrickSaberConfig().RightSaberThrowVelocityMultiplier.GetValue(),
            0.5f, 5.0f,
            [](float value){
                getTrickSaberConfig().RightSaberThrowVelocityMultiplier.SetValue(value); getTrickSaberConfig().Save();
        });

        BSML::Lite::CreateIncrementSetting(parent, "Saber Return Duration", 2, 0.02f,
            getTrickSaberConfig().RightSaberReturnDuration.GetValue(),
            0.02f, 1.5f,
            [](float value){
                if (value < 0.01f) value = 0.02f;
                getTrickSaberConfig().RightSaberReturnDuration.SetValue(value); getTrickSaberConfig().Save();
        });

        BSML::Lite::CreateDropdown(parent, "Throw Button",
            RightControllerButtonChoices[getTrickSaberConfig().RightSaberThrowButton.GetValue()],
            RightControllerButtonChoices,
            [](StringW value) {
                int selectedIndex = ButtonIndex(value, RightControllerButtonChoices);
                if (selectedIndex < 0) return;
                getTrickSaberConfig().RightSaberThrowButton.SetValue(selectedIndex); getTrickSaberConfig().Save();
            }
        );


        // Left Saber Settings:
        CreateSectionHeading(parent, "Left Saber Controls");

        BSML::Lite::CreateDropdown(parent, "Spin Button",
            LeftControllerButtonChoices[getTrickSaberConfig().LeftSaberSpinButton.GetValue()],
            LeftControllerButtonChoices,
            [](StringW value) {
                int selectedIndex = ButtonIndex(value, LeftControllerButtonChoices);
                if (selectedIndex < 0) return;
                getTrickSaberConfig().LeftSaberSpinButton.SetValue(selectedIndex); getTrickSaberConfig().Save();
            }
        );

        BSML::Lite::CreateToggle(parent, "Spin Clockwise",
         getTrickSaberConfig().LeftSaberSpinClockwise.GetValue(), [](bool value){
            getTrickSaberConfig().LeftSaberSpinClockwise.SetValue(value); getTrickSaberConfig().Save();
        });
        
        BSML::Lite::CreateIncrementSetting(parent, "Spin Speed", 1, 50.0f,
            getTrickSaberConfig().LeftSaberSpinSpeed.GetValue(),
            100.0f, 10000.0f,
            [](float value){
                getTrickSaberConfig().LeftSaberSpinSpeed.SetValue(value); getTrickSaberConfig().Save();
        });

        BSML::Lite::CreateIncrementSetting(parent, "Spin Anchor Z-Offset", 2, 0.05f,
            getTrickSaberConfig().LeftSaberSpinAnchorZOffset.GetValue(),
            -1.0f, 1.0f,
            [](float value){
                getTrickSaberConfig().LeftSaberSpinAnchorZOffset.SetValue(value); getTrickSaberConfig().Save();
        });

        BSML::Lite::CreateIncrementSetting(parent, "Throw Velocity Mult.", 1, 0.1f,
            getTrickSaberConfig().LeftSaberThrowVelocityMultiplier.GetValue(),
            0.5f, 5.0f,
            [](float value){
                getTrickSaberConfig().LeftSaberThrowVelocityMultiplier.SetValue(value); getTrickSaberConfig().Save();
        });

        BSML::Lite::CreateDropdown(parent, "Throw Button",
            LeftControllerButtonChoices[getTrickSaberConfig().LeftSaberThrowButton.GetValue()],
            LeftControllerButtonChoices,
            [](StringW value) {
                int selectedIndex = ButtonIndex(value, LeftControllerButtonChoices);
                if (selectedIndex < 0) return;
                getTrickSaberConfig().LeftSaberThrowButton.SetValue(selectedIndex); getTrickSaberConfig().Save();
            }
        );

        BSML::Lite::CreateIncrementSetting(parent, "Saber Return Duration", 2, 0.02f,
            getTrickSaberConfig().LeftSaberReturnDuration.GetValue(),
            0.02f, 1.5f,
            [](float value){
                if (value < 0.01f) value = 0.02f;
                getTrickSaberConfig().LeftSaberReturnDuration.SetValue(value); getTrickSaberConfig().Save();
        });

        getLogger().info("[TS] [Settings] UI Created");
    }
}