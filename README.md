# Dassies!

A Lemmings-style game for the iPad, made for the grandkids. Help the dassies (rock hyraxes) get home to the den with the yellow flag, from the West Coast to the top of Table Mountain.

**Play:** https://dawiepieterse.github.io/dassies/ — open it in Safari on the iPad, then Share → *Add to Home Screen*. After the first visit it works offline.

## Skills
| | Skill | What it does |
|---|---|---|
| ⛏ | Grawer | Digs straight down |
| 🧱 | Bouer | Builds a staircase of 12 planks |
| ⛔ | Keerder | Stands still and turns the others around (tap again to release) |
| 🧗 | Klimmer | Climbs walls (permanent) |
| ☂️ | Valskerm | Floats down long drops (permanent) |
| 👊 | Stamper | Tunnels sideways |

Grey granite can't be dug or bashed.

## Difficulty
- **Maklik** – dassies only get dizzy from long falls; wet ones float back to the start.
- **Normaal** – long falls and water lose dassies; each level has a target.
- **Moeilik** – fewer skills, higher targets and a time limit.

## Levels
18 levels in five worlds: Weskus (1–4), Cederberg (5–8), Karoo (9–12), Kaap (13–15) and Kersfees (16–18, snowy night levels).

## Christmas mode
On by itself from 1 December to 6 January (switch it on or off on the start screen): Santa hats, fairy lights on the entrance and den, Christmas trees and gifts among the plants, snowfall and sleigh-bell sounds.

## Tech
Single-file HTML5 canvas game (320×200 internal, pixel-scaled), fixed 18 Hz simulation, Pointer Events (finger and Apple Pencil, including Pencil hover), Web Audio. Stars are kept in `localStorage`. `sw.js` caches the game for offline play — bump `VERSION` in `sw.js` when `index.html` changes.

### 3D dassie
`dassie.webp` holds every pose of the dassie, rendered from the 3D model in `tools/dassie.cpp`. If it cannot load, the game uses the old pixel art. To rebuild it (needs numpy and pillow):

```
g++ -O3 -march=native -ffast-math -fopenmp tools/dassie.cpp -o /tmp/dassie
cd /tmp && ./dassie && python3 <repo>/tools/pack.py
```
