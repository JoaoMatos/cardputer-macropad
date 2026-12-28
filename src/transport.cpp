#include "transport.h"

Transport gTransport;

void Transport::begin(TransportMode mode) {
    mode_ = mode;
    link_ = LinkState::Stub;
}

void Transport::setMode(TransportMode mode) {
    if (mode_ == mode) {
        return;
    }
    mode_ = mode;
    link_ = LinkState::Stub;
}

const char* Transport::modeLabel() const {
    return mode_ == TransportMode::USB ? "USB" : "BLE";
}

const char* Transport::linkLabel() const {
    switch (link_) {
        case LinkState::Connected:
            return "ok";
        case LinkState::Connecting:
            return "...";
        case LinkState::Disconnected:
            return "--";
        case LinkState::Stub:
        default:
            return "stub";
    }
}

bool Transport::send(const MacroAction& action) {
    (void)action;
    // Task 2: USBHIDKeyboard press/release. Task 3: NimBLE HID report.
    return true;
}

void Transport::poll() {}
