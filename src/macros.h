#pragma once

#include <stdint.h>

// USB HID boot-keyboard modifier bits (report byte 0).
static constexpr uint8_t kHidModCtrl  = 1u << 0;
static constexpr uint8_t kHidModShift = 1u << 1;
static constexpr uint8_t kHidModAlt   = 1u << 2;  // Option on macOS
static constexpr uint8_t kHidModGui   = 1u << 3;  // Command on macOS

// USB HID Keyboard/Keypad usage IDs (page 0x07).
static constexpr uint8_t kHidKeyF = 0x09;
static constexpr uint8_t kHidKeyP = 0x13;
static constexpr uint8_t kHidKey1 = 0x1E;
static constexpr uint8_t kHidKey2 = 0x1F;
static constexpr uint8_t kHidKey3 = 0x20;
static constexpr uint8_t kHidKey4 = 0x21;
static constexpr uint8_t kHidKey5 = 0x22;
static constexpr uint8_t kHidKey6 = 0x23;

enum class ActionType : uint8_t {
    None = 0,
    HidCombo,     // modifiers + one key usage (Task 2 / Task 3)
    TextSnippet,  // UTF-8 string in `text`
};

// Compact action ready for TinyUSB / NimBLE HID. Task 1 only stores it.
struct MacroAction {
    ActionType type;
    uint8_t modifiers;
    uint8_t hidKey;
    const char* text;
};

struct MacroBinding {
    char key;            // Cardputer key that fires this cell, e.g. '1'
    const char* label;   // Short on-screen name
    MacroAction action;
};

struct Layer {
    const char* name;
    const MacroBinding* bindings;
    uint8_t count;
};

// Raycast Hyper: Ctrl+Opt+Cmd+Shift. Swap these for personal Raycast hotkeys later.
static constexpr uint8_t kHyper =
    kHidModCtrl | kHidModAlt | kHidModGui | kHidModShift;

static const MacroBinding kLayerApps[] = {
    {'1', "Grok Bot", {ActionType::HidCombo, kHyper, kHidKey1, nullptr}},
    {'2', "Slack",    {ActionType::HidCombo, kHyper, kHidKey2, nullptr}},
    {'3', "Dia",      {ActionType::HidCombo, kHyper, kHidKey3, nullptr}},
    {'4', "T3 Code",  {ActionType::HidCombo, kHyper, kHidKey4, nullptr}},
    {'5', "Warp",     {ActionType::HidCombo, kHyper, kHidKey5, nullptr}},
    {'6', "PRs Dia",  {ActionType::HidCombo, kHyper, kHidKey6, nullptr}},
};

static const MacroBinding kLayerDev[] = {
    {'1', "Palette", {ActionType::HidCombo,
                      static_cast<uint8_t>(kHidModGui | kHidModShift), kHidKeyP,
                      nullptr}},
    {'2', "File",    {ActionType::HidCombo, kHidModGui, kHidKeyP, nullptr}},
    {'3', "Search",  {ActionType::HidCombo,
                      static_cast<uint8_t>(kHidModGui | kHidModShift), kHidKeyF,
                      nullptr}},
};

static const Layer kLayers[] = {
    {"Apps", kLayerApps, static_cast<uint8_t>(sizeof(kLayerApps) / sizeof(kLayerApps[0]))},
    {"Dev",  kLayerDev,  static_cast<uint8_t>(sizeof(kLayerDev) / sizeof(kLayerDev[0]))},
};

static constexpr uint8_t kLayerCount =
    static_cast<uint8_t>(sizeof(kLayers) / sizeof(kLayers[0]));

inline const MacroBinding* findBinding(const Layer& layer, char key) {
    if (key >= 'A' && key <= 'Z') {
        key = static_cast<char>(key - 'A' + 'a');
    }
    for (uint8_t i = 0; i < layer.count; ++i) {
        if (layer.bindings[i].key == key) {
            return &layer.bindings[i];
        }
    }
    return nullptr;
}

inline int8_t bindingIndex(const Layer& layer, char key) {
    if (key >= 'A' && key <= 'Z') {
        key = static_cast<char>(key - 'A' + 'a');
    }
    for (uint8_t i = 0; i < layer.count; ++i) {
        if (layer.bindings[i].key == key) {
            return static_cast<int8_t>(i);
        }
    }
    return -1;
}
