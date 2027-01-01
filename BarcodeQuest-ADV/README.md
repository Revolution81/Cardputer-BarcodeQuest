# Barcode Quest • Cardputer ADV with U173

This ESP32-S3 edition uses the M5Stack Unit QRCode U173 (STM32F030). Set the side switch to I2C and connect the unit to the Grove port before starting. The sketch uses Wire, GPIO 2 SDA, GPIO 1 SCL, 100 kHz and factory address 0x21.

## Install

Back up your current firmware and saves. For a normal Arduino upload open BarcodeQuestADV/BarcodeQuestADV.ino with engine.h, combat.h, forge.h, league.h, art240.h, pantry.h, foodfx.h, worlds.h and worldfx.h in the same folder. Select Huge APP (3 MB, no OTA) under Partition Scheme. Use the M5Cardputer board, Espressif esp32 3.3.5, M5Cardputer 1.1.1, M5Unified and M5GFX 0.3.1, and M5UnitQRCode 1.0.0.

The compiled images are alternatives. Choose only one.

- ADV-U173-app.bin is the application for a compatible app loader with an app slot of at least 2,889,760 bytes. Check the slot size before installing. M5Launcher compatibility has not been verified. Do not write this image at address 0.
- ADV-U173-merged.bin is for a standalone installation at address 0x0. It replaces the bootloader and partition table and can erase the launcher and saves. With esptool 5, substitute your actual serial port for COM5.

    python -m esptool --chip esp32s3 --port COM5 write-flash 0x0 ADV-U173-merged.bin

## microSD card

Copy the `bq` folder from `sdcard/` to the top of a FAT32 card, so the card has `/bq/art.bin` (6.3 MB). Replace the previous art.bin when updating the firmware. This file holds all 960 fusions, evolved bodies and boss art. Keep any existing wifi.txt on the card. The game also runs without the card: fusions are then drawn from their two parents, and bosses use recolored creatures.

## Scan

Press Enter on the title, then Enter at the empty champion prompt to trigger the U173. Aim it at one code. Press Enter again to cancel. The scan times out after 12 seconds. If the scanner fails, check the switch, cable and address, then retry. Press Enter on your champion profile to reach the rival prompt and Enter again to scan the rival. Press C on the title to switch between four greens and full color.

The firmware was compiled with the real libraries. Physical scanning, display, keyboard, sound and save behavior still need device testing.

Hardware reference https://docs.m5stack.com/en/unit/Unit_QRCode

## First battle

Open Scanner-test.png on another screen or print it. Cover one code at a time. Scan 1234 for Loga, a rare Wood wyrm with 136 HP. Then scan 321 for your opponent. Typed digits followed by Enter also work. Leading zeros matter. Both editions use the same generator for identical bytes. Use short text codes of up to 96 bytes without embedded NULs. Trailing CR/LF are removed.

A attacks. D guards first and halves incoming damage. Each adds one gem. S spends three gems for a special. T at the empty rival prompt starts the five-floor tower. X rolls a random fighter. R at the title recalls your 24 most recent champions. H opens the guide. Esc or backtick goes back.

### Two players

Press 2 on the title. Player 1 summons, presses Enter and passes the Cardputer over for player 2 to summon. Then share the keyboard: player 1 uses A, S and D for hit, special and guard, and player 2 uses J, K and L. Picks stay hidden behind READY! until both are in. Best of three rounds. R starts a rematch and the screen keeps count of duels won. Duels do not change your solo wins.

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

M on the title switches worlds. M before entering a rival code cycles the opponent’s world. Try 1007 for coffee or 1001 for a burger. The ADV uses offline generation.
