# Signature recipes

Each row works in either order. The ingredients describe the base creatures. Press **F** on a solo profile and **S** to browse unlocked signature partners.

| Pair | Fusion | Special |
|---|---|---|
| Burger + T-Rex | BURGERSAURUS | BURGER BLITZ |
| Burger + Shark | BITEBURGER | REEF AND BEEF |
| Burger + Bot | PATTYTANK | KETCHUP CANNON |
| Burger + Rooster | CLUCKSTACK | PICKLE PECK |
| Coffee + T-Rex | REXPRESSO | DARK ROAST |
| Chips + T-Rex | CRUNCHREX | SALT STAMPEDE |
| Soda + T-Rex | FIZZASAUR | BUBBLE BITE |
| Knight + Coffee | SIR LATTE | STEAM LANCE |
| Dragon + Burger | FLAMEBROIL | CHAR STRIKE |
| Knight + Rooster | SIR CLUCK | DAWN DUEL |
| Dragon + Shark | TIDEDRAKE | TIDAL FANG |
| Knight + Bot | NEON GUARD | PLASMA SLASH |
| Dragon + T-Rex | PYROREX | MAGMA BREATH |
| Rooster + Shark | SHARKADOODLE | FIN AND FEATHER |
| Rooster + Bot | ROBOCROW | TURBINE KICK |
| Rooster + T-Rex | CLUCKOSAUR | JURASSIC PECK |
| Shark + Bot | STEELFIN | TORPEDO RUSH |
| Shark + T-Rex | JAWREX | SURF STOMP |
| Bot + T-Rex | CHROMEREX | PISTON CRUSH |
| Coffee + Rooster | WAKEUP CALL | ESPRESSO CROW |
| Coffee + Shark | BREWSHARK | MOCHA MAUL |
| Coffee + Bot | MOCHATANK | DOUBLE SHOT |
| Knight + T-Rex | SIR REX | ROYAL CHOMP |
| Slime + Jellyfish | JELLYJOLT | SLIME SURGE |
| Ghost + Roll | BOO ROLL | PHANTOM FLUSH |
| Lion + Ram | RAMPAW | WOOL ROAR |
| Wyrm + Seahorse | CORALWYRM | REEF SPIRAL |
| Maw + Puffer | SPIKEMAW | INFLATE BITE |
| Raven + Ninja | SHADOWBEAK | FEATHER SLASH |
| Milk + Bull | MILKSTORM | DAIRY CHARGE |
| HotSauce + Spinosaur | SAUCEBACK | CHILI GEYSER |
| Banana + Raptor | PEELRAPTOR | SLIP STRIKE |
| Tractor + SawTank | SAWTRACTOR | HARVEST CUT |
| Scarecrow + Terminal | SCAREWARE | HAYWIRE HEX |
| Carrot + Mammoth | TUSKROOT | CARROT STAMPEDE |
| PigKnight + Turtle | SHELLHAM | HOG PARRY |
| Corn + VendBot | POPCOIN | KERNEL CANNON |
| Crab + Tricera | TRICRAB | PINCER CHARGE |
| Octopus + Toaster | OCTOAST | BROADSIDES |
| Lobster + Ankylo | CLAWCLUB | ARMOR CRACK |
| Drone + Pteranodon | AEROBYTE | ROTOR DIVE |
| MechWolf + Stego | STEGOWOLF | CRYSTAL HOWL |
| Dragon + Bot | GEARDRAKE | FURNACE BREATH |

## Rebuilding the sprite tables

From the repository root run `node art/forge/pack.cjs` with Node 18+ and ImageMagick 6. The four PNG sheets contain 43 fusions and 18 evolution forms. The packer removes the magenta background and writes indexed RGB565 sprites to each handheld’s `forge.h`. The browser shares the ADV table. Keep tile indices aligned with `recipes` and `customTile` in both copies of `engine.h`.
