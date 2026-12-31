#ifndef WASTE_H
#define WASTE_H

#include <stdbool.h>

typedef enum {
    WASTE_A,
    WASTE_B,
    WASTE_C,
    WASTE_D,
    WASTE_E,
    WASTE_F1,
    WASTE_F2,
    WASTE_KIND_COUNT
} WasteKind;

typedef struct {
    WasteKind kind;
    const char *label;
    unsigned int volume;
    unsigned int mass;
    int value_cents;
    bool hazardous;
} WasteType;

const WasteType *waste_type_get(WasteKind kind);

#endif
