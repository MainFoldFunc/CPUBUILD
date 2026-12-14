#ifndef ROM_H
#define ROM_H

#include "../headers.h"
#include "../instructions/instructions.h"
typedef struct {
    FILE *file;
    uint16_t rom_size;
    Address task;
} ReadOnlyMemory;

typedef struct {
    uint16_t memory_size;
} RomDescriptor;


void SetupRom(ReadOnlyMemory *rom, RomDescriptor romd);
uint16_t RomLineCount(ReadOnlyMemory *rom);

void RomClose(ReadOnlyMemory *rom);
void RomOpen(ReadOnlyMemory *rom);

Data ReadFromRom(ReadOnlyMemory *rom, Address addr);

void RomDoTask(ReadOnlyMemory *rom);

#endif /* ROM_H */
