#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define CYAN   "\033[1;36m"
#define GREEN  "\033[1;32m"
#define YELLOW "\033[1;33m"
#define RED    "\033[1;31m"
#define RESET  "\033[0m"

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
    printf(CYAN "Saved to %s\n" RESET, filepath);
}

void read_notes(const char *filepath) {
    FILE *fp = fopen(filepath, "r");
    if (!fp) {
        printf(YELLOW "No notes file found yet. Add a note first!\n" RESET);
        return;
    }

    printf(CYAN "\n--- Saved Notes ---\n" RESET);
    char line[600];
    int count = 0;
    while (fgets(line, sizeof(line), fp)) {
        printf("%d. %s", ++count, line);
    }
    if (count == 0) {
        printf("(File is empty)\n");
    }
    printf(CYAN "-------------------\n\n" RESET);
    fclose(fp);
}

void search_notes(const char *filepath, const char *cli_query) {
    FILE *fp = fopen(filepath, "r");
    if (!fp) {
        printf(YELLOW "No notes file found yet.
" RESET);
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
        query[strcspn(query, "
")] = 0;
    }

    if (strlen(query) == 0) {
        printf(YELLOW "Empty search skipped.
" RESET);
        fclose(fp);
        return;
    }

    char line[600];
    int line_num = 0, matches = 0;
    printf(CYAN "
--- Search Results ---
" RESET);
    while (fgets(line, sizeof(line), fp)) {
        line_num++;
        if (strcasestr(line, query)) {
            printf(GREEN "%d: " RESET "%s", line_num, line);
            matches++;
        }
    }
    if (matches == 0) {
        printf(YELLOW "No matching notes found.
" RESET);
    }
    printf(CYAN "------------------------

" RESET);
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

    FILE *temp = fopen(temppath, "w");
    if (!temp) {
        perror("Failed to create temporary file");
        fclose(fp);
        return;
    }

    rewind(fp);
    char line[600];
    int current = 0, deleted = 0;
    while (fgets(line, sizeof(line), fp)) {
        current++;
        if (current == target) {
            deleted = 1;
            continue;
        }
        fputs(line, temp);
    }

    fclose(fp);
    fclose(temp);

    if (deleted) {
        remove(filepath);
        rename(temppath, filepath);
        printf(GREEN "Line %d deleted.\n" RESET, target);
    } else {
        remove(temppath);
        printf(YELLOW "Line %d does not exist.\n" RESET, target);
    }
}

void clear_notes(const char *filepath) {
    char confirm[16];
    printf(RED "Delete all saved notes? (y/N): " RESET);
    if (!fgets(confirm, sizeof(confirm), stdin)) return;

    if (confirm[0] == 'y' || confirm[0] == 'Y') {
        if (remove(filepath) == 0) {
            printf(GREEN "Notes file deleted.\n" RESET);
        } else {
            printf(YELLOW "Nothing to delete.\n" RESET);
        }
    } else {
        printf("Cancelled.\n");
    }
}

int main(int argc, char *argv[]) {
    char filepath[256];
    char choice[16];
    get_filepath(filepath, sizeof(filepath));
    if (argc > 1) {
        if (strcmp(argv[1], "list") == 0) {
            read_notes(filepath);
            return 0;
        } else if (strcmp(argv[1], "add") == 0 && argc > 2) {
            add_note(filepath, argv[2]);
            return 0;
        } else if (strcmp(argv[1], "search") == 0 && argc > 2) {
            search_notes(filepath, argv[2]);
            return 0;
        } else if (strcmp(argv[1], "delete") == 0 && argc > 2) {
            int line_num = atoi(argv[2]);
            if (line_num <= 0) {
                printf(YELLOW "Please provide a valid line number (> 0).\n" RESET);
                return 1;
            }
            delete_line(filepath, line_num);
            return 0;
        } else {
            printf(YELLOW "Usage: myprog [list | add \"text\" | search \"keyword\" | delete <line>]\n" RESET);
            return 1;
        }
    }

    while (1) {
        printf(CYAN "\n[Termux File Manager]\n" RESET);
        printf("1. Add timestamped note\n");
        printf("2. View all notes\n");
        printf("3. Search notes by keyword\n");
        printf("4. Delete a specific line\n");
        printf("5. Delete entire notes file\n");
        printf("6. Exit\n");
        printf("Select option (1-6): ");

        if (!fgets(choice, sizeof(choice), stdin)) break;

        switch (choice[0]) {
            case '1':
                add_note(filepath, NULL);
                break;
            case '2':
                read_notes(filepath);
                break;
            case '3':
                search_notes(filepath, NULL);
                break;
            case '4':
                delete_line(filepath, 0);
                break;
            case '5':
                clear_notes(filepath);
                break;
            case '6':
                printf("Goodbye!\n");
                return 0;
            default:
                printf(YELLOW "Invalid choice. Enter 1-6.\n" RESET);
        }
    }
    return 0;
}
