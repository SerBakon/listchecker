#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_USERS 10000
#define MAX_NAME_LEN 256

// Trim newline & trailing spaces
void trim(char *s) {
    char *p = s + strlen(s) - 1;
    while (p >= s && isspace((unsigned char)*p)) {
        *p-- = '\0';
    }
}

// Check if name already exists in list
int exists(char list[][MAX_NAME_LEN], int count, const char *name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(list[i], name) == 0)
            return 1;
    }
    return 0;
}

// Check if line should be ignored
int skip_line(const char *line) {
    if (strstr(line, "followed by") != NULL) return 1;
    if (strchr(line, '.') != NULL) return 1;
    return 0;
}

// Read file into array
int read_file(const char *filename, char list[][MAX_NAME_LEN]) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        fprintf(stderr, "Error: cannot open %s\n", filename);
        exit(1);
    }

    char line[MAX_NAME_LEN];
    int count = 0;
    while (fgets(line, sizeof(line), fp)) {
        trim(line);
        if (strlen(line) == 0 || skip_line(line)) continue;
        if (!exists(list, count, line))
            strncpy(list[count++], line, MAX_NAME_LEN - 1);
    }

    fclose(fp);
    return count;
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <inputfile1> <inputfile2> <saved>\n", argv[0]);
        return 1;
    }

    char list1[MAX_USERS][MAX_NAME_LEN];
    char list2[MAX_USERS][MAX_NAME_LEN];
    char saved[MAX_USERS][MAX_NAME_LEN];

    int count1 = read_file(argv[1], list1);
    int count2 = read_file(argv[2], list2);
    int saved_count = read_file(argv[3], saved);

    // Print names in file2 that are not in file1 and not in saved
    for (int i = 0; i < count2; i++) {
        if (!exists(list1, count1, list2[i]) && !exists(saved, saved_count, list2[i])) {
            printf("%s\n", list2[i]);
        }
    }

    return 0;
}
