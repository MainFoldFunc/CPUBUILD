#include "../include/headers.h"
#include "../include/chip.h"
#include "../include/config/config.h"

EmulatorDescriptor CreateEmulatorConfig(void) {
    static const RegisterSpec reg_specs[] = {
        { .name = "R0", .size = 2, .index = 0 },
        { .name = "R1", .size = 2, .index = 1 },
        { .name = "R2", .size = 2, .index = 2 },
        { .name = "R3", .size = 2, .index = 3 },
        { .name = "SP", .size = 2, .index = 4 },
        { .name = "SR", .size = 2, .index = 5 },
        { .name = "PC", .size = 2, .index = 6 },
    };

    EmulatorDescriptor emud = {
        .ramd = { .memory_size = 4096 },
        .romd = { .memory_size = 1024 },
        .dbd  = { .bus_size = 16 },
        .abd  = { .bus_size = 16 },
    };

    size_t count = sizeof(reg_specs) / sizeof(reg_specs[0]);
    for (size_t i = 0; i < count && i < 64; i++) {
        emud.cpud.regd.names[i]   = (char *)reg_specs[i].name;
        emud.cpud.regd.sizes[i]   = reg_specs[i].size;
        emud.cpud.regd.indexes[i] = reg_specs[i].index;
    }

    return emud;
}
