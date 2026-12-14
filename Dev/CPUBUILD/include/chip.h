#ifndef CHIP_H
#define CHIP_H

#include "headers.h"

#include "components/cpu.h"
#include "components/ram.h"
#include "components/rom.h"
#include "components/bus.h"


typedef struct {
    CentralProcessingUnit cpu;
    RandomAccesMemory ram;
    ReadOnlyMemory rom;
    DataBus db;
    AddressBus ab;
} Emulator;

extern Emulator E;

typedef struct {
    CpuDescriptor cpud;
    RamDescriptor ramd;
    RomDescriptor romd;
    DataBusDescriptor dbd;
    AddressBusDescriptor abd;
} EmulatorDescriptor;

/*
 * Should the the pointer to the emulator and set it up
 * So It should call all of the components setup functions.
 */
void SetupEmulator(Emulator *e, EmulatorDescriptor emud);


#endif /* CHIP_H */
