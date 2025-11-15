/*
 *	CAST-128 CLI Utility for Windows
 *	Based on Steve Reid's CAST-128 implementation
 *	Enhanced with CBC mode, PKCS#7 padding, and file encryption
 *	100% Public Domain - no warranty
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "cast.h"

#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#endif

#define BLOCK_SIZE 8
#define MAX_KEY_SIZE 16
#define VERSION "1.0"

/* PKCS#7 padding */
void add_padding(u8* block, int data_len) {
    int padding_len = BLOCK_SIZE - data_len;
    for (int i = data_len; i < BLOCK_SIZE; i++) {
        block[i] = (u8)padding_len;
    }
}

int remove_padding(u8* block) {
    u8 padding_len = block[BLOCK_SIZE - 1];
    if (padding_len < 1 || padding_len > BLOCK_SIZE) {
        return -1; /* Invalid padding */
    }
    /* Verify padding */
    for (int i = BLOCK_SIZE - padding_len; i < BLOCK_SIZE; i++) {
        if (block[i] != padding_len) {
            return -1;
        }
    }
    return BLOCK_SIZE - padding_len;
}

/* XOR two blocks */
void xor_blocks(u8* dest, u8* src1, u8* src2) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        dest[i] = src1[i] ^ src2[i];
    }
}

/* Generate random IV */
void generate_iv(u8* iv) {
    srand((unsigned int)time(NULL));
    for (int i = 0; i < BLOCK_SIZE; i++) {
        iv[i] = (u8)(rand() % 256);
    }
}

/* Simple key derivation from password */
void derive_key(const char* password, u8* key, int key_len) {
    int pwd_len = (int)strlen(password);
    memset(key, 0, key_len);
    
    /* Simple hash-based key derivation */
    for (int i = 0; i < key_len; i++) {
        for (int j = 0; j < pwd_len; j++) {
            key[i] ^= (u8)((password[j] + i * 7 + j * 13) % 256);
        }
        /* Add some entropy */
        key[i] ^= (u8)((i * 31 + pwd_len * 17) % 256);
    }
}

/* Encrypt file in CBC mode */
int encrypt_file(const char* input_file, const char* output_file, const char* password) {
    FILE *in = NULL, *out = NULL;
    cast_key key;
    u8 key_bytes[MAX_KEY_SIZE];
    u8 iv[BLOCK_SIZE];
    u8 prev_block[BLOCK_SIZE];
    u8 plain_block[BLOCK_SIZE];
    u8 temp_block[BLOCK_SIZE];
    u8 cipher_block[BLOCK_SIZE];
    size_t bytes_read;
    int ret = 0;

    /* Open files */
    in = fopen(input_file, "rb");
    if (!in) {
        fprintf(stderr, "Ошибка: Не могу открыть файл '%s' для чтения\n", input_file);
        return 1;
    }

    out = fopen(output_file, "wb");
    if (!out) {
        fprintf(stderr, "Ошибка: Не могу создать файл '%s'\n", output_file);
        fclose(in);
        return 1;
    }

    /* Derive key from password */
    derive_key(password, key_bytes, MAX_KEY_SIZE);
    cast_setkey(&key, key_bytes, MAX_KEY_SIZE);

    /* Generate and write IV */
    generate_iv(iv);
    if (fwrite(iv, 1, BLOCK_SIZE, out) != BLOCK_SIZE) {
        fprintf(stderr, "Ошибка записи IV\n");
        ret = 1;
        goto cleanup;
    }

    memcpy(prev_block, iv, BLOCK_SIZE);

    /* Process file block by block */
    while (1) {
        bytes_read = fread(plain_block, 1, BLOCK_SIZE, in);
        
        if (bytes_read == 0) {
            break;
        }

        /* If last block and not full, add padding */
        if (bytes_read < BLOCK_SIZE) {
            add_padding(plain_block, (int)bytes_read);
        }

        /* CBC: plaintext XOR previous ciphertext */
        xor_blocks(temp_block, plain_block, prev_block);
        
        /* Encrypt block */
        cast_encrypt(&key, temp_block, cipher_block);
        
        /* Write encrypted block */
        if (fwrite(cipher_block, 1, BLOCK_SIZE, out) != BLOCK_SIZE) {
            fprintf(stderr, "Ошибка записи зашифрованных данных\n");
            ret = 1;
            goto cleanup;
        }

        /* Save for next iteration */
        memcpy(prev_block, cipher_block, BLOCK_SIZE);

        /* If we read less than a full block, we're done */
        if (bytes_read < BLOCK_SIZE) {
            break;
        }
    }

    /* If file size is exact multiple of block size, add padding block */
    if (bytes_read == BLOCK_SIZE) {
        memset(plain_block, BLOCK_SIZE, BLOCK_SIZE); /* Full padding block */
        xor_blocks(temp_block, plain_block, prev_block);
        cast_encrypt(&key, temp_block, cipher_block);
        if (fwrite(cipher_block, 1, BLOCK_SIZE, out) != BLOCK_SIZE) {
            fprintf(stderr, "Ошибка записи блока padding\n");
            ret = 1;
            goto cleanup;
        }
    }

    printf("✓ Файл успешно зашифрован: %s\n", output_file);

cleanup:
    if (in) fclose(in);
    if (out) fclose(out);
    
    /* Wipe sensitive data */
    memset(key_bytes, 0, sizeof(key_bytes));
    memset(&key, 0, sizeof(key));
    memset(iv, 0, sizeof(iv));
    
    return ret;
}

/* Decrypt file in CBC mode */
int decrypt_file(const char* input_file, const char* output_file, const char* password) {
    FILE *in = NULL, *out = NULL;
    cast_key key;
    u8 key_bytes[MAX_KEY_SIZE];
    u8 iv[BLOCK_SIZE];
    u8 prev_block[BLOCK_SIZE];
    u8 cipher_block[BLOCK_SIZE];
    u8 temp_block[BLOCK_SIZE];
    u8 plain_block[BLOCK_SIZE];
    size_t bytes_read;
    int ret = 0;
    int is_last_block = 0;

    /* Open files */
    in = fopen(input_file, "rb");
    if (!in) {
        fprintf(stderr, "Ошибка: Не могу открыть файл '%s' для чтения\n", input_file);
        return 1;
    }

    out = fopen(output_file, "wb");
    if (!out) {
        fprintf(stderr, "Ошибка: Не могу создать файл '%s'\n", output_file);
        fclose(in);
        return 1;
    }

    /* Derive key from password */
    derive_key(password, key_bytes, MAX_KEY_SIZE);
    cast_setkey(&key, key_bytes, MAX_KEY_SIZE);

    /* Read IV */
    if (fread(iv, 1, BLOCK_SIZE, in) != BLOCK_SIZE) {
        fprintf(stderr, "Ошибка: Файл слишком короткий или поврежден\n");
        ret = 1;
        goto cleanup;
    }

    memcpy(prev_block, iv, BLOCK_SIZE);

    /* Process file block by block */
    while (1) {
        bytes_read = fread(cipher_block, 1, BLOCK_SIZE, in);
        
        if (bytes_read == 0) {
            break;
        }

        if (bytes_read < BLOCK_SIZE) {
            fprintf(stderr, "Ошибка: Некорректный размер зашифрованного файла\n");
            ret = 1;
            goto cleanup;
        }

        /* Check if this is the last block */
        is_last_block = (fgetc(in) == EOF);
        if (!is_last_block) {
            fseek(in, -1, SEEK_CUR); /* Go back one byte */
        }

        /* Decrypt block */
        cast_decrypt(&key, cipher_block, temp_block);
        
        /* CBC: XOR with previous ciphertext */
        xor_blocks(plain_block, temp_block, prev_block);

        /* If last block, remove padding */
        if (is_last_block) {
            int valid_bytes = remove_padding(plain_block);
            if (valid_bytes < 0) {
                fprintf(stderr, "Ошибка: Неверный пароль или поврежденный файл\n");
                ret = 1;
                goto cleanup;
            }
            
            if (fwrite(plain_block, 1, valid_bytes, out) != (size_t)valid_bytes) {
                fprintf(stderr, "Ошибка записи расшифрованных данных\n");
                ret = 1;
                goto cleanup;
            }
        } else {
            if (fwrite(plain_block, 1, BLOCK_SIZE, out) != BLOCK_SIZE) {
                fprintf(stderr, "Ошибка записи расшифрованных данных\n");
                ret = 1;
                goto cleanup;
            }
        }

        /* Save for next iteration */
        memcpy(prev_block, cipher_block, BLOCK_SIZE);
    }

    printf("✓ Файл успешно расшифрован: %s\n", output_file);

cleanup:
    if (in) fclose(in);
    if (out) fclose(out);
    
    /* Wipe sensitive data */
    memset(key_bytes, 0, sizeof(key_bytes));
    memset(&key, 0, sizeof(key));
    memset(iv, 0, sizeof(iv));
    
    return ret;
}

void print_usage(const char* prog_name) {
    printf("\n");
    printf("CAST-128 File Encryption Utility v%s\n", VERSION);
    printf("=====================================\n\n");
    printf("Использование:\n");
    printf("  %s -e <входной_файл> <выходной_файл> <пароль>    Зашифровать файл\n", prog_name);
    printf("  %s -d <входной_файл> <выходной_файл> <пароль>    Расшифровать файл\n", prog_name);
    printf("\n");
    printf("Опции:\n");
    printf("  -e    Режим шифрования\n");
    printf("  -d    Режим дешифрования\n");
    printf("  -h    Показать эту справку\n");
    printf("\n");
    printf("Примеры:\n");
    printf("  %s -e document.txt document.enc MySecretPass123\n", prog_name);
    printf("  %s -d document.enc document.txt MySecretPass123\n", prog_name);
    printf("\n");
    printf("Примечания:\n");
    printf("  - Использует алгоритм CAST-128 в режиме CBC\n");
    printf("  - Размер ключа: 128 бит\n");
    printf("  - Размер блока: 64 бит\n");
    printf("  - Padding: PKCS#7\n");
    printf("\n");
}

int main(int argc, char** argv) {
    /* Set console to UTF-8 for Windows */
    #ifdef _WIN32
    system("chcp 65001 > nul");
    #endif

    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0) {
        print_usage(argv[0]);
        return 0;
    }

    if (argc != 5) {
        fprintf(stderr, "Ошибка: Неверное количество аргументов\n");
        print_usage(argv[0]);
        return 1;
    }

    const char* mode = argv[1];
    const char* input_file = argv[2];
    const char* output_file = argv[3];
    const char* password = argv[4];

    /* Validate password */
    if (strlen(password) < 4) {
        fprintf(stderr, "Ошибка: Пароль слишком короткий (минимум 4 символа)\n");
        return 1;
    }

    if (strcmp(mode, "-e") == 0) {
        printf("Шифрование файла '%s'...\n", input_file);
        return encrypt_file(input_file, output_file, password);
    } 
    else if (strcmp(mode, "-d") == 0) {
        printf("Расшифровка файла '%s'...\n", input_file);
        return decrypt_file(input_file, output_file, password);
    } 
    else {
        fprintf(stderr, "Ошибка: Неизвестный режим '%s'\n", mode);
        print_usage(argv[0]);
        return 1;
    }

    return 0;
}

