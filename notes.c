#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "notes.h"

void get_filepath(char *buffer, size_t size) {
    const char *home = getenv("HOME");
    if (!home) home = "/data/data/com.termux/files/home";
    snprintf(buffer, size, "%s/myprog_notes.txt", home);
}

void add_note(const char *filepath, const char *cli_note) {
    char note[512];
    if (cli_note != NULL) {
        snprintf(note, sizeof(note), "%s", cli_note);
    } else {
        printf(GREEN "Enter note text: " RESET);
        if (!fgets(note, sizeof(note), stdin)) return;
        note[strcspn(note, "\n")] = 0;
    }

    if (strlen(note) == 0) {
        printf(YELLOW "Empty note skipped.\n" RESET);
        return;
    }

    FILE *fp = fopen(filepath, "a");
    if (!fp) {
        perror("Failed to open file for writing");
        return;
    }

    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    char timestr[32];
    strftime(timestr, sizeof(timestr), "%Y-%m-%d %H:%M:%S", t);

    fprintf(fp, "[%s] %s\n", timestr, note);
    fclose(fp);
    printf(GREEN "Note saved!\n" RESET);
}

void read_notes(const char *filepath) {
    FILE *fp = fopen(filepath, "r");
    if (!fp) {
        printf(YELLOW "No notes file found yet.\n" RESET);
        return;
    }

    char line[600];
    int line_num = 0;
    printf(CYAN "\n--- Saved Notes ---\n" RESET);
    while (fgets(line, sizeof(line), fp)) {
        line_num++;
        printf(GREEN "%d: " RESET "%s", line_num, line);
    }
    if (line_num == 0) {
        printf(YELLOW "(Empty)\n" RESET);
    }
    printf(CYAN "-------------------\n\n" RESET);
    fclose(fp);
}

void search_notes(const char *filepath, const char *cli_query) {
    FILE *fp = fopen(filepath, "r");
    if (!fp) {
        printf(YELLOW "No notes file found yet.\n" RESET);
        return;
    }

    char query[128];
    if (cli_query != NULL) {
        snprintf(query, sizeof(query), "%s", cli_query);
    } else {
        printf(CYAN "Enter search keyword: " RESET);
        if (!fgets(query, sizeof(query), stdin)) {
            fclose(fp);
            return;
        }
        query[strcspn(query, "\n")] = 0;
    }

    if (strlen(query) == 0) {
        printf(YELLOW "Empty search skipped.\n" RESET);
        fclose(fp);
        return;
    }

    char line[600];
    int line_num = 0, matches = 0;
    printf(CYAN "\n--- Search Results ---\n" RESET);
    while (fgets(line, sizeof(line), fp)) {
        line_num++;
        if (strcasestr(line, query)) {
            printf(GREEN "%d: " RESET "%s", line_num, line);
            matches++;
        }
    }
    if (matches == 0) {
        printf(YELLOW "No matching notes found.\n" RESET);
    }
    printf(CYAN "------------------------\n\n" RESET);
    fclose(fp);
}

void delete_line(const char *filepath, int cli_line) {
    FILE *fp = fopen(filepath, "r");
    if (!fp) {
        printf(YELLOW "No notes file found yet.\n" RESET);
        return;
    }

    int target = cli_line;
    if (target <= 0) {
        read_notes(filepath);
        char input[32];
        printf(RED "Enter line number to delete (0 to cancel): " RESET);
        if (!fgets(input, sizeof(input), stdin)) {
            fclose(fp);
            return;
        }
        target = atoi(input);
    }

    if (target <= 0) {
        printf("Cancelled.\n");
        fclose(fp);
        return;
    }

    char temppath[280];
    snprintf(temppath, sizeof(temppath), "%s.tmp", filepath);
    FILE *tmp = fopen(temppath, "w");
    if (!tmp) {
        perror("Failed to create temp file");
        fclose(fp);
        return;
    }

    char line[600];
    int line_num = 0, deleted = 0;
    while (fgets(line, sizeof(line), fp)) {
        line_num++;
        if (line_num == target) {
            deleted = 1;
        } else {
            fputs(line, tmp);
        }
    }

    fclose(fp);
    fclose(tmp);

    if (deleted) {
        rename(temppath, filepath);
        printf(GREEN "Deleted line %d.\n" RESET, target);
    } else {
        remove(temppath);
        printf(YELLOW "Line %d not found.\n" RESET, target);
    }
}

void clear_notes(const char *filepath) {
    if (remove(filepath) == 0) {
        printf(RED "All notes deleted.\n" RESET);
    } else {
        printf(YELLOW "No notes file to delete.\n" RESET);
    }
}

void edit_line(const char *filepath, int target, const char *new_text) {
    if (target <= 0 || !new_text || strlen(new_text) == 0) {
        printf(YELLOW "Usage: myprog edit <line> \"new text\"\n" RESET);
        return;
    }

    FILE *fp = fopen(filepath, "r");
    if (!fp) {
        printf(YELLOW "No notes file found yet.\n" RESET);
        return;
    }

    char temppath[280];
    snprintf(temppath, sizeof(temppath), "%s.tmp", filepath);
    FILE *tmp = fopen(temppath, "w");
    if (!tmp) {
        perror("Failed to create temp file");
        fclose(fp);
        return;
    }

    char line[600];
    int line_num = 0, edited = 0;
    while (fgets(line, sizeof(line), fp)) {
        line_num++;
        if (line_num == target) {
            char *close_bracket = strchr(line, ']');
            if (close_bracket && line[0] == '[') {
                size_t prefix_len = (size_t)(close_bracket - line + 1);
                fprintf(tmp, "%.*s %s\n", (int)prefix_len, line, new_text);
            } else {
                fprintf(tmp, "%s\n", new_text);
            }
            edited = 1;
        } else {
            fputs(line, tmp);
        }
    }

    fclose(fp);
    fclose(tmp);

    if (edited) {
        rename(temppath, filepath);
        printf(GREEN "Updated line %d!\n" RESET, target);
    } else {
        remove(temppath);
        printf(YELLOW "Line %d not found.\n" RESET, target);
    }
}

void export_notes(const char *filepath, const char *cli_dest) {
    char dest[256];
    if (cli_dest != NULL && strlen(cli_dest) > 0) {
        strncpy(dest, cli_dest, sizeof(dest) - 1);
        dest[sizeof(dest) - 1] = '\0';
    } else {
        printf("Enter export path (default: notes_export.md): ");
        if (!fgets(dest, sizeof(dest), stdin)) return;
        dest[strcspn(dest, "\n")] = 0;
        if (strlen(dest) == 0) {
            strcpy(dest, "notes_export.md");
        }
    }

    FILE *src = fopen(filepath, "r");
    if (!src) {
        printf(YELLOW "No notes found to export.\n" RESET);
        return;
    }

    FILE *out = fopen(dest, "w");
    if (!out) {
        printf(RED "Error: Could not open '%s' for writing.\n" RESET, dest);
        fclose(src);
        return;
    }

    fprintf(out, "# Termux File Manager Notes Backup\n\n");
    char line[1024];
    int count = 0;
    while (fgets(line, sizeof(line), src)) {
        fprintf(out, "- %s", line);
        count++;
    }

    fclose(src);
    fclose(out);
    printf(GREEN "Exported %d note(s) to %s\n" RESET, count, dest);
}

#include <ctype.h>

static int line_has_tag(const char *line, const char *tag) {
    size_t tlen = strlen(tag);
    const char *p = line;
    while ((p = strstr(p, tag)) != NULL) {
        int start_ok = (p == line) || isspace((unsigned char)*(p - 1)) || *(p - 1) == '[' || *(p - 1) == '(';
        char next = *(p + tlen);
        int end_ok = (next == '\0') || isspace((unsigned char)next) || ispunct((unsigned char)next);
        if (start_ok && end_ok) return 1;
        p += tlen;
    }
    return 0;
}

void filter_by_tag(const char *filepath, const char *cli_tag) {
    char raw[128], tag[132];
    if (cli_tag != NULL && strlen(cli_tag) > 0) {
        strncpy(raw, cli_tag, sizeof(raw) - 1);
        raw[sizeof(raw) - 1] = '\0';
    } else {
        printf("Enter tag to filter (e.g. #work or work): ");
        if (!fgets(raw, sizeof(raw), stdin)) return;
        raw[strcspn(raw, "\n")] = 0;
    }
    if (strlen(raw) == 0) {
        printf(YELLOW "No tag entered.\n" RESET);
        return;
    }
    if (raw[0] == '#') {
        snprintf(tag, sizeof(tag), "%s", raw);
    } else {
        snprintf(tag, sizeof(tag), "#%s", raw);
    }

    FILE *fp = fopen(filepath, "r");
    if (!fp) {
        printf(YELLOW "No notes found.\n" RESET);
        return;
    }

    char line[1024];
    int line_num = 0, found = 0;
    printf(CYAN "Notes tagged %s:\n" RESET, tag);
    while (fgets(line, sizeof(line), fp)) {
        line_num++;
        if (line_has_tag(line, tag)) {
            printf("%d: %s", line_num, line);
            found++;
        }
    }
    fclose(fp);
    if (found == 0) {
        printf(YELLOW "No notes found with tag %s.\n" RESET, tag);
    }
}

void list_tags(const char *filepath) {
    FILE *fp = fopen(filepath, "r");
    if (!fp) {
        printf(YELLOW "No notes found.\n" RESET);
        return;
    }

    char tags[128][64];
    int tag_count = 0;
    char line[1024];

    while (fgets(line, sizeof(line), fp)) {
        const char *p = line;
        while (*p) {
            if (*p == '#' && (p == line || isspace((unsigned char)*(p - 1)))) {
                const char *start = p;
                p++;
                while (*p && (isalnum((unsigned char)*p) || *p == '_' || *p == '-')) {
                    p++;
                }
                size_t len = (size_t)(p - start);
                if (len > 1 && len < 64 && tag_count < 128) {
                    char candidate[64];
                    memcpy(candidate, start, len);
                    candidate[len] = '\0';
                    int exists = 0;
                    for (int i = 0; i < tag_count; i++) {
                        if (strcmp(tags[i], candidate) == 0) {
                            exists = 1;
                            break;
                        }
                    }
                    if (!exists) {
                        strcpy(tags[tag_count++], candidate);
                    }
                }
            } else {
                p++;
            }
        }
    }
    fclose(fp);

    if (tag_count == 0) {
        printf(YELLOW "No #tags found in your notes yet.\n" RESET);
        return;
    }
    printf(CYAN "Active tags (%d):\n" RESET, tag_count);
    for (int i = 0; i < tag_count; i++) {
        printf("  %s\n", tags[i]);
    }
}

#include <dirent.h>
#include <sys/stat.h>
#include <time.h>

void list_dir(const char *cli_path) {
    char path[256];
    if (cli_path != NULL && strlen(cli_path) > 0) {
        strncpy(path, cli_path, sizeof(path) - 1);
        path[sizeof(path) - 1] = '\0';
    } else {
        printf("Enter directory path (default: .): ");
        if (!fgets(path, sizeof(path), stdin)) return;
        path[strcspn(path, "\n")] = 0;
        if (strlen(path) == 0) {
            strcpy(path, ".");
        }
    }

    DIR *dir = opendir(path);
    if (!dir) {
        printf(RED "Error: Could not open directory '%s'.\n" RESET, path);
        return;
    }

    printf(CYAN "Contents of %s:\n" RESET, path);
    struct dirent *entry;
    int count = 0;
    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }
        char fullpath[512];
        snprintf(fullpath, sizeof(fullpath), "%s/%s", path, entry->d_name);
        struct stat st;
        if (stat(fullpath, &st) == 0 && S_ISDIR(st.st_mode)) {
            printf(CYAN "  [DIR]  %s/\n" RESET, entry->d_name);
        } else if (stat(fullpath, &st) == 0) {
            printf("  [FILE] %-28s (%lld bytes)\n", entry->d_name, (long long)st.st_size);
        } else {
            printf("  [?]    %s\n", entry->d_name);
        }
        count++;
    }
    closedir(dir);

    if (count == 0) {
        printf(YELLOW "  (Empty directory)\n" RESET);
    }
}

void file_stats(const char *cli_path) {
    char path[256];
    if (cli_path != NULL && strlen(cli_path) > 0) {
        strncpy(path, cli_path, sizeof(path) - 1);
        path[sizeof(path) - 1] = '\0';
    } else {
        printf("Enter file or directory path: ");
        if (!fgets(path, sizeof(path), stdin)) return;
        path[strcspn(path, "\n")] = 0;
    }

    if (strlen(path) == 0) {
        printf(YELLOW "No path provided.\n" RESET);
        return;
    }

    struct stat st;
    if (stat(path, &st) != 0) {
        printf(RED "Error: Cannot access '%s'.\n" RESET, path);
        return;
    }

    char time_buf[64];
    struct tm *tm_info = localtime(&st.st_mtime);
    strftime(time_buf, sizeof(time_buf), "%Y-%m-%d %H:%M:%S", tm_info);

    printf(CYAN "\nFile Stats for %s:\n" RESET, path);
    printf("  Type:        %s\n", S_ISDIR(st.st_mode) ? "Directory" : (S_ISREG(st.st_mode) ? "Regular File" : "Other"));
    printf("  Size:        %lld bytes\n", (long long)st.st_size);
    printf("  Permissions: %o\n", st.st_mode & 0777);
    printf("  Modified:    %s\n", time_buf);
}
