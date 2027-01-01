
#include <stdio.h>
#include <string.h>
#include <ctype.h>

char decrypt_symbol(const char *s, int *bytes)
{
    *bytes = 1;

    if (strncmp(s, "‡", 3) == 0) {
        *bytes = 3;
        return 'o';
    }
    if (strncmp(s, "†", 3) == 0) {
        *bytes = 3;
        return 'd';
    }
    if (strncmp(s, "¶", 2) == 0) {
        *bytes = 2;
        return 'v';
    }
    if (strncmp(s, "—", 3) == 0) {
        *bytes = 3;
        return 'c';
    }

    switch (*s) {
        case '5': return 'a';
        case '3': return 'g';
        case '0': return 'l';
        case ')': return 's';
        case '6': return 'i';
        case '*': return 'n';
        case ';': return 't';
        case '4': return 'h';
        case '8': return 'e';
        case '2': return 'b';
        case '.': return 'p';
        case ']': return 'w';
        case ':': return 'y';
        case '(': return 'r';
        case '9': return 'm';
        case '?': return 'u';
        case '1': return 'f';
        default: return '\0';
    }
}

int main()
{
    char ciphertext[4096];
    int bytes;
    char result[4096];
    int j = 0;

    printf("Enter the ciphertext:\n");

    while (fgets(ciphertext, sizeof(ciphertext), stdin)) {

        for (int i = 0; ciphertext[i] != '\0'; ) {

            if (isspace((unsigned char)ciphertext[i])) {
                i++;
                continue;
            }

            char ch = decrypt_symbol(&ciphertext[i], &bytes);

            if (ch != '\0') {
                result[j++] = ch;
            }

            i += bytes;
        }
        
        if (strchr(ciphertext, '\n') == NULL)
            break;
    }

    result[j] = '\0';

    printf("\nDecrypted message:\n");
    printf("%s\n", result);

    return 0;
}
