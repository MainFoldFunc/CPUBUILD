#ifndef CONFIG_H
#define CONFIG_H

#include "../chip.h"

typedef struct {
    const char *name;
    uint16_t size;
    uint32_t index;
} RegisterSpec;

EmulatorDescriptor CreateEmulatorConfig(void);

#endif  /* CONFIG_H */
