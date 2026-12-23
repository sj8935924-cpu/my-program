#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "notes.h"

void print_help(void) {
    printf(CYAN "Termux File & Note Manager (myprog)\n" RESET);
    printf("Usage:\n");
    printf("  myprog                    Launch interactive menu\n");
    printf("  myprog add \"text\"         Add a timestamped note\n");
    printf("  myprog list               View all saved notes\n");
    printf("  myprog search \"keyword\"   Search notes by keyword\n");
    printf("  myprog edit <line> \"txt\"  Edit an existing note by line number\n");
    printf("  myprog delete <line>      Delete a specific note by line number\n");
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
        } else {
            print_help();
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
