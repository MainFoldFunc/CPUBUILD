#include "../../include/utilsc.h"
#include <stdlib.h>

DynamicArray Create(uint16_t capacity) {
    Address *data = NULL;
    if (capacity > 0) {
        data = malloc(capacity * sizeof(Address));
        if (data == NULL) {
            capacity = 0;
        }
    }

    DynamicArray da = {
        .size = 0,
        .capacity = capacity,
        .array = data,
    };
    return da;
}

int Push(DynamicArray *da, Address value) {
    if (da->size == da->capacity) {
        uint16_t new_capacity = (da->capacity == 0) ? 4 : da->capacity * 2;
        if (new_capacity < da->capacity) {
            return 1; // Overflow check
        }

        Address *new_array = realloc(da->array, new_capacity * sizeof(Address));
        if (new_array == NULL) {
            return 1;
        }

        da->array = new_array;
        da->capacity = new_capacity;
    }

    da->array[da->size++] = value;
    return 0;
}

void Destroy(DynamicArray *da) {
    free(da->array);
    da->array = NULL;
    da->size = 0;
    da->capacity = 0;
}
