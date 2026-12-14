#include "../../include/components/ram.h"
#include "../../include/chip.h"
#include "../../include/instructions/instructions.h"

// If Push has to be made to da then we know that we reached the end of the memory
void SetupRam(RandomAccesMemory *ram, RamDescriptor ramd) {
    DynamicArray da = Create(ramd.memory_size);
    ram->memory = da;
    ram->task = (Address){.addr = 0xFF};
}

void PutOnDataBusRAM(DataBus *db, Data data) {
    if (db->occupancy == 1) {
        perror("UUUUU SHII NIGGA");
        exit(1);
    }
    db->occupancy = 1;
    db->occupancy_id = (Address){.addr = 0x01};
    db->data = data;
    db->reciver_id = (Address){.addr = 0x00};
    db->occupancy = 0;
    return;
}

Data ReadFromRam(RandomAccesMemory *ram, Address addr) {
    uint16_t instruction = 0x0;
    for (uint16_t i = 0;i<ram->memory.size;i++) {
        if (i == addr.addr) instruction = ram->memory.array[i].addr;
    }
    return (Data){.data = {instruction}, .data_length = 1};
}
void RamDoTask(RandomAccesMemory *ram) {
    if (ram->task.addr == 0xFF) return;
    Data fetched_from_addr = ReadFromRam(ram, ram->task);
    // TS IS NOT SAFE BE AWARE //
    PutOnDataBusRAM(&E.db, fetched_from_addr);
}
