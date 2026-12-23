#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../notes.h"

int main(void) {
    const char *tmpdir = getenv("TMPDIR");
    if (!tmpdir) tmpdir = "/tmp";
    char test_file[256];
    snprintf(test_file, sizeof(test_file), "%s/test_myprog_notes.txt", tmpdir);
    remove(test_file);

    /* 1. Test adding two notes */
    add_note(test_file, "First automated note");
    add_note(test_file, "Second automated note");

    FILE *fp = fopen(test_file, "r");
    assert(fp != NULL);
    char buf[600];
    assert(fgets(buf, sizeof(buf), fp) != NULL);
    assert(strstr(buf, "First automated note") != NULL);
    assert(fgets(buf, sizeof(buf), fp) != NULL);
    assert(strstr(buf, "Second automated note") != NULL);
    fclose(fp);

    /* 2. Test editing line 1 in place */
    edit_line(test_file, 1, "Edited first note");
    fp = fopen(test_file, "r");
    assert(fp != NULL);
    assert(fgets(buf, sizeof(buf), fp) != NULL);
    assert(strstr(buf, "Edited first note") != NULL);
    fclose(fp);

    /* 3. Test deleting line 1 */
    delete_line(test_file, 1);
    fp = fopen(test_file, "r");
    assert(fp != NULL);
    assert(fgets(buf, sizeof(buf), fp) != NULL);
    assert(strstr(buf, "Second automated note") != NULL);
    assert(fgets(buf, sizeof(buf), fp) == NULL);
    fclose(fp);

    remove(test_file);
    printf(GREEN "\nAll unit tests passed successfully!\n" RESET);
    return 0;
}
