# P5R Stream

Mobile-style touch controls for playing Persona 5 Royal from your PC on an iPhone. Fan project, not affiliated with Atlus, Sega, Moonlight or Nightjar.

There are two apps with the same controls:

| App | Based on | Pick it for |
|---|---|---|
| **P5R Stream** (`P5R-Stream.ipa`) | [Moonlight for iOS](https://github.com/moonlight-stream/moonlight-ios) | A small app just for this game |
| **Nightjar P5R** (`Nightjar-P5R.ipa`) | [Nightjar](https://github.com/RamazanKara/nightjar) | Every game, with the P5R controls where they belong |

Both work with Apollo, Sunshine, Vibepollo and Rubylight. This repo holds only the changes. GitHub Actions downloads each app at a fixed commit, applies the patch and builds an IPA.

## Install

1. Download an IPA from **Releases**.
2. Sideload it with iloader, Sideloadly, AltStore or SideStore, and pair it with your PC.
3. Turn the controls on:
   - **P5R Stream:** in Settings use **Touch Mode: Touchpad** and **On-Screen Controls: Auto**.
   - **Nightjar P5R:** turn on **On-screen controls** in the settings or the Control Center. The P5R controls come up by themselves when the game's name says Persona 5 or P5R. In a stream of the desktop or Steam, tap **P5R** at the top. **PAD** goes back to the normal gamepad.

## Controls

| Screen | Gestures |
|---|---|
| Explore | Left side: movement stick. Right side: drag to turn the camera, hold to keep turning, double tap for B. Dash stays on until you tap it again. |
| Map | Opens with the Map button and moves the buttons off the map. Close goes back to exploring. |
| Battle | Swipe sideways for targets, up or down for lists. |
| Talk | Tap for the next line, swipe or use the arrows for choices. |
| Menu | Swipe or use the arrows. Hold an arrow to scroll fast. |

- Tap the open tab again to hide all buttons. Tap it once more to bring them back.
- In P5R Stream, hold the X at the top for a second to leave. In Nightjar, the dots open the Control Center.

## Changing things

Positions, sizes, labels and button mappings are the tables at the top of `P5RCore.c`, and camera and swipe tuning are the constants above them. Both patches contain the same file. Edit it in a patched checkout, then export the patch again with `git add -A && git diff --cached --binary`.

## License

GPLv3, like Moonlight and Nightjar. See `LICENSE.txt`.
