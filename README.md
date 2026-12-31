# P5R Stream

An unofficial build of [Moonlight for iOS](https://github.com/moonlight-stream/moonlight-ios) with mobile-style touch controls for Persona 5 Royal. It works with Apollo and Sunshine. Fan project, not affiliated with Atlus, Sega or Moonlight.

This repo holds only the changes (`p5r-controls.patch`). GitHub Actions downloads Moonlight at a fixed commit, applies the patch and builds an unsigned IPA.

## Install

1. Push to `main`, or run **Actions > Build IPA > Run workflow**.
2. Download `P5R-Stream.ipa` from **Releases**.
3. Sideload it with Sideloadly, AltStore or SideStore.
4. In the app's settings use **Touch Mode: Touchpad** and **On-Screen Controls: Auto** or **Full**. Auto hides the controls while a controller, keyboard or mouse is connected.

It has its own bundle ID, so it installs next to the normal Moonlight. You have to pair it with your PC again.

## Controls

| Screen | Gestures |
|---|---|
| Explore | Left side: movement stick. Right side: swipe to turn the camera, double tap for B. Dash stays on until you tap it again. Menu also switches to the Menu screen. |
| Battle | Swipe sideways for targets, up or down for lists. |
| Talk | Tap for the next line, swipe for choices. |
| Menu | Swipe to move, OK to confirm. |

Hold the X at the top for a second to leave the stream.

## Changing things

Positions, sizes, labels and button mappings are the tables at the top of `P5RCore.c`, and camera speed and swipe distance are the constants above them. Edit them in a patched Moonlight checkout, then export the patch again with `git add -A && git diff --cached --binary`.

## License

GPLv3, like Moonlight. See `LICENSE.txt`.
