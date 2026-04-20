# KKND2: Reverse Engineered

This repository contains a work in progres rebuild of the KKND2 game engine from reverse engineered sources. Rather than
going for a bottom-up reconstruction of the game, which would take a long time to get any testable results, the approach
taken for this project is to replace parts of the game one function at a time. A function is reverse engineered from the
retail kknd2.exe source, re-written as C++, and is injected back into the game replacing the original function.


## Running the game

This project builds a DSOUND.dll file which can be placed in the game directory. This hijacks the game on launch, whic
allows game functions to be patched. To execute this through Wine, you'll need to pass in some additional options to allow
the DLL to be overridden:
```shell
WINEDLLOVERRIDES=dsound=n,b wine KKND2.exe
```

If all goes well, the game should just run. Debug logs will be output to `game_log.txt` automatically.
