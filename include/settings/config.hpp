#pragma once
// Lightweight 1.45.3 replacement for the upstream config-utils API.
// Settings are saved as plain key/value entries on the headset.
#include <fstream>
#include <sstream>
#include <string>
#include <filesystem>

template<class T> struct TrickValue {
    T value;
    explicit TrickValue(T v) : value(v) {}
    T GetValue() const { return value; }
    void SetValue(T v) { value = v; }
};

struct TrickSaberConfig {
    TrickValue<bool> ModEnabled{true};
    TrickValue<int> LeftSaberSpinButton{0}, LeftSaberThrowButton{0};
    TrickValue<bool> LeftSaberSpinClockwise{true};
    TrickValue<float> LeftSaberSpinSpeed{2000.0f}, LeftSaberSpinAnchorZOffset{-0.2f},
        LeftSaberThrowVelocityMultiplier{3.0f}, LeftSaberReturnDuration{0.2f};
    TrickValue<int> RightSaberSpinButton{0}, RightSaberThrowButton{0};
    TrickValue<bool> RightSaberSpinClockwise{true};
    TrickValue<float> RightSaberSpinSpeed{2000.0f}, RightSaberSpinAnchorZOffset{-0.2f},
        RightSaberThrowVelocityMultiplier{3.0f}, RightSaberReturnDuration{0.2f};

    static constexpr const char* Path =
        "/sdcard/ModData/com.beatgames.beatsaber/Configs/TriickSaber.cfg";

    template<class Info> void Init(const Info&) { Load(); }

    void Save() const {
        try {
            std::filesystem::create_directories(
                "/sdcard/ModData/com.beatgames.beatsaber/Configs");
            std::ofstream file(Path, std::ios::trunc);
            if (!file) return;
#define WRITE_VALUE(name) file << #name << "=" << name.GetValue() << "\n";
            WRITE_VALUE(ModEnabled)
            WRITE_VALUE(LeftSaberSpinButton)
            WRITE_VALUE(LeftSaberThrowButton)
            WRITE_VALUE(LeftSaberSpinClockwise)
            WRITE_VALUE(LeftSaberSpinSpeed)
            WRITE_VALUE(LeftSaberSpinAnchorZOffset)
            WRITE_VALUE(LeftSaberThrowVelocityMultiplier)
            WRITE_VALUE(LeftSaberReturnDuration)
            WRITE_VALUE(RightSaberSpinButton)
            WRITE_VALUE(RightSaberThrowButton)
            WRITE_VALUE(RightSaberSpinClockwise)
            WRITE_VALUE(RightSaberSpinSpeed)
            WRITE_VALUE(RightSaberSpinAnchorZOffset)
            WRITE_VALUE(RightSaberThrowVelocityMultiplier)
            WRITE_VALUE(RightSaberReturnDuration)
#undef WRITE_VALUE
        } catch (...) { /* Storage unavailable: retain settings in memory. */ }
    }

    void Load() {
        std::ifstream file(Path);
        if (!file) return;
        std::string line;
        while (std::getline(file, line)) {
            const auto split = line.find('=');
            if (split == std::string::npos) continue;
            const auto key = line.substr(0, split);
            std::istringstream input(line.substr(split + 1));
#define READ_VALUE(name) if (key == #name) { decltype(name.value) v{}; if (input >> v) name.SetValue(v); continue; }
            READ_VALUE(ModEnabled)
            READ_VALUE(LeftSaberSpinButton)
            READ_VALUE(LeftSaberThrowButton)
            READ_VALUE(LeftSaberSpinClockwise)
            READ_VALUE(LeftSaberSpinSpeed)
            READ_VALUE(LeftSaberSpinAnchorZOffset)
            READ_VALUE(LeftSaberThrowVelocityMultiplier)
            READ_VALUE(LeftSaberReturnDuration)
            READ_VALUE(RightSaberSpinButton)
            READ_VALUE(RightSaberThrowButton)
            READ_VALUE(RightSaberSpinClockwise)
            READ_VALUE(RightSaberSpinSpeed)
            READ_VALUE(RightSaberSpinAnchorZOffset)
            READ_VALUE(RightSaberThrowVelocityMultiplier)
            READ_VALUE(RightSaberReturnDuration)
#undef READ_VALUE
        }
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
