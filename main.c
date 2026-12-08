#include <stdio.h>
#include <string.h>

#include "crypt.h"

typedef enum
{
    ENCRYPT,
    DECRYPT,
    INVALID_COMMAND
} Operation;

int main(int argc, char *argv[])
{
    Operation operation;
    CryptStatus status;

    if (argc != 4)
    {
        printf("Usage: crypt (-e/-d) filename key\n");
        return 1;
    }

    if (strcmp(argv[1], "-e") == 0)
    {
        operation = ENCRYPT;
    }
    else if (strcmp(argv[1], "-d") == 0)
    {
        operation = DECRYPT;
    }
    else
    {
        operation = INVALID_COMMAND;
    }

    switch (operation)
    {
        case ENCRYPT:
            status = encrypt(argv[2], argv[3]);
            break;

        case DECRYPT:
            status = decrypt(argv[2], argv[3]);
            break;

        default:
            printf("Invalid Command\n");
            return 1;
    }

    switch (status)
    {
        case SUCCESS:
            if (operation == ENCRYPT)
            {
                printf("Encrypted successfully\n");
            }
            else
            {
                printf("Decrypted successfully\n");
            }
            break;

        case FILE_ERROR:
            printf("File error\n");
            break;

        case INVALID_KEY:
            printf("Invalid Key. Use a number from 0 to 255.\n");
            break;

        case ALREADY_ENCRYPTED:
            printf("File is already encrypted.\n");
            break;

        case INVALID_FILE:
            printf("Invalid File\n");
            break;

        case NOT_ENCRYPTED:
            printf("File is not encrypted.\n");
            break;

        case WRONG_KEY:
            printf("Wrong Key.\n");
            break;
    }

    return status == SUCCESS ? 0 : 1;
}
