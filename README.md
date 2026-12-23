# Termux Note Manager (myprog)

A fast C CLI note and file manager for Android Termux.

## Install
```bash
pkg install clang make git
git clone https://github.com/sj8935924-cpu/my-program.git
cd my-program && make
cp myprog "$PREFIX/bin/"
```

## Commands
- `myprog` — Interactive menu
- `myprog add "Note #work"` — Add a note with tags
- `myprog list` — View all notes
- `myprog search "word"` — Search notes
- `myprog tag work` — Filter by `#work`
- `myprog tags` — List all tags
- `myprog edit 1 "New text"` — Edit line 1
- `myprog export backup.md` — Export to Markdown
- `myprog delete 1` — Delete line 1
