#ifndef NOTES_H
#define NOTES_H

#include <stddef.h>

#define CYAN   "\033[1;36m"
#define GREEN  "\033[1;32m"
#define YELLOW "\033[1;33m"
#define RED    "\033[1;31m"
#define RESET  "\033[0m"

void get_filepath(char *buffer, size_t size);
void add_note(const char *filepath, const char *cli_note);
void read_notes(const char *filepath);
void search_notes(const char *filepath, const char *cli_query);
void filter_by_tag(const char *filepath, const char *cli_tag);
void list_tags(const char *filepath);
void delete_line(const char *filepath, int cli_line);
void edit_line(const char *filepath, int target, const char *new_text);
void export_notes(const char *filepath, const char *cli_dest);
void clear_notes(const char *filepath);
void list_dir(const char *cli_path);
void file_stats(const char *cli_path);

#endif
