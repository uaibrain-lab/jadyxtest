// SPDX-FileCopyrightText: Copyright 2026 Jadyx Project
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

// The selected game's management tabs. Selecting a category activates its pane directly;
// Down moves into the pane; its hero can fold while both navigation bars remain visible.

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <utility>

#include "jadyx/i18n/localization.h"
#include "jadyx/library/game_library.h"
#include "jadyx/library/ps2_menu_text.h"
#include "jadyx/ui/ui_icon.h"

namespace Jadyx {

/// Pulse's pane shows the kept session and Remove's what deleting the game takes with it. Both
/// act in place and only on a second confirmation. Graphics' pane holds the game's own graphics
/// settings (graphics_page.h), changed in place like Settings > Graphics.
///
/// The Ps2* options are the PS2 menu's own pages. They are separate values on purpose: Graphics,
/// Remove and the rest above are bound to Switch data (title ids, Eden graphics, Eden saves) and
/// must never run for a PS2 game. Every Ps2* page is a placeholder until the PS2 runtime bridge
/// exposes the matching settings (see ps2_menu_text.h): it changes nothing and says so.
enum class GameOption : std::uint8_t {
    Cheats, Mods, Updates, Dlc, Pulse, Remove, Graphics, Favorite,
    Ps2Graphics, Ps2Controls, Ps2Audio, Ps2Saves, Ps2System, Ps2Remove
};

/// Which set of options a game gets, chosen by what the file is (not only "is it foreign").
enum class GameOptionsProfile : std::uint8_t {
    Switch,  ///< Eden games: the full managers.
    Foreign, ///< Other foreign media (Xbox 360, undecided ISO): Favorite only, as before.
    PS2,     ///< GamePlatform::PS2: the PS2 menu.
};

inline GameOptionsProfile GameOptionsProfileFor(MediaKind kind) {
    if (kind == MediaKind::PS2Disc) return GameOptionsProfile::PS2;
    return IsForeignMedia(kind) ? GameOptionsProfile::Foreign : GameOptionsProfile::Switch;
}

/// The options shown, in order.
inline std::span<const GameOption> GameOptions(GameOptionsProfile profile = GameOptionsProfile::Switch) {
    static constexpr std::array foreign_options{GameOption::Favorite};
    // Pulse and Favorite are the existing panes. Pulse reads the Switch session store, which is
    // always empty for PS2 media today (RefreshPulse clears it): the pane says "no session" until
    // the bridge maps the PS2 resume state onto it.
    static constexpr std::array ps2_options{GameOption::Ps2Graphics, GameOption::Ps2Controls,
                                            GameOption::Ps2Audio, GameOption::Ps2Saves,
                                            GameOption::Ps2System, GameOption::Pulse,
                                            GameOption::Favorite, GameOption::Ps2Remove};
    static constexpr std::array options{GameOption::Mods, GameOption::Cheats, GameOption::Updates,
                                        GameOption::Dlc, GameOption::Graphics, GameOption::Pulse,
                                        GameOption::Remove};
    switch (profile) {
    case GameOptionsProfile::Foreign: return foreign_options;
    case GameOptionsProfile::PS2: return ps2_options;
    case GameOptionsProfile::Switch: break;
    }
    return options;
}

/// The PS2 menu's own pages (placeholders for now, never a manager and never a discard).
inline bool GameOptionIsPs2Page(GameOption option) {
    return option == GameOption::Ps2Graphics || option == GameOption::Ps2Controls ||
           option == GameOption::Ps2Audio || option == GameOption::Ps2Saves ||
           option == GameOption::Ps2System || option == GameOption::Ps2Remove;
}

/// False for the panes that act in place (with a second press) instead of opening a manager.
inline bool GameOptionHasManager(GameOption option) {
    return option != GameOption::Pulse && option != GameOption::Remove && option != GameOption::Graphics &&
           option != GameOption::Favorite && !GameOptionIsPs2Page(option);
}

/// A tab's label: a catalog text, or one of the PS2 menu's own (ps2_menu_text.h). Convertible
/// from either, and read with Tr() like any catalog text.
struct GameOptionLabel {
    I18n::Text text{};
    bool ps2{};
    Ps2Text ps2_text{};
    GameOptionLabel(I18n::Text value) : text(value) {}
    GameOptionLabel(Ps2Text value) : ps2(true), ps2_text(value) {}
};

/// Found by argument-dependent lookup next to I18n::Tr, so existing Tr(GameOptionTitle(...)) calls
/// keep working for both kinds of label.
inline std::wstring_view Tr(const GameOptionLabel& label) {
    return label.ps2 ? Ps2Tr(label.ps2_text) : I18n::Tr(label.text);
}

inline GameOptionLabel GameOptionTitle(GameOption option) {
    switch (option) {
    case GameOption::Updates: return I18n::Text::ContentUpdates;
    case GameOption::Dlc: return I18n::Text::ContentDlc;
    case GameOption::Cheats: return I18n::Text::CheatsTitle;
    case GameOption::Mods: return I18n::Text::ModsTitle;
    case GameOption::Pulse: return I18n::Text::PulseSession;
    case GameOption::Remove: return I18n::Text::GameRemove;
    case GameOption::Graphics: return I18n::Text::Graphics;
    case GameOption::Favorite: return I18n::Text::FilterPinned;
    case GameOption::Ps2Graphics: return Ps2Text::TitleGraphics;
    case GameOption::Ps2Controls: return Ps2Text::TitleControls;
    case GameOption::Ps2Audio: return Ps2Text::TitleAudio;
    case GameOption::Ps2Saves: return Ps2Text::TitleSaves;
    case GameOption::Ps2System: return Ps2Text::TitleSystem;
    case GameOption::Ps2Remove: return I18n::Text::GameRemove;
    }
    return I18n::Text::CheatsTitle;
}

inline GameOptionLabel GameOptionHint(GameOption option) {
    switch (option) {
    case GameOption::Updates:
    case GameOption::Dlc: return I18n::Text::ContentCategoryHint;
    case GameOption::Cheats: return I18n::Text::CheatsHint;
    case GameOption::Mods: return I18n::Text::ModsHint;
    case GameOption::Pulse: return I18n::Text::PulseNone;
    case GameOption::Remove: return I18n::Text::GameRemoveHint;
    case GameOption::Graphics: return I18n::Text::GameGraphicsHint;
    case GameOption::Favorite: return I18n::Text::Pin;
    case GameOption::Ps2Graphics: return Ps2Text::HintGraphics;
    case GameOption::Ps2Controls: return Ps2Text::HintControls;
    case GameOption::Ps2Audio: return Ps2Text::HintAudio;
    case GameOption::Ps2Saves: return Ps2Text::HintSaves;
    case GameOption::Ps2System: return Ps2Text::HintSystem;
    case GameOption::Ps2Remove: return Ps2Text::RemoveUnavailable;
    }
    return I18n::Text::CheatsHint;
}

inline UiIcon GameOptionIcon(GameOption option) {
    switch (option) {
    case GameOption::Updates:
    case GameOption::Dlc: return UiIcon::Folder;
    case GameOption::Cheats: return UiIcon::Cheats;
    case GameOption::Mods: return UiIcon::Mods;
    case GameOption::Pulse: return UiIcon::Archive;
    case GameOption::Remove: return UiIcon::Remove;
    case GameOption::Graphics: return UiIcon::Display;
    case GameOption::Favorite: return UiIcon::Settings;
    case GameOption::Ps2Graphics: return UiIcon::Display;
    case GameOption::Ps2Controls: return UiIcon::Controller;
    case GameOption::Ps2Audio: return UiIcon::Settings;
    case GameOption::Ps2Saves: return UiIcon::Cache;
    case GameOption::Ps2System: return UiIcon::Firmware;
    case GameOption::Ps2Remove: return UiIcon::Remove;
    }
    return UiIcon::Settings;
}

enum class GameOptionsFocus : std::uint8_t { Sections, ManagerTabs, Content };

struct GameOptionsPage {
    bool open{};
    std::size_t game{};     ///< The library entry the options are for.
    std::size_t selected{}; ///< Active category in GameOptions().
    std::optional<GameOption> page; ///< Selected manager; Pulse has its own pane in the shell.
    bool confirm_discard{}; ///< A was pressed once on Pulse or Remove; a second press acts.
    bool discard{};         ///< Confirmed: the library discards the session or deletes the game.
    /// The pane below the bars: LB/RB switch sections and LT/RT the manager's tabs, so the
    /// stick and the d-pad only move inside the pane. A pointer can still focus a bar.
    GameOptionsFocus focus{GameOptionsFocus::Content};
    bool activate{true};    ///< The coordinator initializes the selected manager once.
    /// Which options this game gets. Historically named `foreign` (a bool); it now carries the
    /// whole profile, so Foreign and PS2 never open Switch-specific managers. The name stays so
    /// existing readers (GameOptions(page.foreign)) keep compiling.
    GameOptionsProfile foreign{GameOptionsProfile::Switch};
};

inline void SelectGameOption(GameOptionsPage& options, std::size_t index) {
    if (index >= GameOptions(options.foreign).size()) return;
    options.selected = index;
    options.page = GameOptionHasManager(GameOptions(options.foreign)[index]) ? std::optional{GameOptions(options.foreign)[index]} :
                   std::nullopt;
    options.confirm_discard = options.discard = false;
    options.focus = GameOptionsFocus::Content;
    options.activate = true;
}

/// Navigation has three explicit levels; entering one never recreates its manager.
inline void EnterGameOptionsPane(GameOptionsPage& options, bool has_tabs) {
    options.confirm_discard = false;
    options.focus = options.focus == GameOptionsFocus::Sections && has_tabs ?
        GameOptionsFocus::ManagerTabs : GameOptionsFocus::Content;
}

inline void LeaveGameOptionsPane(GameOptionsPage& options, bool has_tabs) {
    options.confirm_discard = false;
    options.focus = options.focus == GameOptionsFocus::Content && has_tabs ?
        GameOptionsFocus::ManagerTabs : GameOptionsFocus::Sections;
}

enum class GameOptionsInput : std::uint8_t { Up, Down, Confirm, Back };

/// Pure tab/pane navigation; managers handle their own content inputs.
inline void HandleGameOptionsInput(GameOptionsPage& options, GameOptionsInput input) {
    const std::size_t count = GameOptions(options.foreign).size();
    const bool confirming = std::exchange(options.confirm_discard, false);
    switch (input) {
    case GameOptionsInput::Up:
        SelectGameOption(options, (options.selected + count - 1) % count);
        break;
    case GameOptionsInput::Down:
        SelectGameOption(options, (options.selected + 1) % count);
        break;
    case GameOptionsInput::Confirm:
        if (GameOptions(options.foreign)[options.selected] == GameOption::Graphics ||
            GameOptions(options.foreign)[options.selected] == GameOption::Favorite ||
            GameOptionIsPs2Page(GameOptions(options.foreign)[options.selected])) break; // Pane-specific actions.
        if (!GameOptionHasManager(GameOptions(options.foreign)[options.selected])) {
            options.confirm_discard = !confirming;
            options.discard = confirming;
            break;
        }
        EnterGameOptionsPane(options, false);
        break;
    case GameOptionsInput::Back:
        options.open = false;
        break;
    }
}

/// Geometry shared by the canvas and pointer hit tests (1280x720 layout units).
/// The game's line (cover, title, developer, version, build) folds away while the content has
/// the focus; the two tab bars move up with it and stay in sight.
struct GameOptionsLayout {
    static constexpr float GlobalHeaderBottom = 94;
    static constexpr float HeroTop = 100, HeroHeight = 48, HeroClipBottom = 152;
    static constexpr float SectionsTop = 156, SectionsHeight = 44;
    static constexpr float HeroCollapse = HeroClipBottom - GlobalHeaderBottom;
    static constexpr float BodyTop = 210, ListBottom = 620, GridBottom = 656;
    /// One or two lines about the selection, then a hairline and the button prompts.
    static constexpr float Status = 626, FooterLine = 664, Footer = 676;
};

} // namespace Jadyx
