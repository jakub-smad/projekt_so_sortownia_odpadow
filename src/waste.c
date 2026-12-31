#include "waste.h"

#include <stddef.h>

static const WasteType waste_catalog[WASTE_KIND_COUNT] = {
    [WASTE_A] = { WASTE_A, "A", 1, 5, 100, false },
    [WASTE_B] = { WASTE_B, "B", 2, 4, 200, false },
    [WASTE_C] = { WASTE_C, "C", 3, 3, 300, false },
    [WASTE_D] = { WASTE_D, "D", 4, 2, 200, false },
    [WASTE_E] = { WASTE_E, "E", 5, 1, 100, false },
    [WASTE_F1] = { WASTE_F1, "F1", 6, 1, -150, true },
    [WASTE_F2] = { WASTE_F2, "F2", 1, 6, -250, true }
};

const WasteType *waste_type_get(WasteKind kind)
{
    if ((unsigned int)kind >= (unsigned int)WASTE_KIND_COUNT) {
        return NULL;
    }

    return &waste_catalog[(size_t)kind];
}
