# Playing from RecompLauncher

RecompLauncher installs a release from a `.zip` and runs the game from it. This game builds itself
from the player's disc, so the zip carries the installer and the launcher runs it as its setup step:

    ttt2-<version>-windows-amd64.zip
        recomplauncher.json          (port/launcher/recomplauncher.json)
        ttt2_setup_probe.exe         (build_setup.cmd output: the asInvoker build, no admin prompt)

What the launcher does with it:

1. It asks the player for their disc image and Title Update 3 (the file, or the folder holding it).
2. It runs `ttt2_setup_probe.exe --prepare --game=<disc> --title-update=<title update> --out=<game folder>`:
   the same install the setup window does, into the game's folder, with no window. It prints
   `progress <0..1> <text>` lines, the reason for a failure last, and `wrong-input game|update <reason>`
   when the disc image or the title update is the wrong file, so the launcher asks for that one again.
3. Play starts `Tekken Tag Tournament 2.exe` from that folder, with no arguments (installed mode).

`--prepare` runs again after every new release, so it builds only what is missing. `game\ttt2-build.txt`
is written when `game\` has been built to the end (and removed before a build starts):

- `game\` built and this release's game exe in place: `progress 1 Already built`.
- `game\` built, exe from an older release: only our files (the exe, Steamworks, the VC++ runtime) and
  the shaders again. The disc isn't needed, so a player who deleted it isn't asked for it.
- Otherwise: the whole install from the disc image and Title Update 3.

Bump `kDataBuild` in `src/setup/setup_main.cpp` when what lands in `game\` changes: the next release then
builds `game\` again from the player's disc.

One run at a time: `ttt2-setup.lock` in the game's folder is held open while a run lasts and the system
deletes it when the process ends, however it ends. A cancelled build leaves no marker, so the next run
builds again over what it left.

Why `ttt2_setup_probe.exe` and not `ttt2_setup.exe`: `ttt2_setup.exe` asks for administrator rights
(Program Files, the Add or remove programs entry), and the launcher never asks for them. The probe
build is the same program without the prompt. `--prepare` never writes the registry, makes shortcuts
or copies an uninstaller in: the launcher removes the game itself. Without `--prepare`, both programs
work exactly as before.

To build the zip: run `tools\build_setup.cmd`, then `tools\package_launcher_zip.cmd` (writes
`dist\ttt2-<version>-windows-amd64.zip`; the version comes from `TTT2_VERSION` in `port/CMakeLists.txt`).
Upload that zip next to `ttt2_setup.exe`.

Name the zip with `windows` and `amd64`, like the server zips, so the launcher picks the right file.
The server zips say `server` in their names, so they're never taken for the game.

Not tested end to end with a real disc image yet.
