#pragma once
// Lightweight 1.45.3 replacement for the upstream config-utils API.
// Settings are saved as plain key/value entries on the headset.
#include <fstream>
#include <sstream>
#include <string>
#include <filesystem>
#include <cerrno>
#include "logger.hpp"

template<class T> struct TrickValue {
    T value;
    explicit TrickValue(T v) : value(v) {}
    T GetValue() const { return value; }
    void SetValue(T v) { value = v; }
};

struct TrickSaberConfig {
    TrickValue<bool> ModEnabled{true};
    TrickValue<bool> PerformTricksOnActualSabers{false};
    TrickValue<int> LeftSaberSpinButton{0}, LeftSaberThrowButton{0};
    TrickValue<bool> LeftSaberSpinClockwise{true};
    TrickValue<float> LeftSaberSpinSpeed{2000.0f}, LeftSaberSpinAnchorZOffset{-0.2f},
        LeftSaberThrowVelocityMultiplier{3.0f}, LeftSaberReturnDuration{0.2f};
    TrickValue<int> RightSaberSpinButton{0}, RightSaberThrowButton{0};
    TrickValue<bool> RightSaberSpinClockwise{true};
    TrickValue<float> RightSaberSpinSpeed{2000.0f}, RightSaberSpinAnchorZOffset{-0.2f},
        RightSaberThrowVelocityMultiplier{3.0f}, RightSaberReturnDuration{0.2f};

    static constexpr const char* Path =
        "/sdcard/ModData/com.beatgames.beatsaber/Configs/TriickSaber.json";

    template<class Info> void Init(const Info&) { Load(); }

    void Save() const {
        std::ofstream file(std::string(Path)+".tmp", std::ios::trunc);
        if (!file) { getLogger().error("[TS] Config open failed errno={}", errno); return; }
        file << std::boolalpha << "{";
        file << "\"Enable TriickSaber Mod\":" << ModEnabled.GetValue();
        file << ",\"Perform Tricks on Actual Sabers\":" << PerformTricksOnActualSabers.GetValue();
        file << ",\"Left Saber Spin Button\":" << LeftSaberSpinButton.GetValue();
        file << ",\"Left Saber Throw Button\":" << LeftSaberThrowButton.GetValue();
        file << ",\"Left Spin Clockwise\":" << LeftSaberSpinClockwise.GetValue();
        file << ",\"Left Spin Speed\":" << LeftSaberSpinSpeed.GetValue();
        file << ",\"Left Spin Anchor Z-Offset\":" << LeftSaberSpinAnchorZOffset.GetValue();
        file << ",\"Left Throw Velocity Multiplier\":" << LeftSaberThrowVelocityMultiplier.GetValue();
        file << ",\"Left Saber Return Duration (sec)\":" << LeftSaberReturnDuration.GetValue();
        file << ",\"Right Saber Spin Button\":" << RightSaberSpinButton.GetValue();
        file << ",\"Right Saber Throw Button\":" << RightSaberThrowButton.GetValue();
        file << ",\"Right Spin Clockwise\":" << RightSaberSpinClockwise.GetValue();
        file << ",\"Right Spin Speed\":" << RightSaberSpinSpeed.GetValue();
        file << ",\"Right Spin Anchor Z-Offset\":" << RightSaberSpinAnchorZOffset.GetValue();
        file << ",\"Right Throw Velocity Multiplier\":" << RightSaberThrowVelocityMultiplier.GetValue();
        file << ",\"Right Saber Return Duration (sec)\":" << RightSaberReturnDuration.GetValue();
        file << "}";
        file.close();
        if (!file || std::rename((std::string(Path)+".tmp").c_str(), Path)!=0) {
            getLogger().error("[TS] Config save failed errno={}", errno); return;
        }
        getLogger().info("[TS] JSON config saved");
    }
    void Load() {
        std::ifstream file(Path);
        if (!file) { getLogger().error("[TS] Config load failed errno={}", errno); return; }
        std::string json((std::istreambuf_iterator<char>(file)), {});
        auto read = [&](const char* key, auto& setting) {
            auto pos=json.find(std::string("\"")+key+"\"");
            if(pos==std::string::npos) return;
            pos=json.find(':',pos);
            if(pos==std::string::npos) return;
            std::istringstream input(json.substr(pos+1));
            decltype(setting.value) v{};
            if(input >> std::boolalpha >> v) setting.SetValue(v);
        };
        read("Enable TriickSaber Mod", ModEnabled);
        read("Perform Tricks on Actual Sabers", PerformTricksOnActualSabers);
        read("Left Saber Spin Button", LeftSaberSpinButton);
        read("Left Saber Throw Button", LeftSaberThrowButton);
        read("Left Spin Clockwise", LeftSaberSpinClockwise);
        read("Left Spin Speed", LeftSaberSpinSpeed);
        read("Left Spin Anchor Z-Offset", LeftSaberSpinAnchorZOffset);
        read("Left Throw Velocity Multiplier", LeftSaberThrowVelocityMultiplier);
        read("Left Saber Return Duration (sec)", LeftSaberReturnDuration);
        read("Right Saber Spin Button", RightSaberSpinButton);
        read("Right Saber Throw Button", RightSaberThrowButton);
        read("Right Spin Clockwise", RightSaberSpinClockwise);
        read("Right Spin Speed", RightSaberSpinSpeed);
        read("Right Spin Anchor Z-Offset", RightSaberSpinAnchorZOffset);
        read("Right Throw Velocity Multiplier", RightSaberThrowVelocityMultiplier);
        read("Right Saber Return Duration (sec)", RightSaberReturnDuration);
        getLogger().info("[TS] JSON loaded LS={} LT={} RS={} RT={}", LeftSaberSpinButton.GetValue(), LeftSaberThrowButton.GetValue(), RightSaberSpinButton.GetValue(), RightSaberThrowButton.GetValue());
        // Prevent corrupt or stale config files from indexing beyond UI choices.
        if (LeftSaberSpinButton.value < 0 || LeftSaberSpinButton.value > 4) LeftSaberSpinButton.value = 0;
        if (RightSaberSpinButton.value < 0 || RightSaberSpinButton.value > 4) RightSaberSpinButton.value = 0;
        if (LeftSaberThrowButton.value < 0 || LeftSaberThrowButton.value > 4) LeftSaberThrowButton.value = 0;
        if (RightSaberThrowButton.value < 0 || RightSaberThrowButton.value > 4) RightSaberThrowButton.value = 0;
    }
};

inline TrickSaberConfig& getTrickSaberConfig() {
    static TrickSaberConfig config;
    return config;
}
