# Move-animation tests (port vs ares)

`move_anim.py` plays chosen moves in a Free Battle on the port and on the original game in ares, takes pictures of
each move's animation at the same moments on both sides, and ranks the differences. It is meant to be run one Pokémon
type at a time (one agent per type), then the worst pictures are looked at by eye.

## One-time setup (cloud container)

1. Build the port (`cmake -G Ninja -B build && ninja -C build`, see the main README) and ares with the reference
   driver: `tools/ares_ref/build.sh <work dir>` (about 10 minutes; needs `mesa-vulkan-drivers libvulkan-dev` for
   paraLLEl-RDP). `ares_ref` must be rebuilt after any change to `tools/ares_ref/ares_ref.cpp`.
2. A virtual display for the port: `nohup Xvfb :99 -screen 0 1280x1024x24 &` and `export DISPLAY=:99`.
3. Environment: `ROM` = the Pokémon Stadium 2 (USA) .z64 (plain or debug-menu patched), `ARES_REF_BUILD` /
   `ARES_REF_SRC` = the ares build and source directories, `PORT_BIN` = `build/diaulos`, `SDL_AUDIO_DRIVER=dummy`.
   Python needs numpy and Pillow.

## One-time setup (macOS)

The build, `run.py` and `ares_ref` have macOS paths (Plethron's): the port renders with Metal and its screenshots
read the Metal screen back (Retina sizes are scaled down by `compare.py`), and `ares_ref` loads MoltenVK from an
installed ares.app. Apple Silicon passes variadic arguments on the stack, so a declaration without `...` of a
function defined with one (or the other way round) breaks only there: keep declarations exactly as defined.

1. Tools: Xcode command line tools, then
   `brew install cmake ninja python sdl3 libpng glew libzip nlohmann-json tinyxml2 spdlog` and
   `python3 -m pip install numpy pillow`.
2. Build the port: `cmake -G Ninja -B build -DCMAKE_BUILD_TYPE=RelWithDebInfo && ninja -C build`.
3. ares: `brew install --cask ares-emulator` (only for its MoltenVK, `run.py` points `DYLD_LIBRARY_PATH` at
   `/Applications/ares.app/Contents/Frameworks`), then `tools/ares_ref/build.sh ~/ares_ref`, which gives
   `ARES_REF_BUILD=~/ares_ref/build` and `ARES_REF_SRC=~/ares_ref/ares`.
4. No Xvfb: `run.py` hides the port's window. Run from a logged-in desktop session (a Terminal on the Mac), not a
   bare SSH login, because the port still opens a (hidden) Metal window.
5. Environment as above (`ROM`, `ARES_REF_BUILD`, `ARES_REF_SRC`, `PORT_BIN=build/diaulos`).

All types, one report and one set of contact sheets per type (`--jobs` about half the performance cores: each batch
runs one game at a time, one core each):

```
for T in FIRE WATER GRASS ELECTRIC ICE FIGHTING POISON GROUND FLYING PSYCHIC BUG ROCK GHOST DRAGON DARK STEEL NORMAL; do
    python3 tools/move_anim/move_anim.py run ~/ma/$T $T --jobs 4
    python3 tools/move_anim/sheets.py ~/ma/$T ~/ma/sheets/$T
done
```

Scores from Metal are close to but not the same as OpenGL's (cloud container): compare moves with each other within
one machine's run, not across machines.

Never commit the pictures or anything taken from the ROM.

## Running a type

```
tools/move_anim/move_anim.py list FIRE                  # the moves that will be played
tools/move_anim/move_anim.py run /tmp/ma_fire FIRE      # both games, then the report
tools/move_anim/move_anim.py run /tmp/ma_fire FIRE --ares-only   # only ares (e.g. while the port cannot battle)
```

Moves can also be named one by one (`EMBER 53 fire_blast`). NORMAL has 109 moves: split it between agents by id
ranges (`move_anim.py list NORMAL`, then name the moves). Each batch of four moves is one battle: about 5 minutes of
ares to reach the battle plus about 2 minutes per move, and less for the port. `--jobs N` runs N batches at once
(default 2; each takes about one core per game).

## What it does

- Route: `tools/screen_diff/routes/free_battle.route`'s input to the battle's start (1P: Arbok, COM: Alakazam,
  Rental Only), then per move: a sync point at the command menu (the first one too, so that both games show the menu
  and its idle camera shots for the same time: their cycle carries over into the next turns' cameras), A (Battle) and
  the move's C button 120 frames later, a sync point at "<user> used <move>!", and a picture every 15 frames for 540
  frames.
- Hooks (same rules in `src/port/xcheck.c` and `tools/ares_ref/ares_ref.cpp`): every 1P Pokémon gets the batch's four
  moves and every COM Pokémon only Splash; every move hits (`@hit`: the hit check's accuracy roll counts as 0, so a
  move still fails only for its own reasons, such as Dream Eater on an awake target); the battle's random seed is
  fixed, and guRandom and the camera LCG restart at each move, so particles and camera choices match.
- Moves that would derail the next turns (charging, recharge, switching, self-KO, multi-turn locks) go last in their
  batch; charging moves get a second capture (`_hit`) for the attack turn.

## Reading the results

- `<out>/<batch>/run.log`: "sync points reached n/m" per side. A timeout means the move did not play on that side
  (for example "But it failed!" against Splash, such as Dream Eater or Counter). Only a timeout on the port side alone
  is a port problem. A port that hangs (its picture stands still for 30000 retraces, `SCREEN_DIFF_PORT_HANG`) is
  stopped by `run.py`, which adds a `*** hang` line to `port.log` and keeps the pictures taken before it; `sheets.py`
  lists hangs at the top of `summary.md` like crashes.
- `<out>/report/report.md`: every picture, worst first, with score (mean RGB difference 0-255), the ares frame offset
  that matched best, and hints (missing content, colour shift, blur, timing). `<out>/report/cmp/*.png` shows
  port | ares | difference.
- Report per move: the worst picture, what differs (missing particles, wrong colour/blend, wrong position, camera,
  timing), and whether it repeats across moves (the same effect type usually shares one cause).
- Two ares runs of the same batch drew the same random numbers and reached the sync points at the same frames; 1702
  of 1728 ares frames were identical and 26 differed (score up to 12). A score that low on a single picture can be
  ares's own run-to-run noise: look for differences that last over several pictures.
- `tools/move_anim/sheets.py <out> <dest>` turns a report into one contact sheet per move (`<dest>/<id>_<NAME>.jpg`:
  the port | ares | difference pictures every 45 frames, each labelled with its frame and score) and `<dest>/summary.md`
  (each move's worst picture and its scores by frame, and the runs' sync lines). This is what a per-type review reads.
- Pictures shown to Julius: always the RGB diff method of the handoff (`compare.py`'s `cmp/<batch>__<label>.png`:
  port | ares | difference, red where they differ), never a lone port or ares screenshot, unless the port side
  could not run at all.
- Do not fix the game from a type agent: list findings; fixes go to their own threads.
