#pragma once

#include "macros.h"

enum class TransportMode : uint8_t {
    USB = 0,
    BLE = 1,
};

enum class LinkState : uint8_t {
    Stub = 0,         // Task 1: no HID stack yet
    Disconnected = 1,
    Connecting = 2,
    Connected = 3,
};

// Stub transport. Task 2 will drive TinyUSB USBHIDKeyboard; Task 3 NimBLE HID.
class Transport {
public:
    void begin(TransportMode mode);
    void setMode(TransportMode mode);
    TransportMode mode() const { return mode_; }
    LinkState link() const { return link_; }
    const char* modeLabel() const;
    const char* linkLabel() const;

    // Returns true if the stub accepted the action (always, in Task 1).
    bool send(const MacroAction& action);

    void poll();

private:
    TransportMode mode_ = TransportMode::USB;
    LinkState link_ = LinkState::Stub;
};

extern Transport gTransport;
