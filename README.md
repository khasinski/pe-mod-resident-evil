# Resident Evil add-on for the Parasite Eve PC port

Reads models, animations and enemies from your own Resident Evil 1, 2, 3 and Dino Crisis discs, for use in
[Parasite Eve PC](https://github.com/khasinski/parasite-eve-pc). It contains no game data.

**Not released yet.** The game loads add-ons from the `feat/import-addons` branch on: put
`resident-evil.pemod` in the `mods` folder beside the settings.

## How it works

The add-on is one file, `resident-evil.pemod`. The game runs it in a sandbox: it gets the bytes of a file
from the disc and hands back models and animations. It can't open files or use the network.

| Folder | What is in it |
|---|---|
| `src/` | the readers, one folder per game |
| `sdk/` | the importer's headers, copied from parasite-eve-pc, and the format of the data that is handed over |
| `guest/addon.c` | the functions the game calls, and the list of everything the add-on registers |
| `tests/` | compares the add-on with the same code built normally, on made-up and damaged files |

It reads models, animations, weapons, enemy tables, sounds, music, voices, rooms, doors, items, files, maps and
effects. Movies are found by the add-on and decoded by the game. `src/play/` holds data for playing imported
rooms; nothing uses it yet.

Not tested on real discs yet.

## Building

Needs [zig](https://ziglang.org). The tests also need CMake and Python 3.

```sh
./build.sh
cmake -S . -B build/test && cmake --build build/test && ctest --test-dir build/test --output-on-failure
```

The readers' own tests on made-up files are in `tests/game/`. The game builds them and runs every reader through
the add-on:

```sh
cmake -S ../parasite-eve-pc -B build-game -DPE_MODS=ON -DBUILD_TESTING=ON -DPE_TEST_ADDON_SOURCE=$PWD
cmake --build build-game && ctest --test-dir build-game -R '^mod-addon-'
```

## Credits

See [NOTICES.md](NOTICES.md). Most of the readers are by sirebacon. Parts of the Resident Evil 2 data come from
MeganGrass's bio2-ds, with permission.
