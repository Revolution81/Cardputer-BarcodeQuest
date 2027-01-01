#!/bin/bash
set -e
python -m ziglang c++ -target wasm32-freestanding -nostdlib -fno-builtin -fno-exceptions -fno-rtti -O3 -Wl,--no-entry -Wl,--export={artBytes,artDest,useArt,setDay,render,press,state,scanning,failed,step,randomize,setBlend,changed,dataSize,dataPtr,archivePtr,archiveSize,archiveFits,restoreArchive,pantryPtr,worldPtr,eclipsePtr,theme,rivalTheme,restoreTheme,validate,audioEvent,combatPCM,combatRate,combatSize,palette} core.cpp -o game.wasm
python -c "import base64;open('EclipseKeep.html','w').write(open('shell.html').read().replace('SPRITEPACK',base64.b64encode(open('../BarcodeQuest-Zero/fusions.gz','rb').read()).decode()).replace('WASMBYTES',base64.b64encode(open('game.wasm','rb').read()).decode()))"
