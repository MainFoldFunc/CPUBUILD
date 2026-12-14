#include "../../include/components/bus.h"
#include "../../include/components/rom.h"
#include "../../include/components/ram.h"
#include "../../include/instructions/instructions.h"
#include "../../include/utilsc.h"

void SetupDataBus(DataBus *db, DataBusDescriptor dbd) {
    DynamicArray da = Create(dbd.bus_size);
    Address addr = {
        .addr = 0x0,
    };
    db->data = (Data){};
    db->occupancy = 0;
    db->occupancy_id = addr;
    db->reciver_id = addr;
}
void SetupAddressBus(AddressBus *ab, AddressBusDescriptor abd) {
    ab->data = (Data){};
    ab->occupancy = 0;
}

void CallRom(ReadOnlyMemory *rom, Address *addr) {
    rom->task = *addr;
}
void CallRam(RandomAccesMemory *ram, Address *addr) {
    ram->task = *addr;
}

void GetAddressBus(AddressBus *ab, ReadOnlyMemory *rom, RandomAccesMemory *ram, Address addr, uint16_t whereto) {
    ab->occupancy = 1;
    if (whereto == 1) {
        CallRom(rom, &addr);
    } else {
        CallRam(ram, &addr);
    }
    ab->occupancy = 0;
}
Data FetchFromDataBus(DataBus *db, uint16_t rec_id) {
    if (db->occupancy == 1) perror("Data bus currently used");
    db->occupancy = 1;
    if (db->reciver_id.addr != rec_id) perror("Wrong reciver");
    return db->data;
    db->data = (Data){};
    db->reciver_id = (Address){};
    db->occupancy = 0;
}
