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
15 levels in four worlds: Weskus (1–4), Cederberg (5–8), Karoo (9–12) and Kaap (13–15).

## Tech
Single-file HTML5 canvas game (320×200 internal, pixel-scaled), fixed 18 Hz simulation, Pointer Events (finger and Apple Pencil, including Pencil hover), Web Audio. Stars are kept in `localStorage`. `sw.js` caches the game for offline play — bump `VERSION` in `sw.js` when `index.html` changes.
