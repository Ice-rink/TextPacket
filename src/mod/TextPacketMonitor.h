#pragma once

#include "ll/api/mod/NativeMod.h"

namespace text_packet_monitor {

class TextPacketMonitor {
public:
    static TextPacketMonitor& getInstance();

    TextPacketMonitor() : mSelf(*ll::mod::NativeMod::current()) {}

    [[nodiscard]] ll::mod::NativeMod& getSelf() const { return mSelf; }

    /// @return True if the mod is loaded successfully.
    bool load();

    /// @return True if the mod is enabled successfully.
    bool enable();

    /// @return True if the mod is disabled successfully.
    bool disable();

private:
    ll::mod::NativeMod& mSelf;
};

} // namespace text_packet_monitor