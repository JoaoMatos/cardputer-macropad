#pragma once

#include <stdint.h>

#include "macros.h"
#include "transport.h"

struct UiState {
    uint8_t layerIndex;
    TransportMode mode;
    LinkState link;
    int batteryPercent;   // 0-100, or <0 if unknown
    int8_t highlightIndex;  // cell to flash, or -1
};

void uiBegin();
void uiDraw(const UiState& state);
