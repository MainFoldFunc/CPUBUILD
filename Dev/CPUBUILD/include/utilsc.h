#ifndef UTILSC_H
#define UTILSC_H

#include <stdint.h>

typedef struct {
    uint16_t addr;
} Address;


typedef struct {
    uint16_t size;
    uint16_t capacity;
    Address *array;
} DynamicArray;

DynamicArray Create(uint16_t capacity);
int Push(DynamicArray *da, Address value);
void Destroy(DynamicArray *da);

#endif /* UTILSC_H */
