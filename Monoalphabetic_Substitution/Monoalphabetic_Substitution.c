
#include <stdio.h>
#include <ctype.h>
#include <string.h>

int main()
{
    char plain[] = "abcdefghijklmnopqrstuvwxyz";
    char cipher[] = "CIPHERABDGJKLMNOQSTUVWXYZ";
    char text[200], result[200];
    int choice;

    printf("MONOALPHABETIC CIPHER\n");
    printf("1. Encryption\n");
    printf("2. Decryption\n");

    printf("Enter your choice: ");
    scanf("%d", &choice);

    getchar();

    printf("Enter the message: ");
    fgets(text, sizeof(text), stdin);

    for (int i = 0; text[i] != '\0'; i++)
    {
        char ch = text[i];

        if (isalpha((unsigned char)ch))
        {
            int index = tolower((unsigned char)ch) - 'a';

            if (choice == 1)
                result[i] = cipher[index];
            else if (choice == 2)
                result[i] = plain[strchr(cipher, toupper((unsigned char)ch)) - cipher];
            else
            {
                printf("Invalid choice!\n");
                return 1;
            }
        }
        else
        {
            result[i] = ch;
        }
    }

    result[strlen(text)] = '\0';

    if (choice == 1)
        printf("\nEncrypted message: %s", result);
    else if (choice == 2)
        printf("\nDecrypted message: %s", result);

    return 0;
}
