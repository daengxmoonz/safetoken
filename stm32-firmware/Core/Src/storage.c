#include <storage.h>


int storage_size = 0;
storage_data_t* storage_data = NULL;
uint8_t key_ret[(STORAGE_KEY_MAXLEN * BITS_PER_BASE32) / BITS_PER_BYTE];

//void initializeStorageData(const char* data) {
//    int index = 0;
//    const char* delimiter1 = ",";
//    const char* delimiter2 = "/";
//
//    // Salin data ke string yang dapat diubah
//    char* data_copy = (char*)malloc(strlen(data) + 1);
//    strcpy(data_copy, data);
//
//    // Mulai parsing
//    char* token1 = strtok(data_copy, delimiter1);
//
//    while (token1 != NULL) {
//        // Reallocate memory for storage_data when needed
//        storage_size += 1;  // Increment the size
//        storage_data = realloc(storage_data, storage_size * sizeof(storage_data_t));
//        if (!storage_data) {
//            // Handle memory allocation failure
//            fprintf(stderr, "Memory allocation error\n");
//            exit(EXIT_FAILURE);
//        }
//
//        // Token pertama adalah nama, token2 adalah key, dan token3 adalah panjang key
//        char name[STORAGE_NAME_MAXLEN], key[STORAGE_KEY_MAXLEN];
//        int key_len;
//
//        sscanf(token1, "%[^/]/%[^/]/%d", name, key, &key_len);
//
//        strcpy(storage_data[index].name, name);
//        memcpy(storage_data[index].key, key, strlen(key) + 1);
//        storage_data[index].key_len = key_len;
//
//        index++;
//
//        // Baca token selanjutnya
//        token1 = strtok(NULL, delimiter1);
//    }
//
//    // Selalu pastikan untuk mengosongkan memori yang dialokasikan
//    free(data_copy);
//}


void initializeStorageData(const char* data) {
    int index = 0;
    const char* delimiter1 = ",";
    const char* delimiter2 = "/";
    const char* delimiter3 = "+";
	storage_size = 0;
	memset(storage_data[index].name, 0, sizeof(storage_data[index].name));
	memset(storage_data[index].key, 0, sizeof(storage_data[index].key));

    // Temukan panjang data sebelum karakter '+'
    const char* plus_sign = strchr(data, '+');
    int data_length = plus_sign ? (plus_sign - data) : strlen(data);

    // Salin data ke string yang dapat diubah
    char* data_copy = (char*)malloc(data_length + 1);
    strncpy(data_copy, data, data_length);
    data_copy[data_length] = '\0';

    // Mulai parsing
    char* token1 = strtok(data_copy, delimiter1);

    while (token1 != NULL) {
        storage_data[index].key_len = 0;
        // Reallocate memory for storage_data when needed
        storage_size += 1;  // Increment the size
        storage_data = realloc(storage_data, storage_size * sizeof(storage_data_t));
        if (!storage_data) {
            // Handle memory allocation failure
            fprintf(stderr, "Memory allocation error\n");
            exit(EXIT_FAILURE);
        }

        // Token pertama adalah nama, token2 adalah key
        char name[STORAGE_NAME_MAXLEN], key[STORAGE_KEY_MAXLEN];

        // Mendapatkan panjang key secara otomatis
        int key_len = strlen(strchr(token1, '/') + 1);

        sscanf(token1, "%[^/]/%[^/]", name, key);


        strcpy(storage_data[index].name, name);
        memcpy(storage_data[index].key, key, key_len);
        storage_data[index].key_len = key_len;

        index++;

        // Baca token selanjutnya
        token1 = strtok(NULL, delimiter1);
    }

    // Selalu pastikan untuk mengosongkan memori yang dialokasikan
    free(data_copy);
}



void freeStorageData() {
    for (int i = 0; i < storage_size; i++) {
        // No need to free memory for name and key since they are not dynamically allocated
    }
    free(storage_data);
}



char name_ret[STORAGE_NAME_MAXLEN];

storage_data_t ret = {.key_len = 0 };

void storage_get(storage_data_t **data, uint8_t n) {
    if (!data || n >= storage_size) {
        *data = NULL;
        return;
    }

    for (int i = 0; i < STORAGE_NAME_MAXLEN; i++) {
        name_ret[i] = storage_data[n].name[i];
    }

    ret.key_len = base32_decode(key_ret, (char *)(storage_data[n].key), storage_data[n].key_len);
    *data = &ret;
}

char* readAndProcessData(uint8_t* RxData, int dataSize) {
    // Buffer untuk menyimpan data sebelum pemrosesan lebih lanjut
    char* buffer = NULL;
    int bufferIndex = 0;

    // Proses data hingga menemukan delimiter '+'
    for (int i = 0; i < dataSize; i++) {
        if (RxData[i] == '+') {
            break;  // Hentikan pemrosesan saat menemukan karakter '+'
        } else {
            // Realokasi atau alokasi awal untuk buffer
            buffer = realloc(buffer, (bufferIndex + 1) * sizeof(char));
            if (!buffer) {
                // Handle memory allocation failure
                fprintf(stderr, "Memory allocation error\n");
                exit(EXIT_FAILURE);
            }
            buffer[bufferIndex++] = RxData[i];  // Masukkan karakter ke dalam buffer
        }
    }

    buffer = realloc(buffer, (bufferIndex + 1) * sizeof(char));
    if (!buffer) {
        // Handle memory allocation failure
        fprintf(stderr, "Memory allocation error\n");
        exit(EXIT_FAILURE);
    }
    buffer[bufferIndex] = '\0';  // Tambahkan null terminator ke akhir buffer

    return buffer;  // Mengembalikan buffer setelah proses selesai
}


