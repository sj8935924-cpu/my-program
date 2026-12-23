#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "notes.h"

void print_help(void) {
    printf(CYAN "Termux File & Note Manager (myprog)\n" RESET);
    printf("Usage:\n");
    printf("  myprog                    Launch interactive menu\n");
    printf("  myprog add \"text\"         Add a timestamped note (include #tags)\n");
    printf("  myprog list               View all saved notes\n");
    printf("  myprog search \"keyword\"   Search notes by keyword\n");
    printf("  myprog tag <tag>          Filter notes by #tag\n");
    printf("  myprog tags               List all #tags in use\n");
    printf("  myprog edit <line> \"txt\"  Edit an existing note by line number\n");
    printf("  myprog delete <line>      Delete a specific note by line number\n");
    printf("  myprog export [path]      Export notes to a Markdown file\n");
    printf("  myprog ls [dir]           Browse files in a directory\n");
    printf("  myprog info <path>        Inspect file size, permissions & date\n");
    printf("  myprog clear              Delete the entire notes file\n");
    printf("  myprog --help, -h         Show this help message\n");
}

int main(int argc, char *argv[]) {
    char filepath[256];
    char choice[16];
    get_filepath(filepath, sizeof(filepath));

    if (argc > 1) {
        if (strcmp(argv[1], "--help") == 0 || strcmp(argv[1], "-h") == 0) {
            print_help();
            return 0;
        } else if (strcmp(argv[1], "clear") == 0) {
            clear_notes(filepath);
            return 0;
        } else if (strcmp(argv[1], "list") == 0) {
            read_notes(filepath);
            return 0;
        } else if (strcmp(argv[1], "tags") == 0) {
            list_tags(filepath);
            return 0;
        } else if (strcmp(argv[1], "tag") == 0) {
            filter_by_tag(filepath, argc > 2 ? argv[2] : NULL);
            return 0;
        } else if (strcmp(argv[1], "add") == 0 && argc > 2) {
            add_note(filepath, argv[2]);
            return 0;
        } else if (strcmp(argv[1], "search") == 0 && argc > 2) {
            search_notes(filepath, argv[2]);
            return 0;
        } else if (strcmp(argv[1], "edit") == 0 && argc > 3) {
            int line_num = atoi(argv[2]);
            edit_line(filepath, line_num, argv[3]);
            return 0;
        } else if (strcmp(argv[1], "delete") == 0 && argc > 2) {
            int line_num = atoi(argv[2]);
            if (line_num <= 0) {
                printf(YELLOW "Please provide a valid line number (> 0).\n" RESET);
                return 1;
            }
            delete_line(filepath, line_num);
            return 0;
        } else if (strcmp(argv[1], "export") == 0) {
            export_notes(filepath, argc > 2 ? argv[2] : NULL);
            return 0;
        } else if (strcmp(argv[1], "ls") == 0) {
            list_dir(argc > 2 ? argv[2] : NULL);
            return 0;
        } else if (strcmp(argv[1], "info") == 0) {
            file_stats(argc > 2 ? argv[2] : NULL);
            return 0;
        } else {
            print_help();
            return 1;
        }
    }

    while (1) {
        printf(CYAN "\n[Termux File & Note Manager]\n" RESET);
        printf("1. Add timestamped note\n");
        printf("2. View all notes\n");
        printf("3. Search notes by keyword\n");
        printf("4. Filter notes by #tag\n");
        printf("5. List all #tags\n");
        printf("6. Edit a specific line\n");
        printf("7. Delete a specific line\n");
        printf("8. Export notes to file\n");
        printf("9. Delete entire notes file\n");
        printf("d. Browse directory (ls)\n");
        printf("i. Inspect file stats (info)\n");
        printf("0. Exit\n");
        printf("Select option: ");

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
                filter_by_tag(filepath, NULL);
                break;
            case '5':
                list_tags(filepath);
                break;
            case '6': {
                char num_buf[16], text_buf[512];
                printf("Enter line number to edit: ");
                if (!fgets(num_buf, sizeof(num_buf), stdin)) break;
                int line_num = atoi(num_buf);
                if (line_num <= 0) {
                    printf(YELLOW "Invalid line number.\n" RESET);
                    break;
                }
                printf("Enter new note text: ");
                if (!fgets(text_buf, sizeof(text_buf), stdin)) break;
                text_buf[strcspn(text_buf, "\n")] = 0;
                edit_line(filepath, line_num, text_buf);
                break;
            }
            case '7':
                delete_line(filepath, 0);
                break;
            case '8':
                export_notes(filepath, NULL);
                break;
            case '9':
                clear_notes(filepath);
                break;
            case 'd':
            case 'D':
                list_dir(NULL);
                break;
            case 'i':
            case 'I':
                file_stats(NULL);
                break;
            case '0':
                printf("Goodbye!\n");
                return 0;
            default:
                printf(YELLOW "Invalid choice. Enter 0-9, d, or i.\n" RESET);
        }
    }
    return 0;
}
