# SoH Redemake Android

A custom Android port of Ship of Harkinian with native touchscreen controls,
a redesigned pause menu and HUD, and addon gameplay features.

## Base and credits

- Ship of Harkinian by [Harbour Masters](https://github.com/HarbourMasters/Shipwright)
- Android ports base by [linkzenic](https://github.com/linkzenic/Shipwright-Ports)
  (9.3.2-ports.3), including the Wind Waker style HUD
- libultraship and Torch by their respective upstream projects
- ReDemake gameplay (pause menu, Modern Item Switching, microphone ocarina,
  Music Notebook, third-person aim) by
  [BluetufieBugado](https://github.com/BluetufieBugado/Shipwright-ReDemake),
  ported to Android on this branch (`build/gameplay-redemake`); the
  libultraship submodule points at
  [BluetufieBugado/libultraship-ReDemake](https://github.com/BluetufieBugado/libultraship-ReDemake)
  (branch `redemake`), pinned to the proven Android commit until its
  experimental DirectX11 graphics work is ported safely to OpenGL ES
- Pause menu font atlas generated from Lora (SIL Open Font License)

This project does not include any copyrighted assets. You are required to
provide a supported copy of the game.

## Structure

- `main` — clean base
- Topic branches (`build/...`, `general/...`, `graphics/...`) — one feature
  area per branch, merged after a green build and on-device testing

## ReDemake gameplay (`build/gameplay-redemake`)

Package `com.raynnch.soh`, data folder `/storage/emulated/0/SOHR/`
(existing `/SOH` data is copied over once, without overwriting).

One-tap setup: **Settings > Touch Controls > Apply ReDemake Profile**
(touch layout `redemake`, tabbed/Glass pause, Quest Journal, Modern Item
Switching; Undo restores the previous settings). Gamepad:
**ReDemake > Controls > Gamepad Layout Preset > Apply Remake Gamepad
Layout**. The full guide also lives in game under **ReDemake > Controls**.

### Binding (gamepad preset and `redemake` touch layout, identical)

| Function | Xbox / touch | N64 |
|---|---|---|
| Attack (sort carousel while open) | Y | B |
| Jump | X | C-Down |
| Action / talk / roll | A | A |
| Sheath weapon | B | L |
| Shield | Back | R |
| Target (shield raised too) | LT | Z |
| Carousel / previous item (hold) | LB | C-Left |
| Carousel / next item (hold) | RB | C-Right |
| Use focused item | RT | C-Up |
| Call Navi | D-Pad up | D-Pad up |
| Free item slots | D-Pad left/down/right | D-Pad |
| Pause | Start | Start |

Touch button positions are an Android design decision (the ReDemake
source is PC-only and has no touchscreen layout); the bindings above are
exactly the source preset. Buttons can be reassigned under
Settings > Touch Controls > Touch Button Assignments.

### How it plays

- The focused item sits in the top-right corner; hold LB/RB to open the
  item carousel (the world pauses), tap LB/RB or D-Pad left/right to
  pick, release to close, RT uses the item. Y sorts Default/By Type.
- Pause (Items / Equipment / Quest / Map + Save/Load): tap tabs, items
  and equipment directly; OK confirms/equips, Back goes back or closes.
  On the Map page the sidebar is **Save, Load, Journal, Settings**;
  Journal lists the main quest, side quests and ocarina songs.
- Ocarina: D-Pad down opens the Music Notebook (D-Pad left/right pick a
  song, LT/Z listens), Back puts the ocarina away, and the microphone
  ocarina (ReDemake > Ocarina) lets you play by humming/playing along.
- Third-person aim with reticle for bow/slingshot/hookshot
  (ReDemake > Third Person Aim).
