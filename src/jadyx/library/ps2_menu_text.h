// SPDX-FileCopyrightText: Copyright 2026 Jadyx Project
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

// Labels of the PS2 game menu (game_options_page.h). They live in this small table, in the three
// UI languages, instead of the main catalogs (i18n/locales) while the PS2 pages are still
// placeholders: once their content is final the strings move into the catalogs as ordinary
// I18n::Text entries and this header goes away.
//
// The "Hint" texts say plainly that the page is NOT connected to the PS2 runtime yet.

#include <cstddef>
#include <cstdint>
#include <iterator>
#include <string_view>

#include "jadyx/i18n/localization.h"

namespace Jadyx {

enum class Ps2Text : std::uint8_t {
    TitleGraphics, TitleControls, TitleAudio, TitleSaves, TitleSystem,
    HintGraphics, HintControls, HintAudio, HintSaves, HintSystem,
    RemoveUnavailable,
    Count
};

namespace Ps2TextDetail {
struct Entry { std::wstring_view en, es, pt; };

inline constexpr Entry Table[] = {
    {L"Graphics", L"Gr\u00e1ficos", L"Gr\u00e1ficos"},
    {L"Controls", L"Controles", L"Controles"},
    {L"Audio", L"Audio", L"\u00c1udio"},
    {L"Saves", L"Partidas", L"Saves"},
    {L"System", L"Sistema", L"Sistema"},
    {L"PS2 graphics (renderer, resolution, filtering) will be set here. Not connected to the PS2 runtime yet: nothing on this page changes the game.",
     L"Aqu\u00ed se ajustar\u00e1n los gr\u00e1ficos de PS2 (renderizador, resoluci\u00f3n, filtrado). A\u00fan no est\u00e1 conectado al runtime de PS2: nada de esta p\u00e1gina cambia el juego.",
     L"Aqui ficar\u00e3o os gr\u00e1ficos do PS2 (renderizador, resolu\u00e7\u00e3o, filtragem). Ainda n\u00e3o est\u00e1 conectado ao runtime do PS2: nada nesta p\u00e1gina altera o jogo."},
    {L"PS2 controller mapping, deadzones and rumble will be set here. Not connected to the PS2 runtime yet: nothing on this page changes the game.",
     L"Aqu\u00ed se ajustar\u00e1n el mapeo del mando de PS2, las zonas muertas y la vibraci\u00f3n. A\u00fan no est\u00e1 conectado al runtime de PS2: nada de esta p\u00e1gina cambia el juego.",
     L"Aqui ficar\u00e3o o mapeamento do controle do PS2, as zonas mortas e a vibra\u00e7\u00e3o. Ainda n\u00e3o est\u00e1 conectado ao runtime do PS2: nada nesta p\u00e1gina altera o jogo."},
    {L"PS2 volume, latency and audio output will be set here. Not connected to the PS2 runtime yet: nothing on this page changes the game.",
     L"Aqu\u00ed se ajustar\u00e1n el volumen, la latencia y la salida de audio de PS2. A\u00fan no est\u00e1 conectado al runtime de PS2: nada de esta p\u00e1gina cambia el juego.",
     L"Aqui ficar\u00e3o o volume, a lat\u00eancia e a sa\u00edda de \u00e1udio do PS2. Ainda n\u00e3o est\u00e1 conectado ao runtime do PS2: nada nesta p\u00e1gina altera o jogo."},
    {L"PS2 memory cards and save states will be managed here. Not connected to the PS2 runtime yet: nothing on this page changes the game.",
     L"Aqu\u00ed se gestionar\u00e1n las memory cards y los estados guardados de PS2. A\u00fan no est\u00e1 conectado al runtime de PS2: nada de esta p\u00e1gina cambia el juego.",
     L"Aqui ser\u00e3o gerenciados os memory cards e os save states do PS2. Ainda n\u00e3o est\u00e1 conectado ao runtime do PS2: nada nesta p\u00e1gina altera o jogo."},
    {L"PS2 BIOS, region and speed options will be set here. Not connected to the PS2 runtime yet: nothing on this page changes the game.",
     L"Aqu\u00ed se ajustar\u00e1n la BIOS, la regi\u00f3n y la velocidad de PS2. A\u00fan no est\u00e1 conectado al runtime de PS2: nada de esta p\u00e1gina cambia el juego.",
     L"Aqui ficar\u00e3o a BIOS, a regi\u00e3o e a velocidade do PS2. Ainda n\u00e3o est\u00e1 conectado ao runtime do PS2: nada nesta p\u00e1gina altera o jogo."},
    {L"Removing PS2 games is not implemented yet. Nothing was deleted.",
     L"Todav\u00eda no se pueden quitar juegos de PS2. No se elimin\u00f3 nada.",
     L"Ainda n\u00e3o \u00e9 poss\u00edvel remover jogos de PS2. Nada foi exclu\u00eddo."},
};
static_assert(std::size(Table) == static_cast<std::size_t>(Ps2Text::Count),
              "Ps2TextDetail::Table must follow Ps2Text one to one");
} // namespace Ps2TextDetail

/// The text in the current UI language (English for any other).
inline std::wstring_view Ps2Tr(Ps2Text id) {
    const auto index = static_cast<std::size_t>(id);
    if (index >= std::size(Ps2TextDetail::Table)) return {};
    const auto& entry = Ps2TextDetail::Table[index];
    const auto tag = I18n::CurrentUiLanguage().tag;
    if (tag.substr(0, 2) == L"pt") return entry.pt;
    if (tag.substr(0, 2) == L"es") return entry.es;
    return entry.en;
}

} // namespace Jadyx
