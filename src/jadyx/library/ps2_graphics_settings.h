// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <charconv>
#include <string>
#include <string_view>

namespace Jadyx {
// A separate, opt-in file read by XBSX2 before its startup settings load.
// Sentinel values leave the original engine setting unchanged.
struct Ps2GraphicsSettings {
    int resolution = 0; // unchanged, 1x, 2x, 3x
    int vsync = -1;     // unchanged, off, on
};
inline Ps2GraphicsSettings ParsePs2Graphics(std::string_view text) {
    Ps2GraphicsSettings result;
    bool graphics = false;
    while (!text.empty()) {
        const auto end = text.find('\n');
        auto line = text.substr(0, end);
        text = end == std::string_view::npos ? std::string_view{} : text.substr(end + 1);
        if (line.ends_with('\r')) line.remove_suffix(1);
        if (line.starts_with('[')) { graphics = line == "[Graphics]"; continue; }
        if (!graphics) continue;
        const auto eq = line.find('=');
        if (eq == std::string_view::npos) continue;
        const auto key = line.substr(0, eq), val = line.substr(eq + 1);
        int n = 0;
        const auto parsed = std::from_chars(val.data(), val.data() + val.size(), n);
        if (parsed.ec != std::errc{} || parsed.ptr != val.data() + val.size()) continue;
        if (key == "Resolution" && n >= 0 && n <= 3) result.resolution = n;
        if (key == "Vsync" && n >= -1 && n <= 1) result.vsync = n;
    }
    return result;
}
inline std::string SerializePs2Graphics(const Ps2GraphicsSettings& s) {
    return "[Graphics]\nResolution=" + std::to_string(s.resolution) +
           "\nVsync=" + std::to_string(s.vsync) + "\n";
}
} // namespace Jadyx
