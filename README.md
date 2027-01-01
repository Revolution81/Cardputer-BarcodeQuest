# Barcode Quest · Six Worlds

Scan a barcode to summon a champion. All 48 fighters and 30 stages work offline.

![Campaign and team battles](League.png)

![Triple Threat attacks](Meltdown.gif)

![A battle from each world](Six-Worlds.png)

![BarcodeDex, Fusion Forge, shiny and evolved champions](BarcodeDex.png)

![BurgWyrm, including the evolved champion and battle](BurgWyrm.png)

![Signature fusions and evolutions](Signature.png)

[Artwork and signature recipes](art/forge/README.md)

## Wireless duels

On a champion's profile press **W**. Both players open this screen, press **Enter** when the rival appears, and pick with **A/S/D** on their own device. Picks stay hidden. Best of three, base stats, no XP, like the shared-keyboard duel. No internet is needed, only the same Wi-Fi.

- **Two Cardputers**: they find each other. A Zero and an ADV can duel too.
- **Zero and a phone**: open the address shown on the Zero in the phone's browser (for example `http://192.168.43.120:8000`) and type the 4-digit code. The phone can type a code, photograph a barcode, or roll a random one. A phone hotspot works: connect the Zero to it. Hotel and cafe Wi-Fi often blocks devices from seeing each other.
- **ADV**: put your Wi-Fi name and password on two lines in `bq/wifi.txt` on the microSD card. Without it, the ADV joins or starts a network named BARCODEQUEST (password ECLIPSE8), and the other device joins that.

## World Campaign and team battles

On a solo champion’s profile, press **C** to enter the campaign. Beat six world bosses in order, then face Totality. Each victory saves your place. Use **A/D** to revisit earlier bosses and **Enter** to fight.

- **3** opens team selection. Discover three species, pick two allies with **A/D** and **Enter**, then face three computer opponents. During a turn, press **1** or **2** to swap. Your opponent gets a free attack. Knockouts trigger a free replacement. All three allies earn XP when the match ends.
- **E** opens training. Striker adds attack and speed, Guardian adds defense and health. Training bonuses apply at levels 3 and 6. Switch paths freely. **A/D** moves between the three paths. The third, Mystic, makes specials stronger. Each path has its own name and effects, and fully evolved creatures wear a crown. Twelve Guardians have their own bodies.
- There are 12 gear items. Each campaign boss drops one. Ordinary wins sometimes drop another, and clearing the tower or a full daily set always does until you own them all. Press **G** in training to cycle through your gear and the unequipped option. One item applies to your solo team. Two-player battles ignore upgrades.
- From the title, press **F** for FusionDex. **A/D** browses, **W** skips ten, **E** skips a hundred, **S** finds a new recipe you can make and **Enter** opens the Forge. A silhouette becomes a permanent entry when you fuse. Existing active recipes are credited when loading a previous save.
- Each world has a legendary form with about a 1 in 512 chance per distinct code. **L** at the title recalls the latest one in that world. Unlink to see its legendary form. Legendary specials grant a low-health damage boost, healing, a free gem, gem drain, armor penetration or growing damage in world order.

Back up saves before upgrading. The expanded collection imports the previous 2,308-byte Dex. Earlier builds cannot load the expanded Dex.

**Daily challenges**: press **D** on the title for three tasks. Each gives 2 XP, all three give new gear, and finishing sets on three days in a row earns the Crown. A new set starts at midnight. The ADV has no clock, so a finished set is replaced the next time it starts.

## BarcodeDex and solo progression

Press **B** on the title screen to browse 48 species. Use **A/D** to move, **W** or **1–6** to change worlds, **S** to toggle a collected shiny, and **Enter** to play. Silhouettes are undiscovered. Older discoveries without a saved champion need one more scan. The Dex keeps the most trained champion and the first shiny per species. The separate roster still holds 24 recent champions per world.

- **Levels** follow each barcode in its own world. Finish a solo battle for 3 XP on a win or 1 XP on a loss. Each 6 XP increases the level, up to level 10. The gold meter fills toward your next level. Leaving early earns nothing.
- **Evolution** happens automatically at levels 3 and 6. Each form has a new name and stat bonuses. All eight Everyday Mayhem creatures and the T. rex have two new full-body sprites each. Other species change color and sparkle. Try training the coffee cup into Brewbot and Lavabrew.
- **Shinies** have an alternate palette and animated sparkles. Each barcode has about a 1 in 64 chance per world. Repeating that code gives the same result. Shininess is independent of rarity.
- **Fusion** opens with **F** on a solo champion profile. Pick a discovery from another world with **A/D**, or press **S** to cycle through the original 143 classic recipes you can make. Press **Enter** to fuse. All 960 pairs have their own name and move. Every pair has a complete illustration shared by both orders. The lead still determines your stats. A fusion keeps its artwork when the lead evolves. Your special gains power and the partner's attack sound. It uses the stronger element against the rival. Press **F**, then **U** to unlink. Both creatures keep their experience.
- **Two-player duels** use base stats and award no XP. Both players can still show off shinies.

Try **BurgerSaurus**. Choose Jurassic Chaos with **W 6** and summon **1007**. Return home with Esc, choose Everyday Mayhem with **W 2**, and summon **1001**. Press **F**, choose T. rex and press **Enter**. Earn three gems, then use **S** for Burger Blitz.

The archive stores 240 training records. When full, it can reuse a record only if that champion is outside both the roster and Dex. The original save format and barcode rolls are unchanged.

## Choose a world

Press **W** at the title, then **1–6**. You can also preview with **A/D** and confirm with **Enter**. **M** cycles through the worlds. Choose again at the empty rival prompt to change just the opponent. Try a coffee cup against a T. rex by choosing world 2, entering 1007, confirming your fighter, then choosing world 6 and entering 1007 again.

| Key | World | 1007 | 1001 |
| --- | --- | --- | --- |
| 1 | Eclipse Keep | Knight | Dragon |
| 2 | Everyday Mayhem | Coffee cup | Burger |
| 3 | Farmageddon | Rooster | Tractor |
| 4 | Ocean Oddities | Shark | Crab |
| 5 | Cyber City | Robot | Toaster |
| 6 | Jurassic Chaos | T. rex | Triceratops |

Each world has eight fighters, five stages and a separate roster of 24 champions. Press **R** at the title to see the current roster or **T** at the empty rival prompt to start a solo run.

## Everyday Mayhem

Try a boxing coffee mug against a cheeseburger. On the empty rival screen, press **M** to change only your opponent’s world. Use **321** in Eclipse Keep to fight a dragon. Press **T** for the five-stop solo run through the diner, orchard, store, sunset market and county fair.

| Offline code | Fighter | Special |
| --- | --- | --- |
| 1007 | Coffee cup | Espresso Blast |
| 1001 | Cheeseburger | Patty Slam |
| 1005 | Chips | Salt Storm |
| 1003 | Soda | Fizz Cannon |
| 1002 | Milk | Calcium Cannon |
| 1000 | Toilet roll | Unravel |
| 1015 | Hot sauce | Scoville Strike |
| 1011 | Banana | Slipstream |

Codes generate the same base stats in all six worlds. The Zero can optionally use [Open Food Facts](https://world.openfoodfacts.org/) to match real grocery categories. Press **O**, then **Y** on the Mayhem title to send eligible numeric product codes for this session. Matches change a fighter’s form and sound without changing stats. See the [Zero guide](BarcodeQuest-Zero/README.md) for privacy and caching details.

## The Eclipse Keep

![Title screen and five tower battles](EclipseKeep.png)

## Choose your device

| Device | Scanner | Download | Setup |
| --- | --- | --- | --- |
| Cardputer ADV · 240×135 | M5Stack U173 over Grove I²C | [ADV firmware and source](https://github.com/Revolution81/Cardputer-BarcodeQuest/raw/refs/heads/zero-dev/downloads/BarcodeQuest-ADV-U173.zip) | [ADV instructions](BarcodeQuest-ADV/README.md) |
| Cardputer Zero · 320×170 | Built-in IMX219 camera | [Zero game and installer](https://github.com/Revolution81/Cardputer-BarcodeQuest/raw/refs/heads/zero-dev/downloads/BarcodeQuest-Zero-Camera.zip) | [Zero instructions](BarcodeQuest-Zero/README.md) |

**ADV owners** — Use [ADV-U173-app.bin](BarcodeQuest-ADV/ADV-U173-app.bin) only with a compatible loader and a slot of at least 2,889,760 bytes. This build uses Huge APP (3 MB). The merged image is for standalone installation and can overwrite your launcher and saves. Back up first.

**Zero owners** — Follow the [Zero instructions](BarcodeQuest-Zero/README.md) to install with git. That adds home screen icons for playing and updating. The Lite model lacks the built-in camera.

**Desktop** — [Download the standalone game](https://github.com/Revolution81/Cardputer-BarcodeQuest/raw/refs/heads/zero-dev/web/EclipseKeep.html) and open it locally. Use typed digits or a keyboard-style scanner. This edition runs offline.

## Combat sounds

Each creature has a distinct attack. Specials add fire, water, wood or lightning. Critical hits and shield blocks have separate impact sounds. All samples play offline. The Zero needs no additional packages for sound.

[Listen to the eight attacks and four specials](Attacks.wav) · Knight, Dragon, Slime, Ghost, Lion, Wyrm, Maw, Raven, then Fire, Water, Wood and Volt.

## First battle

Open the [test sheet](BarcodeQuest-ADV/Scanner-test.png) on a second screen. Cover one code at a time. Press Enter at the title, then Enter at the empty prompt to scan. In Eclipse Keep, try 1234 for Loga, a rare Wood wyrm. Confirm the profile and scan 321 for a Fire dragon. Typed digits also work. Leading zeroes matter.

| Key | Action |
| --- | --- |
| A / D | Attack or guard. Both earn one gem. Guard goes first and halves damage. |
| S | Spend three gems on a double-strength special. |
| T | Start the tower at the empty rival prompt. |
| X | Random fighter at an empty scan prompt. |
| 2 | At the title, start a two-player duel: A/S/D against J/K/L, best of three. |
| R / H / C | At the title, open the roster, view the guide or switch palettes. |
| Esc or backtick | Go back. Leaving a fight ends the run. |

Fire beats Wood, Wood beats Volt, Volt beats Water, and Water beats Fire. Your last 24 champions are saved locally.

## Development

The handheld folders are self-contained. Keep both copies of engine.h in sync. The browser uses the ADV engine. See the device guides for dependencies and build settings. [Checksums](SHA256SUMS) cover the downloadable packages, firmware and browser game.

- Run `python3 art/worlds.py` with ImageMagick to generate worlds.h for the four newest worlds. Keep worldfx.h identical on both devices. Run `python3 art/pantry.py` with ImageMagick to regenerate each indexed pantry.h. Keep foodfx.h identical on both handhelds. All six rosters retain the original Save layout. Rebuild the ADV binaries and its ZIP before running `bash tests/package.sh`.
- Source illustrations, resized sprites and background images are in [art](art). Run `bash art/pack.sh` and `python3 art/compile.py` with ImageMagick to regenerate both RGB565 headers.
- For the browser build, install the Python package ziglang 0.13.0 and run `cd web && bash wasm.sh`.
- Run `bash tests/check.sh` from the root with g++, Python 3, pygame, NumPy, qrcode, Pillow and zxing-cpp. This exercises both screen sizes, simulated battles, code handling and the Zero decoder with simulated camera frames.

The ADV firmware compiled with the ESP32 toolchain. This six-world update still needs physical testing on both handhelds.

Working on this project? Start with [HANDOFF.md](HANDOFF.md).
