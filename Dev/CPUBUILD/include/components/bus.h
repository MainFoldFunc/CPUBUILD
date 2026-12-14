#ifndef BUS_H
#define BUS_H

#include "../headers.h"

#include "rom.h"
#include "ram.h"


typedef struct {
    int occupancy;
    Address occupancy_id;
    Address reciver_id;
    Data data;
} DataBus;

typedef struct {
    int occupancy;
    Data data;
} AddressBus;

typedef struct {
    uint16_t bus_size;
} DataBusDescriptor;

typedef struct {
    uint16_t bus_size;
} AddressBusDescriptor;

void SetupDataBus(DataBus *db, DataBusDescriptor dbd);
void SetupAddressBus(AddressBus *ab, AddressBusDescriptor abd);

void GetAddressBus(AddressBus *ab, ReadOnlyMemory *rom, RandomAccesMemory *ram, Address ad, uint16_t whereto);

Data FetchFromDataBus(DataBus *db, uint16_t rec_id);

#endif /* BUS_H */
