#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50


void to_lower(char *str) {
    for (int i = 0; str[i]; i++)
        str[i] = tolower(str[i]);
}


void clean_word(char *word) {
    int len = strlen(word);
    if (ispunct(word[len - 1]))
        word[len - 1] = '\0';
}

int main() {
    char paragraph[1000];
    char *words[MAX_WORDS];
    int count[MAX_WORDS] = {0};
    int total_words = 0;

    printf("Enter a paragraph:\n");
    fgets(paragraph, sizeof(paragraph), stdin);

    char *token = strtok(paragraph, " \n");
    while (token != NULL) {
        clean_word(token);
        to_lower(token);

        int found = 0;
        for (int i = 0; i < total_words; i++) {
            if (strcmp(words[i], token) == 0) {
                count[i]++;
                found = 1;
                break;
            }
        }

        if (!found && total_words < MAX_WORDS) {
            words[total_words] = malloc(strlen(token) + 1);
            strcpy(words[total_words], token);
            count[total_words]++;
            total_words++;
        }

        token = strtok(NULL, " \n");
    }

    printf("\nWord Frequencies:\n");
    for (int i = 0; i < total_words; i++) {
        printf("%s: %d\n", words[i], count[i]);
        free(words[i]);
    }

    return 0;
}
