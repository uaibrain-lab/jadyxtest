// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <array>
#include <charconv>
#include <span>
#include <string>
#include <string_view>
#include <algorithm>
#include <vector>

namespace Jadyx {
// Only native settings confirmed in the pinned XBSX2 source are exposed here.
// -1 means leave the engine value untouched (Resolution uses legacy sentinel 0).
enum class Ps2Page : unsigned { Graphics, Audio, Controls, System, Saves, Count };
enum class Ps2Value : unsigned { Toggle, Resolution, Aspect, Percent, Milliseconds, File, Binding,
    TextureFilter, PresentFilter, Deinterlace, Dither, BlendAccuracy, TexturePreload, CAS, Anisotropy,
    AudioSync, AudioExpansion, EERate, EESkip, Speed };
struct Ps2Row {
    Ps2Page page;
    const char* section;
    const char* key;
    const wchar_t* en;
    const wchar_t* pt;
    Ps2Value type;
    int min, max, step;
};
inline constexpr std::array Ps2Rows{
    Ps2Row{Ps2Page::Graphics,"Graphics","Resolution",L"Internal resolution",L"Resolução interna",Ps2Value::Resolution,1,3,1},
    Ps2Row{Ps2Page::Graphics,"Graphics","Vsync",L"VSync",L"VSync",Ps2Value::Toggle,0,1,1},
    Ps2Row{Ps2Page::Graphics,"Graphics","Aspect",L"Aspect ratio",L"Proporção de tela",Ps2Value::Aspect,0,3,1},
    Ps2Row{Ps2Page::Graphics,"Graphics","Widescreen",L"Widescreen patches",L"Patches widescreen",Ps2Value::Toggle,0,1,1},
    Ps2Row{Ps2Page::Graphics,"Graphics","NoInterlace",L"No-interlace patches",L"Patches sem entrelaçamento",Ps2Value::Toggle,0,1,1},
    Ps2Row{Ps2Page::Graphics,"Graphics","TextureFilter",L"Texture filtering",L"Filtragem de texturas",Ps2Value::TextureFilter,0,3,1},
    Ps2Row{Ps2Page::Graphics,"Graphics","PresentFilter",L"Display filtering",L"Filtragem de tela",Ps2Value::PresentFilter,0,2,1},
    Ps2Row{Ps2Page::Graphics,"Graphics","Deinterlace",L"Deinterlacing",L"Desentrelaçamento",Ps2Value::Deinterlace,0,9,1},
    Ps2Row{Ps2Page::Graphics,"Graphics","Dither",L"Dithering",L"Pontilhamento",Ps2Value::Dither,0,3,1},
    Ps2Row{Ps2Page::Graphics,"Graphics","BlendAccuracy",L"Blending accuracy",L"Precisão de blending",Ps2Value::BlendAccuracy,0,5,1},
    Ps2Row{Ps2Page::Graphics,"Graphics","TexturePreload",L"Texture preloading",L"Pré-carregamento de texturas",Ps2Value::TexturePreload,0,2,1},
    Ps2Row{Ps2Page::Graphics,"Graphics","CAS",L"Contrast adaptive sharpening",L"Nitidez adaptativa CAS",Ps2Value::CAS,0,2,1},
    Ps2Row{Ps2Page::Graphics,"Graphics","CASSharpness",L"CAS sharpness",L"Intensidade CAS",Ps2Value::Percent,0,100,5},
    Ps2Row{Ps2Page::Graphics,"Graphics","Anisotropy",L"Anisotropic filtering",L"Filtragem anisotrópica",Ps2Value::Anisotropy,0,4,1},
    Ps2Row{Ps2Page::Graphics,"Graphics","IntegerScale",L"Integer scaling",L"Escala inteira",Ps2Value::Toggle,0,1,1},
    Ps2Row{Ps2Page::Graphics,"Graphics","DisableInterlaceOffset",L"Disable interlace offset",L"Desativar deslocamento entrelaçado",Ps2Value::Toggle,0,1,1},
    Ps2Row{Ps2Page::Graphics,"Graphics","ScreenOffsets",L"Screen offsets",L"Deslocamentos de tela",Ps2Value::Toggle,0,1,1},
    Ps2Row{Ps2Page::Graphics,"Graphics","Overscan",L"Show overscan",L"Mostrar overscan",Ps2Value::Toggle,0,1,1},
    Ps2Row{Ps2Page::Graphics,"Graphics","FXAA",L"FXAA",L"FXAA",Ps2Value::Toggle,0,1,1},
    Ps2Row{Ps2Page::Graphics,"Graphics","HardwareMipmaps",L"Hardware mipmapping",L"Mipmapping por hardware",Ps2Value::Toggle,0,1,1},
    Ps2Row{Ps2Page::Graphics,"Graphics","AA1",L"Edge anti-aliasing (AA1)",L"Antisserrilhamento de bordas (AA1)",Ps2Value::Toggle,0,1,1},
    Ps2Row{Ps2Page::Graphics,"Graphics","AccurateAlpha",L"Accurate alpha test",L"Teste alfa preciso",Ps2Value::Toggle,0,1,1},
    Ps2Row{Ps2Page::Graphics,"Graphics","SkipDuplicate",L"Skip duplicate frames",L"Pular quadros duplicados",Ps2Value::Toggle,0,1,1},
    Ps2Row{Ps2Page::Graphics,"Graphics","ShowFPS",L"Show FPS",L"Mostrar FPS",Ps2Value::Toggle,0,1,1},
    Ps2Row{Ps2Page::Graphics,"Graphics","ShowSpeed",L"Show emulation speed",L"Mostrar velocidade",Ps2Value::Toggle,0,1,1},
    Ps2Row{Ps2Page::Graphics,"Graphics","ShowVPS",L"Show VPS",L"Mostrar VPS",Ps2Value::Toggle,0,1,1},
    Ps2Row{Ps2Page::Graphics,"Graphics","ShowResolution",L"Show internal resolution",L"Mostrar resolução interna",Ps2Value::Toggle,0,1,1},
    Ps2Row{Ps2Page::Graphics,"Graphics","ShowCPU",L"Show CPU usage",L"Mostrar uso de CPU",Ps2Value::Toggle,0,1,1},
    Ps2Row{Ps2Page::Graphics,"Graphics","ShowGPU",L"Show GPU usage",L"Mostrar uso de GPU",Ps2Value::Toggle,0,1,1},
    Ps2Row{Ps2Page::Graphics,"Graphics","ShowIndicators",L"Show status indicators",L"Mostrar indicadores de estado",Ps2Value::Toggle,0,1,1},
    Ps2Row{Ps2Page::Audio,"Audio","Volume",L"Normal volume",L"Volume normal",Ps2Value::Percent,0,200,10},
    Ps2Row{Ps2Page::Audio,"Audio","FastVolume",L"Fast-forward volume",L"Volume em avanço rápido",Ps2Value::Percent,0,200,10},
    Ps2Row{Ps2Page::Audio,"Audio","Mute",L"Mute all sound",L"Silenciar áudio",Ps2Value::Toggle,0,1,1},
    Ps2Row{Ps2Page::Audio,"Audio","Buffer",L"Audio buffer",L"Buffer de áudio",Ps2Value::Milliseconds,10,500,10},
    Ps2Row{Ps2Page::Audio,"Audio","MinimalLatency",L"Minimal output latency",L"Latência mínima",Ps2Value::Toggle,0,1,1},
    Ps2Row{Ps2Page::Audio,"Audio","OutputLatency",L"Output latency",L"Latência de saída",Ps2Value::Milliseconds,1,500,1},
    Ps2Row{Ps2Page::Audio,"Audio","Sync",L"Audio synchronization",L"Sincronização de áudio",Ps2Value::AudioSync,0,1,1},
    Ps2Row{Ps2Page::Audio,"Audio","Expansion",L"Audio expansion",L"Expansão de áudio",Ps2Value::AudioExpansion,0,5,1},
    Ps2Row{Ps2Page::Controls,"Controls","EnhancedSDL",L"Enhanced SDL controller mode",L"Modo SDL aprimorado",Ps2Value::Toggle,0,1,1},
    Ps2Row{Ps2Page::Controls,"Controls","SDLPlayerLED",L"DualSense player LED",L"LED de jogador DualSense",Ps2Value::Toggle,0,1,1},
    Ps2Row{Ps2Page::Controls,"Controls","Deadzone",L"Player 1 stick deadzone",L"Zona morta do controle 1",Ps2Value::Percent,0,50,5},
    Ps2Row{Ps2Page::Controls,"Controls","VibrationLarge",L"Player 1 large motor",L"Vibração forte controle 1",Ps2Value::Percent,0,100,10},
    Ps2Row{Ps2Page::Controls,"Controls","VibrationSmall",L"Player 1 small motor",L"Vibração leve controle 1",Ps2Value::Percent,0,100,10},
    Ps2Row{Ps2Page::Controls,"Controls","Bind_Cross",L"Cross",L"Cruz",Ps2Value::Binding,0,23,1},
    Ps2Row{Ps2Page::Controls,"Controls","Bind_Circle",L"Circle",L"Círculo",Ps2Value::Binding,0,23,1},
    Ps2Row{Ps2Page::Controls,"Controls","Bind_Square",L"Square",L"Quadrado",Ps2Value::Binding,0,23,1},
    Ps2Row{Ps2Page::Controls,"Controls","Bind_Triangle",L"Triangle",L"Triângulo",Ps2Value::Binding,0,23,1},
    Ps2Row{Ps2Page::Controls,"Controls","Bind_L1",L"L1",L"L1",Ps2Value::Binding,0,23,1},
    Ps2Row{Ps2Page::Controls,"Controls","Bind_R1",L"R1",L"R1",Ps2Value::Binding,0,23,1},
    Ps2Row{Ps2Page::Controls,"Controls","Bind_L2",L"L2",L"L2",Ps2Value::Binding,0,23,1},
    Ps2Row{Ps2Page::Controls,"Controls","Bind_R2",L"R2",L"R2",Ps2Value::Binding,0,23,1},
    Ps2Row{Ps2Page::Controls,"Controls","Bind_L3",L"L3",L"L3",Ps2Value::Binding,0,23,1},
    Ps2Row{Ps2Page::Controls,"Controls","Bind_R3",L"R3",L"R3",Ps2Value::Binding,0,23,1},
    Ps2Row{Ps2Page::Controls,"Controls","Bind_Select",L"Select",L"Select",Ps2Value::Binding,0,23,1},
    Ps2Row{Ps2Page::Controls,"Controls","Bind_Start",L"Start",L"Start",Ps2Value::Binding,0,23,1},
    Ps2Row{Ps2Page::Controls,"Controls","Bind_Up",L"D-pad up",L"Direcional cima",Ps2Value::Binding,0,23,1},
    Ps2Row{Ps2Page::Controls,"Controls","Bind_Down",L"D-pad down",L"Direcional baixo",Ps2Value::Binding,0,23,1},
    Ps2Row{Ps2Page::Controls,"Controls","Bind_Left",L"D-pad left",L"Direcional esquerda",Ps2Value::Binding,0,23,1},
    Ps2Row{Ps2Page::Controls,"Controls","Bind_Right",L"D-pad right",L"Direcional direita",Ps2Value::Binding,0,23,1},
    Ps2Row{Ps2Page::Controls,"Controls","Bind_LUp",L"Left stick up",L"Analógico E cima",Ps2Value::Binding,0,23,1},
    Ps2Row{Ps2Page::Controls,"Controls","Bind_LDown",L"Left stick down",L"Analógico E baixo",Ps2Value::Binding,0,23,1},
    Ps2Row{Ps2Page::Controls,"Controls","Bind_LLeft",L"Left stick left",L"Analógico E esquerda",Ps2Value::Binding,0,23,1},
    Ps2Row{Ps2Page::Controls,"Controls","Bind_LRight",L"Left stick right",L"Analógico E direita",Ps2Value::Binding,0,23,1},
    Ps2Row{Ps2Page::Controls,"Controls","Bind_RUp",L"Right stick up",L"Analógico D cima",Ps2Value::Binding,0,23,1},
    Ps2Row{Ps2Page::Controls,"Controls","Bind_RDown",L"Right stick down",L"Analógico D baixo",Ps2Value::Binding,0,23,1},
    Ps2Row{Ps2Page::Controls,"Controls","Bind_RLeft",L"Right stick left",L"Analógico D esquerda",Ps2Value::Binding,0,23,1},
    Ps2Row{Ps2Page::Controls,"Controls","Bind_RRight",L"Right stick right",L"Analógico D direita",Ps2Value::Binding,0,23,1},
    Ps2Row{Ps2Page::System,"System","BiosFile",L"BIOS file (internal)",L"Arquivo BIOS (interno)",Ps2Value::File,0,0,1},
    Ps2Row{Ps2Page::System,"System","FastBoot",L"Fast boot",L"Inicialização rápida",Ps2Value::Toggle,0,1,1},
    Ps2Row{Ps2Page::System,"System","FastForwardBoot",L"Fast-forward boot",L"Acelerar inicialização",Ps2Value::Toggle,0,1,1},
    Ps2Row{Ps2Page::System,"System","GameFixes",L"Automatic game fixes",L"Correções automáticas",Ps2Value::Toggle,0,1,1},
    Ps2Row{Ps2Page::System,"System","Cheats",L"Enable cheats",L"Ativar cheats",Ps2Value::Toggle,0,1,1},
    Ps2Row{Ps2Page::System,"System","Patches",L"Enable patches",L"Ativar patches",Ps2Value::Toggle,0,1,1},
    Ps2Row{Ps2Page::System,"System","EECycleRate",L"EE cycle rate",L"Clock do Emotion Engine",Ps2Value::EERate,0,6,1},
    Ps2Row{Ps2Page::System,"System","EECycleSkip",L"EE cycle skipping",L"Salto de ciclos EE",Ps2Value::EESkip,0,3,1},
    Ps2Row{Ps2Page::System,"System","MTVU",L"Multithreaded VU1",L"VU1 multithread (MTVU)",Ps2Value::Toggle,0,1,1},
    Ps2Row{Ps2Page::System,"System","FastCDVD",L"Fast disc access",L"Acesso rápido ao disco",Ps2Value::Toggle,0,1,1},
    Ps2Row{Ps2Page::System,"System","NormalSpeed",L"Normal emulation speed",L"Velocidade normal",Ps2Value::Speed,0,15,1},
    Ps2Row{Ps2Page::System,"System","FastSpeed",L"Fast-forward speed",L"Velocidade do avanço rápido",Ps2Value::Speed,0,15,1},
    Ps2Row{Ps2Page::System,"System","SlowSpeed",L"Slow-motion speed",L"Velocidade da câmera lenta",Ps2Value::Speed,0,15,1},
    Ps2Row{Ps2Page::Saves,"Saves","Card1File",L"Slot 1 file (internal)",L"Arquivo do slot 1 (interno)",Ps2Value::File,0,0,1},
    Ps2Row{Ps2Page::Saves,"Saves","Card2File",L"Slot 2 file (internal)",L"Arquivo do slot 2 (interno)",Ps2Value::File,0,0,1},
    Ps2Row{Ps2Page::Saves,"Saves","Slot1",L"Memory card slot 1",L"Memory card 1",Ps2Value::Toggle,0,1,1},
    Ps2Row{Ps2Page::Saves,"Saves","Slot2",L"Memory card slot 2",L"Memory card 2",Ps2Value::Toggle,0,1,1},
    Ps2Row{Ps2Page::Saves,"Saves","SaveOnShutdown",L"Save state on shutdown",L"Salvar estado ao sair",Ps2Value::Toggle,0,1,1},
    Ps2Row{Ps2Page::Saves,"Saves","ResumeOnBoot",L"Resume last session",L"Retomar última sessão",Ps2Value::Toggle,0,1,1},
};
inline std::size_t Ps2RowCount(Ps2Page page) {
    std::size_t n = 0; for (const auto& row : Ps2Rows) if (row.page == page) ++n; return n;
}
inline std::size_t Ps2RowIndex(Ps2Page page, std::size_t row) {
    for (std::size_t n = 0; n < Ps2Rows.size(); ++n)
        if (Ps2Rows[n].page == page && row-- == 0) return n;
    return Ps2Rows.size();
}
inline bool SafePs2Filename(std::string_view name) {
    return !name.empty() && name.size() <= 200 && name != "." && name.find("..") == std::string_view::npos &&
        name.find_first_of("/\\:<>\"|?*\r\n") == std::string_view::npos &&
        std::none_of(name.begin(),name.end(),[](unsigned char ch){return ch < 32;});
}
struct Ps2GraphicsSettings {
    std::array<int, Ps2Rows.size()> values{};
    std::array<std::string, Ps2Rows.size()> files{};
    Ps2GraphicsSettings() { values.fill(-1); }
};
inline Ps2GraphicsSettings ParsePs2Graphics(std::string_view text) {
    Ps2GraphicsSettings result;
    std::string_view section;
    while (!text.empty()) {
        const auto end = text.find('\n');
        auto line = text.substr(0, end);
        text = end == std::string_view::npos ? std::string_view{} : text.substr(end + 1);
        if (line.ends_with('\r')) line.remove_suffix(1);
        if (line.starts_with('[') && line.ends_with(']')) { section = line.substr(1, line.size()-2); continue; }
        const auto eq = line.find('=');
        if (eq == std::string_view::npos) continue;
        const auto key = line.substr(0, eq), val = line.substr(eq + 1);
        for (std::size_t k = 0; k < Ps2Rows.size(); ++k)
            if (Ps2Rows[k].type == Ps2Value::File && section == Ps2Rows[k].section && key == Ps2Rows[k].key && SafePs2Filename(val))
                result.files[k] = val;
        int n = 0;
        const auto parsed = std::from_chars(val.data(), val.data() + val.size(), n);
        if (parsed.ec != std::errc{} || parsed.ptr != val.data() + val.size()) continue;
        for (std::size_t k = 0; k < Ps2Rows.size(); ++k) {
            const auto& row = Ps2Rows[k];
            if (section != row.section || key != row.key || row.type == Ps2Value::File) continue;
            if (n == -1 || (row.type == Ps2Value::Resolution && n == 0)) result.values[k] = -1;
            else if (n >= row.min && n <= row.max) result.values[k] = n;
        }
    }
    return result;
}
inline std::string SerializePs2Graphics(const Ps2GraphicsSettings& s) {
    std::string out;
    std::string_view section;
    for (std::size_t k = 0; k < Ps2Rows.size(); ++k) {
        const auto& row = Ps2Rows[k];
        if (section != row.section) {
            section = row.section; out += '['; out += section; out += "]\n";
        }
        out += row.key; out += '=';
        if (row.type == Ps2Value::File) {
            if (SafePs2Filename(s.files[k])) out += s.files[k];
        } else out += std::to_string(s.values[k]);
        out += '\n';
    }
    return out;
}
inline Ps2GraphicsSettings MergePs2Settings(Ps2GraphicsSettings base, const Ps2GraphicsSettings& game) {
    for (std::size_t k=0; k<Ps2Rows.size(); ++k) {
        if (game.values[k] >= Ps2Rows[k].min && game.values[k] <= Ps2Rows[k].max) base.values[k] = game.values[k];
        if (!game.files[k].empty()) base.files[k] = game.files[k];
    }
    return base;
}
inline void CyclePs2Setting(Ps2GraphicsSettings& settings, std::size_t index, bool previous) {
    if (index >= Ps2Rows.size()) return;
    const auto& row = Ps2Rows[index];
    if (row.type == Ps2Value::File) return;
    auto& value = settings.values[index];
    if (value < row.min || value > row.max) value = previous ? row.max : row.min;
    else if (previous) value = value == row.min ? -1 : (value - row.step < row.min ? row.min : value-row.step);
    else value = value == row.max ? -1 : (value + row.step > row.max ? row.max : value+row.step);
}
inline void CyclePs2File(Ps2GraphicsSettings& settings, std::size_t index, const std::vector<std::string>& candidates, bool previous) {
    if (index >= Ps2Rows.size() || Ps2Rows[index].type != Ps2Value::File) return;
    auto& file = settings.files[index];
    const auto found = std::find(candidates.begin(), candidates.end(), file);
    const std::size_t count = candidates.size()+1;
    const std::size_t current = found == candidates.end() ? 0 : static_cast<std::size_t>(found-candidates.begin())+1;
    const std::size_t next = (current + (previous ? count-1 : 1)) % count;
    file = next == 0 ? std::string{} : candidates[next-1];
}
inline std::wstring Ps2SettingLabel(std::size_t index, int value, bool pt) {
    const auto& row = Ps2Rows[index];
    if (value < row.min || value > row.max) return pt ? L"Manter atual" : L"Keep current";
    switch (row.type) {
    case Ps2Value::Toggle: return value ? (pt ? L"Ativado" : L"On") : (pt ? L"Desativado" : L"Off");
    case Ps2Value::Resolution: return std::to_wstring(value) + L"x";
    case Ps2Value::Percent: return std::to_wstring(value) + L"%";
    case Ps2Value::Milliseconds: return std::to_wstring(value) + L" ms";
    case Ps2Value::File: return {};
    case Ps2Value::Binding: {
        constexpr std::array names{L"A",L"B",L"X",L"Y",L"LB",L"RB",L"LT",L"RT",L"LS",L"RS",L"View",L"Menu",L"D-pad ↑",L"D-pad ↓",L"D-pad ←",L"D-pad →",L"LS ↑",L"LS ↓",L"LS ←",L"LS →",L"RS ↑",L"RS ↓",L"RS ←",L"RS →"};
        return names[static_cast<std::size_t>(value)];
    }
    case Ps2Value::TextureFilter: {
        constexpr std::array en{L"Nearest",L"Forced bilinear",L"PS2",L"Forced except sprites"};
        constexpr std::array br{L"Vizinho mais próximo",L"Bilinear forçado",L"PS2",L"Forçado exceto sprites"};
        return (pt ? br : en)[static_cast<std::size_t>(value)];
    }
    case Ps2Value::PresentFilter: {
        constexpr std::array en{L"Off",L"Smooth bilinear",L"Sharp bilinear"};
        constexpr std::array br{L"Desativado",L"Bilinear suave",L"Bilinear nítido"};
        return (pt ? br : en)[static_cast<std::size_t>(value)];
    }
    case Ps2Value::Deinterlace: {
        constexpr std::array en{L"Auto",L"None",L"Weave TFF",L"Weave BFF",L"Bob TFF",L"Bob BFF",L"Blend TFF",L"Blend BFF",L"Adaptive TFF",L"Adaptive BFF"};
        constexpr std::array br{L"Automático",L"Nenhum",L"Weave TFF",L"Weave BFF",L"Bob TFF",L"Bob BFF",L"Blend TFF",L"Blend BFF",L"Adaptativo TFF",L"Adaptativo BFF"};
        return (pt ? br : en)[static_cast<std::size_t>(value)];
    }
    case Ps2Value::Dither: {
        constexpr std::array en{L"Off",L"Scaled",L"Unscaled",L"Force 32-bit"};
        constexpr std::array br{L"Desativado",L"Com escala",L"Sem escala",L"Forçar 32 bits"};
        return (pt ? br : en)[static_cast<std::size_t>(value)];
    }
    case Ps2Value::BlendAccuracy: {
        constexpr std::array en{L"Minimum",L"Basic",L"Medium",L"High",L"Full",L"Maximum"};
        constexpr std::array br{L"Mínima",L"Básica",L"Média",L"Alta",L"Completa",L"Máxima"};
        return (pt ? br : en)[static_cast<std::size_t>(value)];
    }
    case Ps2Value::TexturePreload: {
        constexpr std::array en{L"None",L"Partial",L"Full"};
        constexpr std::array br{L"Nenhum",L"Parcial",L"Completo"};
        return (pt ? br : en)[static_cast<std::size_t>(value)];
    }
    case Ps2Value::CAS: {
        constexpr std::array en{L"Off",L"Sharpen",L"Sharpen and resize"};
        constexpr std::array br{L"Desativado",L"Nitidez",L"Nitidez e redimensionar"};
        return (pt ? br : en)[static_cast<std::size_t>(value)];
    }
    case Ps2Value::Anisotropy: {
        constexpr std::array en{L"Off",L"2x",L"4x",L"8x",L"16x"};
        constexpr std::array br{L"Desativado",L"2x",L"4x",L"8x",L"16x"};
        return (pt ? br : en)[static_cast<std::size_t>(value)];
    }
    case Ps2Value::AudioSync: {
        constexpr std::array en{L"Disabled",L"Time stretch"};
        constexpr std::array br{L"Desativado",L"Time stretch"};
        return (pt ? br : en)[static_cast<std::size_t>(value)];
    }
    case Ps2Value::AudioExpansion: {
        constexpr std::array en{L"Stereo",L"Stereo + LFE",L"Quadraphonic",L"Quad + LFE",L"5.1 surround",L"7.1 surround"};
        constexpr std::array br{L"Estéreo",L"Estéreo + LFE",L"Quadrifônico",L"Quad + LFE",L"Surround 5.1",L"Surround 7.1"};
        return (pt ? br : en)[static_cast<std::size_t>(value)];
    }
    case Ps2Value::EERate: {
        constexpr std::array en{L"50%",L"60%",L"75%",L"100%",L"130%",L"180%",L"300%"};
        constexpr std::array br{L"50%",L"60%",L"75%",L"100%",L"130%",L"180%",L"300%"};
        return (pt ? br : en)[static_cast<std::size_t>(value)];
    }
    case Ps2Value::EESkip: {
        constexpr std::array en{L"Normal",L"Mild",L"Moderate",L"Maximum"};
        constexpr std::array br{L"Normal",L"Leve",L"Moderado",L"Máximo"};
        return (pt ? br : en)[static_cast<std::size_t>(value)];
    }
    case Ps2Value::Speed: {
        constexpr std::array en{L"5%",L"10%",L"25%",L"50%",L"75%",L"90%",L"100%",L"110%",L"120%",L"150%",L"175%",L"200%",L"300%",L"400%",L"500%",L"1000%"};
        constexpr std::array br{L"5%",L"10%",L"25%",L"50%",L"75%",L"90%",L"100%",L"110%",L"120%",L"150%",L"175%",L"200%",L"300%",L"400%",L"500%",L"1000%"};
        return (pt ? br : en)[static_cast<std::size_t>(value)];
    }
    case Ps2Value::Aspect: {
        constexpr std::array labels{L"Auto 4:3/3:2", L"4:3", L"16:9", L"Stretch"};
        return value == 3 && pt ? L"Esticar" : labels[static_cast<std::size_t>(value)];
    }
    }
    return {};
}
} // namespace Jadyx
