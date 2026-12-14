#ifndef CPU_H
#define CPU_H

#include "../headers.h"

typedef struct {
    uint16_t sizes[64];
    char *names[64];
    uint32_t indexes[64];
} RegisterDescriptor;

typedef struct {
    RegisterDescriptor regd;
} CpuDescriptor;

typedef struct {
    char *name;
    Address value;
    uint16_t size;
    uint32_t index;
} RegDescriptor;

typedef struct {
    char *name;
    Address value;
    uint16_t size;
    uint32_t index;
} Register;

typedef struct {
    Register registeres[16];
} Registers;


typedef struct {
    Registers regs;
} CentralProcessingUnit;

/*
 * This function should setup the cpu values and make them ready for work
*/
void SetupCpu(CentralProcessingUnit *cpu, CpuDescriptor cpud);

/*
 * This function should create registers with sizes and names
*/
void SetupRegisters(Registers *regs, RegisterDescriptor regd);


Address GetAddrFromPC(CentralProcessingUnit *cpu);

#endif /* CPU_H */
