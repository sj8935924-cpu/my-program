# Termux Note Manager (myprog)

A lightweight C command-line note tool built for Android Termux.

## Features
- Interactive 8-option menu and direct CLI commands
- Timestamped notes stored in `$HOME/myprog_notes.txt`
- Search, edit, delete by line number, and export to Markdown

## Install on Termux
```bash
pkg install clang make git
git clone https://github.com/sj8935924-cpu/my-program.git
cd my-program && make
cp myprog "\$PREFIX/bin/"
```

## Quick Commands
- `myprog` — Open interactive menu
- `myprog add "Note text"` — Save a new note
- `myprog list` — Show all notes
- `myprog search "term"` — Filter notes
- `myprog edit 1 "Updated text"` — Replace line 1
- `myprog export backup.md` — Export to Markdown
- `myprog delete 1` — Remove line 1
