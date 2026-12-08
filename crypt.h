#ifndef CRYPT_H
#define CRYPT_H

typedef enum
{
    SUCCESS,
    FILE_ERROR,
    INVALID_KEY,
    ALREADY_ENCRYPTED,
    INVALID_FILE,
    NOT_ENCRYPTED,
    WRONG_KEY
} CryptStatus;

CryptStatus encrypt(char *file, char *key);
CryptStatus decrypt(char *file, char *key);

#endif
