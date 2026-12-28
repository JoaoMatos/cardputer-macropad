#include "ui.h"

#include <M5Cardputer.h>
#include <stdio.h>

namespace {

constexpr int kBarH = 18;
constexpr int kCols = 3;
constexpr int kRows = 2;
constexpr int kPad = 3;

constexpr uint16_t kBg = 0x10A2;
constexpr uint16_t kBarBg = 0x0841;
constexpr uint16_t kCellBg = 0x2124;
constexpr uint16_t kCellHi = 0xFD20;
constexpr uint16_t kText = 0xFFFF;
constexpr uint16_t kMuted = 0xC618;
constexpr uint16_t kAccent = 0x07FF;
constexpr uint16_t kHiText = 0x0000;

int screenW = 240;
int screenH = 135;
M5Canvas* canvas = nullptr;
bool useSprite = false;

lgfx::LovyanGFX& gfx() {
    if (useSprite && canvas) {
        return *canvas;
    }
    return M5Cardputer.Display;
}

void drawStatusBar(lgfx::LovyanGFX& d, const UiState& state) {
    d.fillRect(0, 0, screenW, kBarH, kBarBg);

    const Layer& layer = kLayers[state.layerIndex];
    d.setTextDatum(middle_left);
    d.setTextColor(kAccent, kBarBg);
    d.setTextSize(1);
    d.drawString(layer.name, 4, kBarH / 2);

    char mid[16];
    snprintf(mid, sizeof(mid), "%s %s",
             state.mode == TransportMode::USB ? "USB" : "BLE",
             gTransport.linkLabel());
    d.setTextDatum(middle_center);
    d.setTextColor(kText, kBarBg);
    d.drawString(mid, screenW / 2, kBarH / 2);

    char bat[8];
    if (state.batteryPercent < 0) {
        snprintf(bat, sizeof(bat), "--%%");
    } else {
        snprintf(bat, sizeof(bat), "%d%%", state.batteryPercent);
    }
    d.setTextDatum(middle_right);
    d.setTextColor(kMuted, kBarBg);
    d.drawString(bat, screenW - 4, kBarH / 2);
}

void drawGrid(lgfx::LovyanGFX& d, const UiState& state) {
    const int gridTop = kBarH + 2;
    const int gridH = screenH - gridTop - 2;
    const int cellW = (screenW - kPad * (kCols + 1)) / kCols;
    const int cellH = (gridH - kPad * (kRows + 1)) / kRows;

    d.fillRect(0, kBarH, screenW, screenH - kBarH, kBg);

    const Layer& layer = kLayers[state.layerIndex];
    for (uint8_t i = 0; i < layer.count && i < kCols * kRows; ++i) {
        const int col = i % kCols;
        const int row = i / kCols;
        const int x = kPad + col * (cellW + kPad);
        const int y = gridTop + kPad + row * (cellH + kPad);
        const bool hi = state.highlightIndex == static_cast<int8_t>(i);
        const uint16_t bg = hi ? kCellHi : kCellBg;
        const uint16_t fg = hi ? kHiText : kText;
        const uint16_t sub = hi ? kHiText : kMuted;

        d.fillRoundRect(x, y, cellW, cellH, 4, bg);

        char keyLabel[2] = {layer.bindings[i].key, 0};
        d.setTextDatum(middle_center);
        d.setTextSize(2);
        d.setTextColor(fg, bg);
        d.drawString(keyLabel, x + cellW / 2, y + cellH / 2 - 8);

        d.setTextSize(1);
        d.setTextColor(sub, bg);
        d.drawString(layer.bindings[i].label, x + cellW / 2, y + cellH / 2 + 12);
    }
}

}  // namespace

void uiBegin() {
    auto& display = M5Cardputer.Display;
    // Official M5Cardputer examples use rotation 1 for landscape.
    // M5GFX 0.3+ remaps Cardputer so that same landscape view is rotation 0.
    display.setRotation(1);
    if (display.width() < display.height()) {
        display.setRotation(0);
    }
    screenW = display.width();
    screenH = display.height();

    display.setBrightness(80);
    display.fillScreen(kBg);

    // 240x135x16bpp ≈ 63 KiB. Fits in SRAM; skip the sprite if the heap is tight.
    static M5Canvas sprite(&display);
    canvas = &sprite;
    canvas->setColorDepth(16);
    useSprite = canvas->createSprite(screenW, screenH);
}

void uiDraw(const UiState& state) {
    lgfx::LovyanGFX& d = gfx();
    d.fillScreen(kBg);
    drawStatusBar(d, state);
    drawGrid(d, state);
    if (useSprite && canvas) {
        canvas->pushSprite(0, 0);
    }
}
