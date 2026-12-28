#include <M5Cardputer.h>

#include "macros.h"
#include "transport.h"
#include "ui.h"

namespace {

constexpr uint32_t kBatteryPeriodMs = 5000;
constexpr uint32_t kHighlightMs = 180;
constexpr uint8_t kMaxHeld = 8;

uint8_t layerIndex = 0;
int batteryPercent = -1;
int8_t highlightIndex = -1;
uint32_t highlightUntil = 0;
uint32_t lastBatteryMs = 0;
bool uiDirty = true;

bool prevTab = false;
bool prevFnB = false;
char prevWord[kMaxHeld];
uint8_t prevWordCount = 0;

char normalizeKey(char c) {
    if (c >= 'A' && c <= 'Z') {
        return static_cast<char>(c - 'A' + 'a');
    }
    return c;
}

bool wasHeld(char key) {
    key = normalizeKey(key);
    for (uint8_t i = 0; i < prevWordCount; ++i) {
        if (prevWord[i] == key) {
            return true;
        }
    }
    return false;
}

bool wordHasKey(const Keyboard_Class::KeysState& status, char key) {
    key = normalizeKey(key);
    for (char c : status.word) {
        if (normalizeKey(c) == key) {
            return true;
        }
    }
    return false;
}

void snapshotWord(const Keyboard_Class::KeysState& status) {
    prevWordCount = 0;
    for (char c : status.word) {
        if (prevWordCount >= kMaxHeld) {
            break;
        }
        prevWord[prevWordCount++] = normalizeKey(c);
    }
}

int readBatteryPercent() {
    const int level = M5Cardputer.Power.getBatteryLevel();
    if (level < 0) {
        return -1;
    }
    if (level > 100) {
        return 100;
    }
    return level;
}

void fireMacro(const MacroBinding& binding, int8_t index) {
    gTransport.send(binding.action);
    highlightIndex = index;
    highlightUntil = millis() + kHighlightMs;
    uiDirty = true;
}

void handleKeys() {
    const auto& status = M5Cardputer.Keyboard.keysState();

    const bool tabDown = status.tab;
    if (tabDown && !prevTab) {
        layerIndex = static_cast<uint8_t>((layerIndex + 1) % kLayerCount);
        highlightIndex = -1;
        uiDirty = true;
    }
    prevTab = tabDown;

    const bool fnB = status.fn && wordHasKey(status, 'b');
    if (fnB && !prevFnB) {
        const TransportMode next = gTransport.mode() == TransportMode::USB
                                       ? TransportMode::BLE
                                       : TransportMode::USB;
        gTransport.setMode(next);
        uiDirty = true;
    }
    prevFnB = fnB;

    if (!status.fn) {
        const Layer& layer = kLayers[layerIndex];
        for (char c : status.word) {
            if (wasHeld(c)) {
                continue;
            }
            const int8_t index = bindingIndex(layer, c);
            if (index >= 0) {
                fireMacro(layer.bindings[index], index);
            }
        }
    }

    snapshotWord(status);
}

UiState currentUi() {
    UiState state;
    state.layerIndex = layerIndex;
    state.mode = gTransport.mode();
    state.link = gTransport.link();
    state.batteryPercent = batteryPercent;
    state.highlightIndex = highlightIndex;
    return state;
}

}  // namespace

void setup() {
    auto cfg = M5.config();
    M5Cardputer.begin(cfg, true);

    gTransport.begin(TransportMode::USB);
    uiBegin();

    batteryPercent = readBatteryPercent();
    lastBatteryMs = millis();
    uiDraw(currentUi());
    uiDirty = false;
}

void loop() {
    M5Cardputer.update();
    gTransport.poll();
    handleKeys();

    const uint32_t now = millis();

    if (highlightIndex >= 0 && static_cast<int32_t>(now - highlightUntil) >= 0) {
        highlightIndex = -1;
        uiDirty = true;
    }

    if (now - lastBatteryMs >= kBatteryPeriodMs) {
        lastBatteryMs = now;
        const int next = readBatteryPercent();
        if (next != batteryPercent) {
            batteryPercent = next;
            uiDirty = true;
        }
    }

    if (uiDirty) {
        uiDraw(currentUi());
        uiDirty = false;
    }

    delay(5);
}
