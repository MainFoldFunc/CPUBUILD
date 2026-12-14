#include "../include/chip.h"
#include "../include/components/cpu.h"
#include "../include/headers.h"
#include "../include/config/config.h"

void SetupEmulator(Emulator *e, EmulatorDescriptor emud) {
    SetupCpu(&e->cpu, emud.cpud);
    SetupRam(&e->ram, emud.ramd);
    SetupRom(&e->rom, emud.romd);
    SetupAddressBus(&e->ab, emud.abd);
    SetupDataBus(&e->db, emud.dbd);
}

Emulator E;

int main(void) {
    EmulatorDescriptor emud = CreateEmulatorConfig();
    SetupEmulator(&E, emud);
    bool run_program = true;
    uint16_t cloc_counter = 0;
    while (run_program) {
        cloc_counter++;
        Address PCaddr = GetAddrFromPC(&E.cpu);
        GetAddressBus(&E.ab, &E.rom, &E.ram, PCaddr, 1);
        RomDoTask(&E.rom);
        RamDoTask(&E.ram);
        Data dbdata = FetchFromDataBus(&E.db, 0x00);
        for (uint16_t i = 0;i<dbdata.data_length;i++) {
            printf("0x%04X\n", dbdata.data[i]);
            if (dbdata.data[i] == 0xF000) run_program = false;
        }
        E.cpu.regs.registeres[6].value.addr++;
        if (cloc_counter > 2<<8) {printf("Segmentation fault\n");break;}
    }
    // OnCloseProcedure();
    return 0;
}
