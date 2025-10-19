#include <stdint.h>

#ifndef HASHMAP
#define HASHMAP

extern const uint32_t mersennes[4];

typedef struct HashNode{
    void* key;
    void* value;
    struct HashNode* next;
} HashNode;

typedef struct Hashmap {
    HashNode** node_array;
    uint32_t n;
} Hashmap;

Hashmap* create_hashmap(int mersenne_num);
void add_to_hashmap(Hashmap* h, size_t key_size, void* key, void* value);
int in_hashmap(Hashmap* h, void* obj);
void* retrieve_from_hashmap(Hashmap* h, size_t key_size, void* key);
void free_hashmap(Hashmap* h);
uint32_t murmur3_32(const void* key, size_t len, uint32_t seed);


#endif
