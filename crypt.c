#define _XOPEN_SOURCE 700

#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "crypt.h"

#define MARKER1 "CRYPTV1"
#define MARKER2 "LUFFY"

static int get_key(char *key, int *k)
{
    char extra;

    if (sscanf(key, "%d%c", k, &extra) != 1 || *k < 0 || *k > 255)
    {
        return 0;
    }

    return 1;
}

CryptStatus encrypt(char *file, char *key)
{
    FILE *fp = fopen(file, "rb+");
    int ch, k;
    char buf[8];

    if (fp == NULL)
    {
        return FILE_ERROR;
    }

    if (!get_key(key, &k))
    {
        fclose(fp);
        return INVALID_KEY;
    }

    fseek(fp, 0, SEEK_END);

    if (ftell(fp) >= 7)
    {
        fseek(fp, -7, SEEK_END);

        if (fread(buf, 1, 7, fp) == 7)
        {
            buf[7] = '\0';

            if (strcmp(buf, MARKER1) == 0)
            {
                fclose(fp);
                return ALREADY_ENCRYPTED;
            }
        }
    }

    fseek(fp, 0, SEEK_END);
    fwrite(MARKER2, 1, 5, fp);
    rewind(fp);

    while ((ch = fgetc(fp)) != EOF)
    {
        ch ^= k;
        fseek(fp, -1, SEEK_CUR);
        fputc(ch, fp);
        fseek(fp, 0, SEEK_CUR);
    }

    fseek(fp, 0, SEEK_END);
    fwrite(MARKER1, 1, 7, fp);

    fclose(fp);
    return SUCCESS;
}

CryptStatus decrypt(char *file, char *key)
{
    FILE *fp = fopen(file, "rb+");
    int ch, k, i;
    long size;
    char buf1[8], buf2[6];

    if (fp == NULL)
    {
        return FILE_ERROR;
    }

    if (!get_key(key, &k))
    {
        fclose(fp);
        return INVALID_KEY;
    }

    fseek(fp, 0, SEEK_END);
    size = ftell(fp);

    if (size < 12)
    {
        fclose(fp);
        return INVALID_FILE;
    }

    fseek(fp, -7, SEEK_END);

    if (fread(buf1, 1, 7, fp) != 7)
    {
        fclose(fp);
        return INVALID_FILE;
    }
    buf1[7] = '\0';

    if (strcmp(buf1, MARKER1) != 0)
    {
        fclose(fp);
        return NOT_ENCRYPTED;
    }

    fseek(fp, -12, SEEK_END);

    if (fread(buf2, 1, 5, fp) != 5)
    {
        fclose(fp);
        return INVALID_FILE;
    }

    for (i = 0; i < 5; i++)
    {
        buf2[i] ^= k;
    }
    buf2[5] = '\0';

    if (strcmp(buf2, MARKER2) != 0)
    {
        fclose(fp);
        return WRONG_KEY;
    }

    rewind(fp);

    for (i = 0; i < size - 12; i++)
    {
        ch = fgetc(fp);
        ch ^= k;
        fseek(fp, -1, SEEK_CUR);
        fputc(ch, fp);
        fseek(fp, 0, SEEK_CUR);
    }

    fclose(fp);

    if (truncate(file, size - 12) != 0)
    {
        return FILE_ERROR;
    }

    return SUCCESS;
}
