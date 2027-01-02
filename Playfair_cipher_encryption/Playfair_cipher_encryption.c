
#include <stdio.h>
#include <string.h>
#include <ctype.h>

char matrix[5][5] = {
    {'M', 'F', 'H', 'I', 'K'},
    {'U', 'N', 'O', 'P', 'Q'},
    {'Z', 'V', 'W', 'X', 'Y'},
    {'E', 'L', 'A', 'R', 'G'},
    {'D', 'S', 'T', 'B', 'C'}
};

void findPosition(char ch, int *row, int *col)
{
    if (ch == 'J')
        ch = 'I';

    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (matrix[i][j] == ch)
            {
                *row = i;
                *col = j;
                return;
            }
        }
    }
}

int main()
{
    char message[200], text[200], encrypted[300];
    int len = 0, k = 0;

    printf("Enter the message: ");
    fgets(message, sizeof(message), stdin);

    // Remove spaces and non-alphabetic characters
    for (int i = 0; message[i] != '\0'; i++)
    {
        if (isalpha((unsigned char)message[i]))
        {
            text[len++] = toupper((unsigned char)message[i]);
        }
    }

    text[len] = '\0';

    // Replace J with I
    for (int i = 0; i < len; i++)
    {
        if (text[i] == 'J')
            text[i] = 'I';
    }

    // Prepare pairs and insert X between repeated letters
    char prepared[300];
    int p = 0;

    for (int i = 0; i < len; )
    {
        prepared[p++] = text[i];

        if (i + 1 < len && text[i] == text[i + 1])
        {
            prepared[p++] = 'X';
            i++;
        }
        else if (i + 1 < len)
        {
            prepared[p++] = text[i + 1];
            i += 2;
        }
        else
        {
            prepared[p++] = 'X';
            i++;
        }
    }

    printf("\nPrepared plaintext: ");
    for (int i = 0; i < p; i++)
        printf("%c", prepared[i]);

    // Encrypt each pair
    for (int i = 0; i < p; i += 2)
    {
        int r1, c1, r2, c2;

        findPosition(prepared[i], &r1, &c1);
        findPosition(prepared[i + 1], &r2, &c2);

        if (r1 == r2)
        {
            encrypted[k++] = matrix[r1][(c1 + 1) % 5];
            encrypted[k++] = matrix[r2][(c2 + 1) % 5];
        }
        else if (c1 == c2)
        {
            encrypted[k++] = matrix[(r1 + 1) % 5][c1];
            encrypted[k++] = matrix[(r2 + 1) % 5][c2];
        }
        else
        {
            encrypted[k++] = matrix[r1][c2];
            encrypted[k++] = matrix[r2][c1];
        }
    }

    encrypted[k] = '\0';

    printf("\n\nEncrypted message: ");
    for (int i = 0; i < k; i++)
    {
        printf("%c", encrypted[i]);
        if (i % 2 == 1)
            printf(" ");
    }

    printf("\n");

    return 0;
}
