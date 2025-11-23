#include <stdio.h>

#define MAX_COUNT 256  /* max count of lines in text */
#define MAX_LENGTH 512  /* max length of line */

/* Function to check if a character is in the given character array */
int in_massive(char c, char *mas);

/* Function to open a file based on the specified type and mode */
FILE *open_file(char type, char mode);

int main() {
    char type_of_input;                  /* Input source: file ('f') or console ('c') */
    FILE *f;                             /* Input/Output stream */
    int lines;                           /* Count of lines in the text */
    char text[MAX_COUNT][MAX_LENGTH];    /* Array to store the input text */
    char delimiters[MAX_LENGTH];         /* Array to store delimiters */
    char word[MAX_LENGTH];               /* Array to store the specified word */
    char *x;                             /* Pointer for traversing characters in the text */
    char *start;                         /* Pointer marking the start of a word in the text */
    int max_len;                         /* Maximum length of a word in line */
    int cnt;                             /* Counter for occurrences of words with the maximum length */
    int cnt_of_point[MAX_COUNT];         /* Array to store the count of start and end points of words with maximum length */
    char *points[MAX_COUNT][64];         /* Array to store start and end points of words with maximum length */
    int cnt_of_max[256];                 /* Array to store the count of max word for each line */
    int max_cnt;                         /* Maximum count of max word across all lines */
    int cnt_in_line;                     /* Counter for words in line */
    char type_of_output;                 /* Output destination: file ('f') or console ('c') */
    int ind;                             /* Index for traversing lines in the output loop */


    /* Info */
    printf("This program sorts the lines of text by the number of words of maximum\n"
           "length in them and replaces these words with the one entered after the text.\n");

    /* Input */
    /* Prompt for input source */
    printf("Input from file or console? (f/c)\n");
    type_of_input = getchar();  /* Read user input */
    getchar();                  /* Consume the newline character */

    /* Validate user input */
    while (type_of_input != 'f' && type_of_input != 'c') {
        printf("Something went wrong! Please enter 'f' or 'c':\n");  /* Prompt for valid input */
        type_of_input = getchar();                                   /* Read user input again */
        getchar();                                                   /* Consume the newline character */
    }

    f = open_file(type_of_input, 'r');  /* Open file for reading based on user input */

    /* Read the count of lines from the file if console input */
    if (type_of_input == 'c') printf("Enter the count of lines (limit %i):\n", MAX_COUNT);
    fscanf(f, "%i", &lines);
    fgetc(f);  /* Consume the newline character */

    if (type_of_input == 'c') printf("Enter the text (limit %i):\n", MAX_LENGTH);
    for (int i = 0; i < lines; ++i) {
        fgets(text[i], 512, f); /* Read text */
    }

    if (type_of_input == 'c') printf("Enter delimiters (limit 128):\n");
    fgets(delimiters, 128, f); /* Read delimiters */

    if (type_of_input == 'c') printf("Enter the word (limit 128):\n");
    fscanf(f, "%s", word); /* Read the word */

    /* Close the file if input is from a file */
    if (type_of_input == 'f') fclose(f);

    /* Logic */
    max_cnt = 0;  /* Initialize the maximum count of words with the maximum length */
    for (int i = 0; i < lines; ++i) {
        for (x = text[i], start = text[i], max_len = 0, cnt_in_line = 0; *x != '\0'; ++x) {
            if (in_massive(*x, delimiters)) {
                if (x - start > 0) ++cnt_in_line;
                if (x - start > max_len) {
                    max_len = x - start;      /* Update maximum length of a word in the current line */
                    cnt = 1;                  /* Reset the counter for occurrences of words with the maximum length */
                    cnt_of_point[i] = 2;      /* Reset the count of start and end points in the current line */
                } else if (x - start == max_len) {
                    ++cnt;                    /* Increment the counter for occurrences of words with the maximum length */
                    cnt_of_point[i] += 2;     /* Increment the count of start and end points in the current line */
                }
                if (x - start >= max_len) {
                    points[i][cnt_of_point[i] - 2] = start;  /* Store the start point of the word with the maximum length */
                    points[i][cnt_of_point[i] - 1] = x;      /* Store the end point of the word with the maximum length */
                }
                start = x + 1;  /* Move the start pointer to the next character */
            }
        }
        if (cnt_in_line % 2 == 1) {
            points[i][0] = NULL;
            cnt = 0;
        }
        cnt_of_max[i] = cnt;  /* Store the count of words with the maximum length in the current line */
        if (cnt > max_cnt) max_cnt = cnt;  /* Update the maximum count of words with the maximum length */
    }

    /* Output */
    printf("Output to file or console? (f/c)\n");    /* Prompt user for output destination */
    getchar();                                       /* Consume the newline character */
    type_of_output = getchar();                      /* Read user input */
    getchar();                                       /* Consume the newline character */

    /* Validate user input for output destination */
    while (type_of_output != 'f' && type_of_output != 'c') {
        printf("Something went wrong! Please enter 'f' or 'c':\n");   /* Prompt for valid input */
        type_of_output = getchar();                                   /* Read user input again */
        getchar();                                                    /* Consume the newline character */
    }

    f = open_file(type_of_output, 'w');  /* Open file for writing based on user input */

    if (type_of_output == 'c') printf("Answer:\n");  /* Display answer prompt if output is to the console */

    ind = 0;  /* Initialize index for traversing lines in the output loop */
    for (int j = max_cnt; j >= 0; --j) {
        for (int i = 0; i < lines; ++i) {
            if (cnt_of_max[i] == j) {
                if (ind != i) {
                    for (x = text[i], cnt = 0; *x != '\0'; ++x) {
                        if (x == points[i][cnt]) {
                            fprintf(f, "%s", word);      /* Output the specified word instead of the word with maximum length */
                            x = points[i][cnt + 1];       /* Move to the end point of the word with the maximum length */
                            cnt += 2;
                        }
                        fprintf(f, "%c", *x);  /* Output the current character */
                    }
                }
                ++ind;  /* Increment the index for traversing lines */
            }
        }
    }


    /* Close the file if output is to a file */
    if (type_of_output == 'f') fclose(f);

    return 0;
}

int in_massive(char c, char *mas) {
    int res;     /* Result variable indicating presence (1) or absence (0) of the character */
    char *x;     /* Pointer for traversing characters in the array */

    res = 0;     /* Initialize the result as character not present in the array */

    for (x = mas; *x != '\0'; ++x) {
        if (c == *x) res = 1;  /* Set the result to 1 if the character is found in the array */
    }

    return res;  /* Return the final result */
}

FILE *open_file(char type, char mode) {
    FILE *f;  /* FILE pointer for the opened file or standard input/output stream */
    char filename[MAX_LENGTH];  /* Array to store the file name if input source is a file */
    if (type == 'f') {
        printf("Please enter the file name (limit: %i):\n", MAX_LENGTH);
        scanf("%s", filename);
        /* Attempt to open the file based on the specified mode */
        if (mode == 'r') f = fopen(filename, "r");
        else f = fopen(filename, "w");

        /* Handle the case when the file opening fails */
        while (f == NULL) {
            printf("Something went wrong! Please enter the file name again:\n");
            scanf("%s", filename);
            /* Retry opening the file based on the specified mode */
            if (mode == 'r') f = fopen(filename, "r");
            else f = fopen(filename, "w");
        }
    } else {
        /* Return standard input or output stream based on the specified mode */
        if (mode == 'r') f = stdin;
        else f = stdout;
    }
    return f;  /* Return the FILE pointer to the opened file or standard input/output stream */
}