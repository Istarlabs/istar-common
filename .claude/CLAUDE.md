# Claude Code Instructions

The shared C++ library of the Istarlabs projects: what the Kirigami applications (kurodlg, istar-countdown,
istar-wheelstar) and the data libraries (istar-acdata, istar-f1data, istar-truckdata) would otherwise each write for
themselves. They take it as a git submodule under `external/istar-common`.

## Shared guidelines

Imported from the shared devscripts checkout, so a rule is changed there once and reaches every
project. `install.py --claude` adds the line for a block that `Scripts/project.toml` enables later.
Claude Code asks once per project whether these files outside the repository may be loaded.

@~/dev/tools/devscripts/claude/base.md
@~/dev/tools/devscripts/claude/cpp.md

## This project

- **MIT, on purpose.** MIT applications, LGPL libraries and GPL applications link it; nothing that only a
  GPL licence would allow belongs here (no code copied from a GPL project).
- **One target per dependency level.** `Istar::Core` needs Qt Core only, so a data library can use it without
  pulling in KDE Frameworks. Anything that needs KF6 or Qt Quick goes into a target of its own.
- **It is added twice.** wheelstar gets it directly and through istar-truckdata, so every consumer adds it under
  `if(NOT TARGET Istar::Core)`, and the library must never assume it is the top-level project.
- **What goes in: something Qt and KDE Frameworks do not already do, small and self-contained, with tests.** It
  does not need two users first. A second name for a Qt or KDE function stays out.
- Namespaces follow the folders: `src/istar/core/` is `Istar`, a Kirigami part would be `Istar::Kirigami` in
  `src/istar/kirigami/`. Public headers are included as `<istar/...>`.
