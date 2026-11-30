// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "jadyx/library/ps2_graphics_settings.h"
#include "jadyx/storage/atomic_file.h"
#include <openssl/sha.h>
#include <winrt/Windows.Storage.h>
#include <filesystem>
#include <string_view>

namespace Jadyx {
inline std::filesystem::path Ps2LocalRoot() {
    const auto folder = winrt::Windows::Storage::ApplicationData::Current().LocalFolder();
    return std::filesystem::path{folder.Path().c_str()};
}
inline std::filesystem::path Ps2GlobalSettingsPath() { return Ps2LocalRoot() / L"jadyx-ps2.ini"; }
// Stable logical library path, including the storage authorization token when
// applicable. Hashing avoids using user-supplied names as directory paths.
inline std::filesystem::path Ps2GameSettingsPath(std::string_view launch_path) {
    unsigned char digest[SHA256_DIGEST_LENGTH]{};
    SHA256(reinterpret_cast<const unsigned char*>(launch_path.data()), launch_path.size(), digest);
    constexpr char hex[]="0123456789abcdef";
    std::string name;
    for (const auto b:digest) { name+=hex[b>>4]; name+=hex[b&15]; }
    return Ps2LocalRoot() / L"jadyx-ps2-profiles" / (name+".ini");
}
inline Ps2GraphicsSettings ReadPs2Settings(const std::filesystem::path& path) {
    if (const auto bytes=ReadWholeFile(path)) return ParsePs2Graphics(*bytes);
    return {};
}
inline std::filesystem::path Ps2SessionSettingsPath() { return Ps2LocalRoot() / L"jadyx-ps2-session.ini"; }
inline bool PreparePs2SessionSettings(std::string_view path, bool& resume) {
    const auto effective = MergePs2Settings(ReadPs2Settings(Ps2GlobalSettingsPath()),ReadPs2Settings(Ps2GameSettingsPath(path)));
    resume = false;
    for (std::size_t k=0; k<Ps2Rows.size(); ++k)
        if (Ps2Rows[k].page == Ps2Page::Saves && std::string_view(Ps2Rows[k].key) == "ResumeOnBoot")
            resume = effective.values[k] == 1;
    return WriteFileAtomically(Ps2SessionSettingsPath(), SerializePs2Graphics(effective));
}
} // namespace Jadyx
