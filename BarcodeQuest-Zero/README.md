# Barcode Quest • Cardputer Zero with built-in camera

For the standard Linux Cardputer Zero with the IMX219 sensor. No U173, Grove connection or external webcam is needed. The Lite model lacks this camera.

## If an update stops

Check the last line in BQ Update. During download the updater shows Git progress. After that, packing and compiling work offline. The Zero packs the graphics and samples separately to keep compiler memory low. The previous shared library stays in place until compilation completes. New updater runs log to `~/bq-update.log`. The first update from an older version still uses the old updater and its `/tmp/bq-test.log` for that run.

If the network drops before the download completes, you can try the new game offline with an existing installation. Download [the Zero ZIP](https://github.com/Revolution81/Cardputer-BarcodeQuest/raw/refs/heads/zero-dev/downloads/BarcodeQuest-Zero-Camera.zip) on another device and copy it to your Zero home folder. Run these commands in the Zero terminal. They leave the installed folder and icons alone and use the same saved rosters.

    trial=$(mktemp -d)
    python3 -m zipfile -e ~/BarcodeQuest-Zero-Camera.zip "$trial" && bash "$trial/BarcodeQuest-Zero/play.sh" --fb

## Install

In the Zero's terminal or over SSH, on Wi-Fi:

    sudo apt-get update && sudo apt-get install -y git
    git clone --depth 1 --filter=blob:none --sparse -b zero-dev https://github.com/Revolution81/Cardputer-BarcodeQuest ~/bq
    git -C ~/bq sparse-checkout set --no-cone /BarcodeQuest-Zero/
    bash ~/bq/BarcodeQuest-Zero/install.sh

This installs the dependencies, builds the engine with g++, prints a screen, keypad and camera check, and adds two home screen icons:

- **Barcode Quest** plays the game. Esc on the title exits. Holding Esc for three seconds closes it from anywhere.
- **BQ Update** pulls the newest commit of the installed branch, builds and tests it, and returns to the previous version if that fails.

Keep the folder where it is, because the icons point to it. If the game closes straight away, open BQ Update: it shows the last error, which is saved in ~/barcodequest.log.

The zip download also works with install.sh, but without git it has no BQ Update icon. Package availability on the stock Zero OS remains unverified.

## Scan

Hold product barcodes about 12 inches (30 cm) from the camera so the bars fit between the marks, and keep still. The picture is zoomed, and the lens is blurry up close, so moving nearer makes scanning worse. If a scan gives up, the last view is saved in ~/barcodequest-scan.png on the device only.


Press Enter on the title, then Enter on the empty champion prompt.

The Zero scans the middle of a 1920×1080 picture at full detail and shows it in a 256×144 zoomed viewfinder. The ordinary barcode reader goes first.

For product labels, keep the center of the bars between the brackets with blank space on both sides. Try moving back slowly if the thin lines blend together. On round bottles turn the label toward the lens and avoid reflected light. The hints rotate on a timer. They do not measure focus.

A second reader handles blurred UPC-A, UPC-E and EAN-13 product codes by comparing the picture with how each digit would look through a soft lens. Two strips of the label, or two pictures, must agree.

If no preview opens, check the terminal message and run /usr/bin/python3 -c "from picamera2 import Picamera2; print(Picamera2.global_camera_info())" to check for IMX219. Close other camera apps.

bash play.sh --fb draws straight on the built-in LCD, which is what the icon uses. It also works over SSH and pauses the home screen while it runs. Without --fb it opens a 320×170 SDL window. Add --dmg for green. Progress is saved in ~/.barcode_quest_eclipse.json.

The renderer and QR image decoding were tested on a host computer with a simulated camera, LCD and keypad. The physical sensor, display, audio, keyboard and stock OS integration remain unverified.

Hardware reference https://docs.m5stack.com/en/CardputerZero

## First battle

Open Scanner-test.png on another screen or print it. Cover one code at a time. Scan 1234 for Loga, a rare Wood wyrm with 136 HP. Then scan 321 for your opponent. Typed digits followed by Enter also work. Leading zeros matter. Both editions use the same generator for identical bytes. Any text QR code works, however long, as long as the camera can read it. Trailing CR/LF are removed.

In fights and the roster, Z and C move left and right, as on the home screen.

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

**Daily challenges**: press **D** on the title for three tasks. Each gives 2 XP, all three give new gear, and finishing sets on three days in a row earns the Crown. A new set starts at midnight. The ADV has no clock, so a finished set is replaced the next time it starts.

## Fusion artwork

BQ Update installs the compressed artwork with the game. Existing linked champions get their new artwork automatically. To try Burger + Wyrm, enter `1000` in Eclipse Keep, then `1001` in Everyday Mayhem. On the burger profile press **F**, use **A/D** to preview Wyrm and press **Enter**. **S** only cycles through the original 143 classic recipes.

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

Press M on the title to switch between separate rosters. Try 1007 for coffee or 1001 for a burger. Press M before entering the rival code to mix worlds. T still starts a five-stop run in your champion’s world.

Optional product matching is off by default. Press O on the Mayhem title, then Y to enable it until exit. O again stops new requests. Only checksum-valid numeric GTINs (8, 12, 13 or 14 digits) for Mayhem fighters are eligible. Never scan sensitive codes. Open Food Facts receives the product number and the usual connection information. Other QR contents stay local. Matches change appearance, names and sounds only. The last 128 matches are cached by seed. Late matches appear on the next encounter. No connection or no supported category means the ordinary offline fighter stays in play.

Product data from [Open Food Facts](https://world.openfoodfacts.org/) under [ODbL](https://opendatacommons.org/licenses/odbl/1-0/). Coverage varies. This is a food database, so a toilet roll is an offline character.
