# Termux File & Note Manager (`myprog`)

A fast, lightweight command-line note and file manager written in C for Android Termux.

## Features
- **Interactive Menu Mode:** Add timestamped notes, view all entries, search by keyword, delete specific lines, or clear notes.
- **Direct CLI Subcommands:** Run quick one-liners straight from the terminal without opening the menu.
- **Persistent Storage:** Automatically saves notes to `$HOME/myprog_notes.txt`.

## Build & Install (Termux)
```bash
pkg install clang make
git clone https://github.com(gh api user -q .login)/my-program.git
cd my-program
make
```
`make` compiles `main.c` with `clang` and installs the `myprog` binary directly into `$PREFIX/bin/myprog`.

## Usage
### Interactive Mode
```bash
myprog
```

### CLI Commands
```bash
myprog add "Check server logs"
myprog list
myprog search "server"
myprog delete 1
```
