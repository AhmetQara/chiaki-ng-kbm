<h1 align="center">chiaki-ng KBM</h1>

<p align="center">
  <b>Play PS5 games over Remote Play with a keyboard and mouse on Windows.</b><br>
  An unofficial fork of <a href="https://github.com/chiaki-ng/chiaki-ng">chiaki-ng</a> with mouse look and a key-binding launcher.
</p>

<p align="center">
  <a href="https://github.com/AhmetQara/chiaki-ng-kbm/releases/latest"><img alt="Download the latest release" src="https://img.shields.io/github/v/release/AhmetQara/chiaki-ng-kbm?label=Download&style=for-the-badge&color=2f7cf6"></a>
  <img alt="Windows x64" src="https://img.shields.io/badge/Windows-x64-0078d4?style=for-the-badge&logo=windows&logoColor=white">
  <a href="COPYING"><img alt="License: AGPL v3" src="https://img.shields.io/badge/License-AGPL%20v3-555?style=for-the-badge"></a>
</p>

<p align="center">
  <img src="docs/kbm/demo.gif" alt="GTA VI on PS5 played with keyboard and mouse through chiaki-ng KBM: driving with W and S, then aiming with the mouse and shooting a tanker until it explodes" width="900"><br>
  <sub>GTA VI on a PS5, streamed to a PC and played with keyboard and mouse.</sub>
</p>

<p align="center">
  <img src="docs/kbm/launcher-en.png" alt="KBM Launcher: every action with its PS5 button and key, a DualSense diagram with the bound keys, mouse and stream settings" width="900">
</p>

Not affiliated with Sony Interactive Entertainment, Rockstar Games or the chiaki-ng project.

## How it works

```mermaid
flowchart LR
    KB["⌨️ Keyboard<br>🖱️ Mouse"] --> KBM["chiaki-ng KBM<br>(on your PC)"]
    KBM -- "DualSense buttons<br>and sticks" --> PS5["🎮 PS5"]
    PS5 -- "Remote Play<br>video stream" --> KBM
    KBM --> LS["Lossless Scaling<br>(optional, 60 → 120 fps)"]
    LS --> MON["🖥️ Monitor"]
```

The PS5 sees an ordinary DualSense. chiaki-ng KBM turns your key presses into its buttons and your mouse movement into its right stick, so it works with any game and needs nothing installed on the console.

## Quick start

1. **Download** `chiaki-ng-kbm-…-win_x64.zip` from [Releases](https://github.com/AhmetQara/chiaki-ng-kbm/releases/latest) and extract it anywhere.
   - Every release is built by GitHub Actions from this repository's source ([workflow](.github/workflows/build-windows-kbm.yml)). Nothing in it was built on someone's PC.
2. **Run `KBM Launcher.exe`.** Check the keys, change any you like, and press **START**.
3. **First time only:** in chiaki-ng, register your PS5 the usual way (Settings → PSN login, then the PIN shown on the PS5 under *Settings → System → Remote Play → Link Device*).
   - If you already use chiaki-ng, your registration carries over: both use the same settings.
4. **Connect and play.** Press **F8** any time to turn mouse mode on or off.

## Setting your keys

<img src="docs/kbm/controller.png" alt="DualSense diagram: each button with the keyboard key or mouse button bound to it" width="520" align="right">

- **Click any action** in the list (for example *Run*), then press the key you want. Shift, Ctrl, Alt, Tab and Esc all work.
- **Right-click** an action to remove its key.
- **Same key twice?** If you pick a key that another action already uses, ordinary actions swap. Conflicting special shortcuts are rejected. Vehicle-only shortcuts may share the on-foot Run key (Shift by default).
- **The diagram follows you:** hover an action and its button lights up on the controller.
- **Languages:** English, Türkçe, Español, Português, Français, Deutsch, Русский, 中文 (top right).

<br clear="right">

## Default keys

The defaults follow the default control scheme of GTA VI, with the usual PC keys.

| On foot | Key | PS5 |
|---|---|---|
| Move | **W A S D** | Left stick |
| Look / aim | **Mouse** | Right stick |
| Aim / interact | **Right click** | L2 |
| Shoot | **Left click** | R2 |
| Run | **Shift** | L3 |
| Jump / climb | **Space** | ✕ |
| Crouch | **C** | ○ |
| Interact / enter vehicle | **E** | △ |
| Melee | **R** | ▢ |
| Cover | **Q** | R1 |
| Holster | **Tab** | L1 |
| Look behind | **Middle click** / **B** | R3 |
| Focus mode | **Caps Lock** | L3 + R3 |
| Map | **M** | Touchpad |
| Pause | **Esc** | Options |
| Phone / D-pad | **Arrow keys** | D-pad |
| Confirm / back in menus | **Enter** / **X** | ✕ / ○ |

| In a vehicle (switches on by itself in GTA VI, or press **V**) | Key | PS5 |
|---|---|---|
| Accelerate / brake-reverse | **W** / **S** | R2 / L2 |
| Steer | **A** / **D** | Left stick |
| Shoot | **Left click** | R1 |
| Handbrake | **Space** | ✕ |
| Full throttle boost | **Shift** | R2 at 100% |
| Horn / nitrous | **H** | L3 |
| Throttle hold | **T** | Hold current R2 pressure |
| Toggle live input HUD | **F5** | Local overlay |
| Headlights | **C** | ○ |
| Exit vehicle (also turns vehicle mode off) | **E** | △ |

**Vehicle detection:** in GTA VI, vehicle mode switches itself on when you get in and off when you get out. It reads the adaptive-trigger effects the PS5 sends to the DualSense, which change while you sit in a vehicle. For this, *Trigger Effect Intensity* on the PS5 (Settings → Accessories → Controllers) must not be *Off*. In other games, or if it misses one, press **V**. The vehicle signatures started from the GTA VI profile of [Stickmouse Mapper](https://github.com/tprjd/stickmouse-mapper).

## Driving and mouse profiles

The launcher adds the following settings without replacing saved preferences on an update.
**Defaults** loads the values below; **Save** or **START** applies them for the next client launch.

| Setting | Default | Range |
|---|---:|---|
| Mouse on foot | 15.0 | 0.05–40.0 |
| Mouse in vehicle | 16.0 | 0.05–40.0 |
| Mouse aiming | 20.0 | 0.05–40.0 |
| Deadzone offset | 0.05 | 0.00–0.90 |
| Gas pedal (normal) | 35% | 0–100% |
| Automatic throttle increase | On | On / off |
| Time to full throttle | 4500 ms | 500–10000 ms |
| Smooth throttle increase | On | On / off |
| Brake / reverse | 100% | 1–100% |
| Throttle hold | On | On / off |
| Live input HUD | Hidden at session start | Toggle shortcut |

**Progressive throttle:** holding the forward key (W by default) starts at the configured
pressure and reaches 100% after the selected time. Smooth mode increases it linearly;
with smooth mode off, it changes to 100% at the deadline. Disable automatic increase
to keep the configured pressure. The boost key (Shift by default) immediately supplies
full throttle while accelerating or while throttle hold is active. Releasing boost returns
to the time-dependent or held pressure. On foot, Shift still performs the Run action.
The horn shortcut (H by default) sends L3 only in vehicle mode.

**Throttle hold:** press its shortcut (T by default) while accelerating to latch the current
pressure, then release W. Press it again, brake, use the handbrake, interact/exit a vehicle,
open a menu using Options/PS/touchpad, or switch vehicle mode to cancel it. Deliberate
physical controller input also cancels it. Focus loss, minimization, mouse-mode changes,
local input blocking and session teardown reset it. Cancelling never automatically
re-enables hold; a fresh key press while accelerating is required.

This is **throttle hold, not speed-regulated cruise control**: it holds trigger pressure.
There is no verified vehicle-speed telemetry. It cannot observe an in-game vehicle or
menu transition that produces no relevant input or vehicle-mode change. Brake and
handbrake cancellation refer to L2 and the game's default Cross binding; review these
assumptions for games with different controller layouts. Stick drift below approximately
12.5% is ignored when deciding whether a physical controller has taken over.

**Contextual mouse profiles:** vehicle mode uses the vehicle profile. On foot, L2 from
keyboard, mouse or controller selects the aiming profile; otherwise the on-foot profile
is used. Braking with L2 in a vehicle does not select the aiming profile. Sensitivities
are stick-response multipliers, not degrees or a guaranteed rotation speed. Sliders use
0.05 steps; externally edited values between steps are rounded when explicitly saved.

**Vehicle mode notifications** appear near the top center for 2500 ms after a manual
switch and 900 ms after an automatic switch. Throttle-hold changes use the same style.
**Live input HUD** (F5 by default) shows the final merged R2/L2 pressures, steering,
throttle-hold state and active mouse profile. It repaints at most about 30 times per second.
Both overlays are transparent to input, never request focus and hide when the stream
window loses focus or the session ends. Values describe controller input sent to Remote
Play, not vehicle speed or confirmation that the game applied the input.

The vehicle toggle, boost, horn, throttle hold and HUD shortcuts are editable in the
launcher's existing action list. Hints and overlays show the configured keys. Clear a
shortcut with a right-click to disable it. F8 (mouse mode) and F11 (fullscreen) remain
reserved; existing Ctrl shortcuts in the client still apply. Ambiguous special bindings
are rejected in the launcher; the client disables conflicting registry shortcuts and logs
a warning. The supported contextual overlap is an on-foot Run key and one vehicle-only
shortcut. English and German cover all new messages; other launcher languages use
English fallbacks for these messages. Overlays read the launcher's language on client
startup. After changing language or settings, restart the client.

## Tips

- **In-game camera sensitivity:** set it high, and turn off any camera acceleration. The console only sees stick movement, so the game's own sensitivity is the top speed; the launcher's *Sensitivity* sets how far the mouse pushes the stick.
- **In-game deadzone:** set it low, then lower the launcher's *Deadzone offset* to match (for example 0.05–0.10).
- **Smoother picture:** stream at 60 fps and use frame generation such as [Lossless Scaling](https://store.steampowered.com/app/993090/Lossless_Scaling/) (LSFG, ×2) on the chiaki-ng window for 120 fps.
- **Wired network:** connect the PS5 and the PC with cables if you can. It makes the biggest difference to latency.

<details>
<summary>Launcher in Turkish (screenshot)</summary>
<br>
<img src="docs/kbm/launcher-tr.png" alt="KBM Launcher in Turkish" width="900">
</details>

## Building

From an MSYS2 MINGW64 shell with the packages listed in the [workflow](.github/workflows/build-windows-kbm.yml):

```bash
scripts/build-windows-kbm.sh
```

The output goes to `dist/chiaki-ng-kbm`. Existing output directories are never overwritten;
pass a new directory to create a separate preview:

```bash
scripts/build-windows-kbm.sh "$(pwd)/dist/chiaki-ng-kbm-v5-pr-preview"
```

Driving policy and key-name checks run alongside the existing native tests:

```bash
cmake --build build --target chiaki-unit chiaki-kbm-unit chiaki-kbm-keybindings
ctest --test-dir build --output-on-failure
python3 scripts/generate-kbm-translations.py --check
```

On Windows, run `scripts/test-kbm-launcher.ps1` in PowerShell to check the actual launcher
against a temporary registry root. The test never writes to the real Chiaki settings.
The checked-in overlay header is generated from `kbm-launcher/Strings.cs`; after editing
its `overlay_*` entries, run `python3 scripts/generate-kbm-translations.py`.
No extra runtime translation files are required.

## Support the project

If chiaki-ng KBM makes your games better, you can support its development:

<p>
  <a href="https://github.com/sponsors/AhmetQara"><img alt="Sponsor me on GitHub" src="docs/kbm/sponsor-button.png" width="180"></a>
  &nbsp;&nbsp;
  <a href="https://buymeacoffee.com/ahmetqara"><img alt="Buy me a coffee" src="docs/kbm/buymeacoffee.png" width="180"></a>
</p>

Giving the repository a **star** also helps: it makes it easier for other players to find.

Found a bug or want a layout for another game? [Open an issue](https://github.com/AhmetQara/chiaki-ng-kbm/issues/new/choose); a screenshot of the game's controller settings is all a new layout needs.

This fork is built on [chiaki-ng](https://github.com/chiaki-ng/chiaki-ng) by streetpea and its contributors.

## License

chiaki-ng is licensed under the GNU AGPL v3 with an OpenSSL exception (see [COPYING](COPYING)), and so is this fork. The source for every release is this repository. The original chiaki-ng README is in [README-chiaki-ng.md](README-chiaki-ng.md).
