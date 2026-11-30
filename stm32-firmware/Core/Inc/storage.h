#ifndef __STORAGE_H__
#define __STORAGE_H__

#include <common.h>
#include <stdlib.h>
#include <base32.h>
#include <string.h>
#include <stdio.h>
#include <main.h>
#define STORAGE_NAME_MAXLEN 16
#define STORAGE_KEY_MAXLEN 64



typedef struct storage_struct {
    char name[STORAGE_NAME_MAXLEN];
    uint8_t key[STORAGE_KEY_MAXLEN];
    int key_len;
} storage_data_t;

extern uint8_t key_ret[(STORAGE_KEY_MAXLEN * BITS_PER_BASE32) / BITS_PER_BYTE];
extern int storage_size;
extern storage_data_t* storage_data;
int storage_num_stored();
void freeStorageData();
void initializeStorageData(const char* data);
void storage_get(storage_data_t **data, uint8_t n);
char* readAndProcessData(uint8_t* RxData, int dataSize);

#endif
