#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../notes.h"

int main(void) {
    const char *tmpdir = getenv("TMPDIR");
    if (!tmpdir) tmpdir = "/tmp";
    char test_file[256];
    char export_file[256];
    snprintf(test_file, sizeof(test_file), "%s/test_myprog_notes.txt", tmpdir);
    snprintf(export_file, sizeof(export_file), "%s/test_myprog_export.md", tmpdir);
    remove(test_file);
    remove(export_file);

    /* 1. Test adding two notes */
    add_note(test_file, "First automated note #work");
    add_note(test_file, "Second automated note #workshop #todo");

    FILE *fp = fopen(test_file, "r");
    assert(fp != NULL);
    char buf[600];
    assert(fgets(buf, sizeof(buf), fp) != NULL);
    assert(strstr(buf, "First automated note #work") != NULL);
    assert(fgets(buf, sizeof(buf), fp) != NULL);
    assert(strstr(buf, "Second automated note #workshop #todo") != NULL);
    fclose(fp);

    /* 2. Test tag filtering & tag listing */
    filter_by_tag(test_file, "work");
    filter_by_tag(test_file, "#todo");
    list_tags(test_file);

    /* 3. Test directory browsing & file stats */
    list_dir(tmpdir);
    file_stats(test_file);

    /* 4. Test editing line 1 in place */
    edit_line(test_file, 1, "Edited first note #work");
    fp = fopen(test_file, "r");
    assert(fp != NULL);
    assert(fgets(buf, sizeof(buf), fp) != NULL);
    assert(strstr(buf, "Edited first note #work") != NULL);
    fclose(fp);

    /* 5. Test deleting line 1 */
    delete_line(test_file, 1);
    fp = fopen(test_file, "r");
    assert(fp != NULL);
    assert(fgets(buf, sizeof(buf), fp) != NULL);
    assert(strstr(buf, "Second automated note #workshop #todo") != NULL);
    assert(fgets(buf, sizeof(buf), fp) == NULL);
    fclose(fp);

    /* 6. Test exporting notes to Markdown */
    export_notes(test_file, export_file);
    fp = fopen(export_file, "r");
    assert(fp != NULL);
    assert(fgets(buf, sizeof(buf), fp) != NULL);
    assert(strstr(buf, "# Termux File Manager Notes Backup") != NULL);
    assert(fgets(buf, sizeof(buf), fp) != NULL); /* blank line */
    assert(fgets(buf, sizeof(buf), fp) != NULL);
    assert(strstr(buf, "Second automated note #workshop #todo") != NULL);
    fclose(fp);

    remove(test_file);
    remove(export_file);
    printf(GREEN "\nAll unit tests passed successfully!\n" RESET);
    return 0;
}
