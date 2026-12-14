#include "../../include/components/cpu.h"
void SetupCpu(CentralProcessingUnit *cpu, CpuDescriptor cpud) {
    Registers registers;
    SetupRegisters(&registers, cpud.regd);
    cpu->regs = registers;
}

void SetupRegisters(Registers *regs, RegisterDescriptor regd) {
    uint16_t size_regs = sizeof(regd.names) / sizeof(regd.names[0]);
    for (uint16_t i = 0;i<size_regs;i++) {
        if (regd.names[i] == NULL) break;
        if (strcmp(regd.names[i], "PC") == 0) {
            regs->registeres[i].name = regd.names[i];
            regs->registeres[i].size = regd.sizes[i];
            regs->registeres[i].index = regd.indexes[i];
            regs->registeres[i].value = (Address){.addr = 0x01};
        } else {
            regs->registeres[i].name = regd.names[i];
            regs->registeres[i].size = regd.sizes[i];
            regs->registeres[i].index = regd.indexes[i];
            regs->registeres[i].value = (Address){.addr = 0x00};
        }
    }
}
Address GetDataFromRegister(CentralProcessingUnit *cpu, RegDescriptor r) {
    uint16_t size_regs = sizeof(cpu->regs.registeres) / sizeof(cpu->regs.registeres[0]);     
    for (uint16_t i = 0;i<size_regs;i++) {
        if (strcmp(r.name, cpu->regs.registeres[i].name) == 0) {
            return cpu->regs.registeres[i].value;
        }
    }
    return (Address) {.addr = 0xFFFF};
}
Address GetAddrFromPC(CentralProcessingUnit *cpu) {
    return GetDataFromRegister(cpu, (RegDescriptor){.name = "PC"});
}
