# Termux File & Note Manager (myprog)

CLI tool in C for managing notes and browsing files on Android Termux.

## Install via `.deb` Package (Recommended)
Download `myprog_1.0.0_aarch64.deb` from the [Releases](https://github.com) page, then run:
```bash
pkg install ./myprog_1.0.0_aarch64.deb
```

## Build from Source
```bash
pkg install clang make git
git clone https://github.com/sj8935924-cpu/my-program.git
cd my-program && make
cp myprog "\$PREFIX/bin/"
```

## Usage
- `myprog` — Launch interactive menu
- `myprog add "Task #work"` — Save timestamped note with tags
- `myprog list` / `myprog search "term"` — Read or search notes
- `myprog tag work` / `myprog tags` — Filter or list `#tags`
- `myprog edit 1 "Text"` / `myprog delete 1` — Modify or delete lines
- `myprog export out.md` — Save Markdown backup
- `myprog ls [dir]` / `myprog info <path>` — Browse directories or inspect file stats
