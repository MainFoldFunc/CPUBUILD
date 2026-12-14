#ifndef RAM_H
#define RAM_H

#include "../headers.h"
#include "../instructions/instructions.h"
typedef struct {
    DynamicArray memory;
    Address task;
} RandomAccesMemory;

typedef struct {
    uint16_t memory_size;
} RamDescriptor;


void SetupRam(RandomAccesMemory *ram, RamDescriptor ramd);

Data ReadFromRam(RandomAccesMemory *ram, Address addr);
void RamDoTask(RandomAccesMemory *rom);

#endif /* RAM_H */
