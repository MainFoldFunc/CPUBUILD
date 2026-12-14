#include "../../include/components/rom.h"
#include "../../include/components/bus.h"
#include "../../include/chip.h"
void SetupRom(ReadOnlyMemory *rom, RomDescriptor romd) {
    rom->rom_size = romd.memory_size;
    rom->task = (Address){.addr = 0xFF};
    rom->file = fopen("rom.memory", "r");
    if (rom->file == NULL) {
        perror("Failed to open rom.memory");
        exit(1);
    }
}

uint16_t RomLineCount(ReadOnlyMemory *rom) {
    if (rom->file == NULL) return 0;

    rewind(rom->file);

    char line[256];
    uint16_t count = 0;
    while (fgets(line, sizeof(line), rom->file) != NULL) {
        printf("%s", line);
        count++;
    }
    printf("\nLines read: %u\n", count);

    rewind(rom->file);
    return count;
}

void RomClose(ReadOnlyMemory *rom) {
    if (rom->file != NULL) {
        fclose(rom->file);
        rom->file = NULL;
    }
}
void PutOnDataBusROM(DataBus *db,  Data data) {
    db->occupancy = 1;
    db->occupancy_id = (Address){.addr = 0x01};
    db->data = data;
    db->reciver_id = (Address){.addr = 0x00};
    db->occupancy = 0;
}

Data ReadFromRom(ReadOnlyMemory *rom, Address addr) {
    if (rom->file == NULL) perror("NIGA YOU FUCKED"); // Gotta be very glad I put so good error messages

    rewind(rom->file);

    char line[256];
    uint16_t count = 0;
    uint16_t instruction = 0;
    while (fgets(line, sizeof(line), rom->file) != NULL) {
        instruction = (uint16_t)strtoul(line, NULL, 16);
        if (count == addr.addr) break;
        count++;
    }
    rewind(rom->file);
    return (Data){.data = {instruction}, .data_length = 1};
}

void RomDoTask(ReadOnlyMemory *rom) {
    if (rom->task.addr == 0xFF) return;
    Data fetched_from_addr = ReadFromRom(rom, rom->task);
    // TS IS NOT SAFE BE AWARE //
    PutOnDataBusROM(&E.db, fetched_from_addr);
}
