#include <stdio.h>
#include <string.h>
#include <ctype.h>
char matrix[5][5];
void generateMatrix(char key[]) {
    char alpha[] = "ABCDEFGHIKLMNOPQRSTUVWXYZ";
    int used[26] = {0}, k = 0;
    for (int i = 0; key[i]; i++) {
        char ch = toupper(key[i]);
        if (ch == 'J') ch = 'I';
        if (ch >= 'A' && ch <= 'Z' && !used[ch-'A']) {
            matrix[k/5][k%5] = ch;
            used[ch-'A'] = 1;
            k++;
        }
    }

    for (int i = 0; alpha[i]; i++) {
        char ch = alpha[i];
        if (!used[ch-'A']) {
            matrix[k/5][k%5] = ch;
            used[ch-'A'] = 1;
            k++;
        }
    }
}

void findPos(char ch, int *r, int *c) {
    if (ch == 'J') ch = 'I';

    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++)
            if (matrix[i][j] == ch) {
                *r = i;
                *c = j;
                return;
            }
}

int main() {
    char key[100], cipher[300], plain[300];
    int n = 0;

    printf("Enter keyword: ");
    fgets(key, sizeof(key), stdin);

    printf("Enter ciphertext: ");
    fgets(cipher, sizeof(cipher), stdin);

    generateMatrix(key);

    for (int i = 0; cipher[i]; i++)
        if (isalpha((unsigned char)cipher[i]))
            cipher[n++] = toupper((unsigned char)cipher[i]);

    cipher[n] = '\0';

    if (n % 2 != 0) {
        printf("Invalid ciphertext length!\n");
        return 1;
    }

    int k = 0;

    for (int i = 0; i < n; i += 2) {
        int r1, c1, r2, c2;

        findPos(cipher[i], &r1, &c1);
        findPos(cipher[i+1], &r2, &c2);

        if (r1 == r2) {
            plain[k++] = matrix[r1][(c1+4)%5];
            plain[k++] = matrix[r2][(c2+4)%5];
        }
        else if (c1 == c2) {
            plain[k++] = matrix[(r1+4)%5][c1];
            plain[k++] = matrix[(r2+4)%5][c2];
        }
        else {
            plain[k++] = matrix[r1][c2];
            plain[k++] = matrix[r2][c1];
        }
    }

    plain[k] = '\0';

    printf("\nPlayfair Matrix:\n");
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++)
            printf("%c ", matrix[i][j]);
        printf("\n");
    }

    printf("\nCiphertext : %s\n", cipher);
    printf("Plaintext  : %s\n", plain);

    return 0;
}
