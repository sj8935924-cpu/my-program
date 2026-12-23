# Termux File & Note Manager (myprog)

CLI tool in C for managing notes and browsing files on Android.

## Setup
```bash
pkg install clang make git
git clone https://github.com/sj8935924-cpu/my-program.git
cd my-program && make && cp myprog "\$PREFIX/bin/"
```

## Usage
- `myprog` — Launch menu
- `myprog add "Task #work"` — Save tagged note
- `myprog list` / `myprog search "term"` — Read or search
- `myprog tag work` / `myprog tags` — Filter or list tags
- `myprog edit 1 "Text"` / `myprog delete 1` — Modify lines
- `myprog export out.md` — Save Markdown backup
- `myprog ls [dir]` / `myprog info <path>` — Browse or inspect files
