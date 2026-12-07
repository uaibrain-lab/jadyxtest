// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <algorithm>
#include <array>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <stop_token>
#include <string>
#include <string_view>
#include <vector>
#include <fileapifromapp.h>
#include "jadyx/library/ps2_graphics_settings.h"

namespace Jadyx {
inline bool IsPs2ImportTag(std::string_view tag) {
    return tag == "ps2bios" || tag == "ps2card" || tag == "ps2hdd" || tag == "ps2usb";
}
inline constexpr std::uint64_t Ps2ImportLimit(std::string_view tag) {
    return tag == "ps2bios" ? 8ull*1024*1024 : tag == "ps2card" ? 72ull*1024*1024 :
        (tag == "ps2hdd" || tag == "ps2usb") ? (1ull << 40) : 0;
}
// Structural screening only. The XBSX2 BIOS loader still performs its own
// validation. No untrusted names can choose directories or overwrite files.
inline bool ScreenPs2Bios(const std::filesystem::path& path, std::uintmax_t size) {
    if (size < 4ull*1024*1024 || size > 8ull*1024*1024) return false;
    std::ifstream in(path, std::ios::binary);
    std::vector<unsigned char> data(static_cast<std::size_t>(size));
    if (!in.read(reinterpret_cast<char*>(data.data()), static_cast<std::streamsize>(data.size()))) return false;
    const auto name = [&](std::size_t p, std::string_view expected) {
        return p+16 <= data.size() && expected.size() < 10 &&
            std::equal(expected.begin(), expected.end(), data.begin()+p) && data[p+expected.size()] == 0;
    };
    for (std::size_t p = 0; p+16 <= data.size(); p += 16) {
        if (!name(p, "RESET")) continue;
        std::uint64_t offset = 0;
        bool directory = false;
        for (std::size_t q = p; q+16 <= data.size() && data[q] != 0; q += 16) {
            if (name(q, "ROMDIR")) directory = true;
            const auto len = std::uint32_t(data[q+12]) | (std::uint32_t(data[q+13]) << 8) |
                (std::uint32_t(data[q+14]) << 16) | (std::uint32_t(data[q+15]) << 24);
            if (offset > size || len > size-offset) break;
            if (directory && name(q, "ROMVER") && len >= 14) {
                const auto b = static_cast<std::size_t>(offset);
                return std::all_of(data.begin()+b, data.begin()+b+4, [](unsigned char c){ return c >= '0' && c <= '9'; });
            }
            offset += (std::uint64_t(len)+15) & ~std::uint64_t(15);
        }
    }
    return false;
}
inline bool ScreenPs2Card(const std::filesystem::path& path, std::uintmax_t size) {
    // Native PS1 cards are 128 KiB and start with MC. The native loader
    // performs its own validation before attaching either card format.
    if (size == 128ull * 1024) {
        std::ifstream in(path, std::ios::binary);
        std::array<char,2> prefix{};
        return bool(in.read(prefix.data(), prefix.size())) && prefix[0]=='M' && prefix[1]=='C';
    }
    bool supported = false;
    for (const auto mb : {8,16,32,64})
        if (size == std::uintmax_t(mb)*1024*1024 || size == std::uintmax_t(mb)*1024*528*2) supported = true;
    if (!supported) return false;
    std::ifstream in(path, std::ios::binary);
    constexpr std::string_view magic = "Sony PS2 Memory Card Format";
    std::array<char, magic.size()> prefix{};
    return bool(in.read(prefix.data(), prefix.size())) && std::string_view(prefix.data(),prefix.size()) == magic;
}
inline std::string ImportPs2File(const std::filesystem::path& source, const std::filesystem::path& local,
        const std::string& filename, std::string_view kind, std::stop_token stop) {
    namespace fs = std::filesystem;
    if (stop.stop_requested()) return "interrupted";
    if (!SafePs2Filename(filename) || !IsPs2ImportTag(kind)) return "file";
    const auto path = fs::path{std::u8string(filename.begin(),filename.end())};
    if (path != path.filename()) return "file";
    std::error_code ec;
    const auto size=fs::file_size(source,ec);
    if (ec) return "disk";
    const bool bios=kind=="ps2bios", card=kind=="ps2card", hdd=kind=="ps2hdd";
    if (size == 0 || size > Ps2ImportLimit(kind)) return "file";
    auto ext=path.extension().wstring();
    std::transform(ext.begin(),ext.end(),ext.begin(),[](wchar_t c){return c>=L'A'&&c<=L'Z'?c+32:c;});
    if (bios ? !((ext==L".bin"||ext==L".rom") && ScreenPs2Bios(source,size)) :
        card ? !((ext==L".ps2"||ext==L".mcr"||ext==L".mcd"||ext==L".mc2"||ext==L".bin") && ScreenPs2Card(source,size)) :
        hdd ? !(ext==L".raw" && size>=512 && size%512==0) :
        !(ext==L".raw"||ext==L".img"||ext==L".bin")) return "file";
    if (stop.stop_requested()) return "interrupted";
    const auto folder=bios ? local/L"bios" : card ? local/L"memcards" : hdd ? local : local/L"usb-images";
    fs::create_directories(folder,ec);
    if (ec) return "disk";
    const auto target=folder/path;
    if (fs::exists(target,ec)) return "exists";
    if (ec) return "disk";
    auto temporary=target; temporary+=L".jadyx-import";
    // The resumable upload remains intact until publishing succeeds. Copying
    // needs a second allocation; check the destination before starting.
    const auto space=fs::space(folder,ec);
    if (ec || space.available < size) return "disk";
    // A leftover temporary or existing file is never overwritten.
    if (!fs::copy_file(source,temporary,fs::copy_options::none,ec)) return "disk";
    if (stop.stop_requested() || !MoveFileFromAppW(temporary.c_str(),target.c_str())) {
        std::error_code ignored; fs::remove(temporary,ignored);
        return stop.stop_requested()?"interrupted":"disk";
    }
    return {};
}
} // namespace Jadyx
