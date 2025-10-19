#include "hashmap.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <math.h>

const uint32_t mersennes[4] = {8191, 131071, 524287, 2147483647};

//uint32_t murmur3_32(const void* key, size_t len, uint32_t seed);

Hashmap* create_hashmap(int mersenne_num) {
    if (mersenne_num < 5 || mersenne_num > 8) {
        printf("The mersenne prime number must be between 5 and 8 (both including)\n");
        exit(EXIT_FAILURE);
    }

    uint32_t n = mersennes[mersenne_num - 5];   // Gets the correct mersenne prime
    Hashmap* h = malloc(sizeof(Hashmap));
    HashNode** node_array = malloc(sizeof(HashNode*) * n);

    // Initialise all pointers to NULL
    for (int i = 0; i < n; i++) {
        node_array[i] = NULL;
    }
    
    h->n = n;
    h->node_array = node_array;
    return h;
}

void add_to_hashmap(Hashmap* h, size_t key_size, void* key, void* value) {
    uint32_t idx = murmur3_32(key, key_size, 0) % h->n;
    HashNode* node = malloc(sizeof(HashNode));
    node->key = key;
    node->value = value;
    node->next = NULL;

    if (h->node_array[idx] == NULL) {
        h->node_array[idx] = node;
        printf("Succesfully added node!\n");
        return;
    }
}

void* retrieve_from_hashmap(Hashmap* h, size_t key_size, void* key) {
    uint32_t idx = murmur3_32(key, key_size, 0) % h->n;

    if (h->node_array[idx] == NULL) {
        printf("The key is invalid.\n");
        return NULL;
    }

    HashNode* node = h->node_array[idx];
    //while()
    
    return node->value;
}


uint32_t murmur3_32(const void* key, size_t len, uint32_t seed) {
    const uint8_t* data = (const uint8_t*)key;
    const int nblocks = len / 4;
    uint32_t h1 = seed;

    const uint32_t c1 = 0xcc9e2d51;
    const uint32_t c2 = 0x1b873593;

    // Body
    const uint32_t* blocks = (const uint32_t*)(data);
    for (int i = 0; i < nblocks; i++) {
        uint32_t k1 = blocks[i];
        k1 *= c1;
        k1 = (k1 << 15) | (k1 >> 17); // ROTL15
        k1 *= c2;

        h1 ^= k1;
        h1 = (h1 << 13) | (h1 >> 19); // ROTL13
        h1 = h1*5 + 0xe6546b64;
    }

    // Tail
    const uint8_t* tail = (const uint8_t*)(data + nblocks*4);
    uint32_t k1 = 0;

    switch(len & 3) {
        case 3: k1 ^= tail[2] << 16;
        case 2: k1 ^= tail[1] << 8;
        case 1: k1 ^= tail[0];
                k1 *= c1; k1 = (k1 << 15) | (k1 >> 17); k1 *= c2; h1 ^= k1;
    }

    // Finalization
    h1 ^= len;
    h1 ^= h1 >> 16;
    h1 *= 0x85ebca6b;
    h1 ^= h1 >> 13;
    h1 *= 0xc2b2ae35;
    h1 ^= h1 >> 16;

    return h1;
}
