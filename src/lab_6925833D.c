#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_1_PATH "file_1.txt"
#define FILE_2_PATH "file_2.txt"
#define MAX_LINE_LEN 1024
int compare_files(FILE *file_1, FILE *file_2,
                  char *line_1, char *line_2, int *line_number) {
    int current_line = 0;

    while (1) {
        char *res_1 = fgets(line_1, MAX_LINE_LEN, file_1);
        char *res_2 = fgets(line_2, MAX_LINE_LEN, file_2);
        current_line++;

        if (res_1 == NULL && res_2 == NULL) {
            return 0;
        }

        if (res_1 == NULL) {
            line_1[0] = '\0';
            *line_number = current_line;
            return 1;
        }

        if (res_2 == NULL) {
            line_2[0] = '\0';
            *line_number = current_line;
            return 1;
        }

        if (strcmp(line_1, line_2) != 0) {
            *line_number = current_line;
            return 1;
        }
    }
}

int main(void) {
    FILE *fp1 = fopen(FILE_1_PATH, "r");
    FILE *fp2 = fopen(FILE_2_PATH, "r");

    if (fp1 == NULL || fp2 == NULL) {
        perror("Error opening file");
        if (fp1 != NULL) {
            fclose(fp1);
        }
        if (fp2 != NULL) {
            fclose(fp2);
        }
        return EXIT_FAILURE;
    }

    char line_1[MAX_LINE_LEN];
    char line_2[MAX_LINE_LEN];
    int diff_line = 0;

    if (compare_files(fp1, fp2, line_1, line_2, &diff_line) != 0) {
        line_1[strcspn(line_1, "\r\n")] = '\0';
        line_2[strcspn(line_2, "\r\n")] = '\0';
        printf("file_1 [%d]: %s\n", diff_line, line_1);
        printf("file_2 [%d]: %s\n", diff_line, line_2);
    } else {
        printf("The two files are identical.\n");
    }

    fclose(fp1);
    fclose(fp2);
    return EXIT_SUCCESS;
}