# KKND2: Reverse Engineered

This repository contains a work in progres rebuild of the KKND2 game engine from reverse engineered sources. Rather than
going for a bottom-up reconstruction of the game, which would take a long time to get any testable results, the approach
taken for this project is to replace parts of the game one function at a time. A function is reverse engineered from the
retail kknd2.exe source, re-written as C++, and is injected back into the game replacing the original function.


## Running the game

This project builds a DSOUND.dll file which can be placed in the game directory. This hijacks the game on launch, which
allows game functions to be patched.

If all goes well, the game should just run. Debug logs will be output to `game_log.txt` automatically.

## Reverse engineering details 

The version of the game being reverse engineered is the Steam (and perhaps GOG) English language version of KKND 2.
The executable has a SHA256 hash of `9907da8cd86269045e2c06c06cddd63383c2d208ab4903963c21174f96021295`.

There are three primary mechanisms for moving code from the original executable into this project:

* The IMPORT_KKND macro allows a function in the base executable to be referenced in the patch library
* The IMPORT_GAME_VAR macro allows a global variable from the base executable to be referenced in the patch library
* The PatchFunction function allows a function from the patch library to override a function in the base executable

The combination of these mechanisms allows code to be extracted out one function at a time. Here is an example of a
function which has been extracted out into the patch library:
```c++
EXPORT __fastcall bool Init_Subsystems(const int argc, wchar_t *argv[]) {
    Logger::Log(LogLevel::Info, "Init_Subsystems called with param_1: {}", argc);

    wchar_t filename[120];

    Init_GetCounterFrequency();
    Game::Vars::DAT_0054ebfc = Init_GetTime();
    Game::Vars::RunGameState = 1;
    get_installation_paths();

    Game::FUN_00433a10::Call();
    Game::FUN_00421fb0::Call();

    const int mode = Game::GetConfigVar::Call(static_cast<int>(GameConfig::ScreenMode));
    if (!Game::LVL_SysInit::Call(SCREEN_MODES[mode].width, SCREEN_MODES[mode].height)) {
        Logger::Log(LogLevel::Info, "ERROR: LVL_SysInit() failed");
        return false;
    }

    Game::FUN_00421ea0::Call();
    Game::FUN_0041bf70::Call(argc, argv);
    char *basePath = Game::GetDataPath::Call(0);
    wsprintfW(filename, L"%s\\message.txt", basePath);
    Game::FUN_0041d010::Call(filename);
    Game::FUN_00438f00::Call();
    Game::ProcessSystemMessages::Call();
    Game::FUN_004468b0::Call();
    Game::FUN_0045d460::Call();
    Game::ProcessSystemMessages::Call();

    return true;
}
```

There are a combination of calls to other extracted functions, as well as calls back into functions which only exist
in the kknd2 executable.
