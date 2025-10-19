#include "hashmap.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <math.h>
#include <string.h>


int main() {
    Hashmap* h = create_hashmap(5);
    char* navn = "Elias";
    int alder = 21;
    add_to_hashmap(h, strlen(navn), navn, &alder);
    *(int*) retrieve_from_hashmap(h, strlen(navn), navn) += 1;
    
    printf("%d\n", *(int*) retrieve_from_hashmap(h, strlen(navn), navn));

    return 0;
}