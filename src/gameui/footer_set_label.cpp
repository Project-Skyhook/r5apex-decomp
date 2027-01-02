#include <string.h>
#include "tier0/platform.h"

namespace {
struct Footer;
struct Buffer {
    void* data;
    uint64 capacity;
    int64 allocationFlags;
    uint64 size;
};
struct FooterButtons {
    Buffer labels[6];
    unsigned int visible;
    int order;
    unsigned int uniqueLine;
};
}
static_assert(offsetof(FooterButtons, uniqueLine) == 0xc8, "Footer unique-line mask");

extern "C" void CopyButtonText_14047FA30(Buffer*, const char*, uint64);
extern "C" void FooterPanel_UpdateLayout_14093E940(Footer*);

static FORCEINLINE void SetLabel(Buffer& buffer, const char* text) {
    Buffer* destination = &buffer;
    uint64 length = text ? strlen(text) + 1 : 0;
    CopyButtonText_14047FA30(destination, text, length);
}

// @decomp va=0x14093f670 symbol=FooterPanel_SetLabel status=cleaned name=FooterPanel_SetLabel subsys=client_entities
extern "C" void FooterPanel_SetLabel(Footer* panel, unsigned int flag, const char* text, bool needsUniqueLine, FooterButtons* volatile input, int index) {
    // Callers pass the zero-based selector (button mask minus one).
    __assume(unsigned(index) <= 31);
    FooterButtons* buttons;
    switch (index) {
    case 0:
    {
        uint64 length = text ? strlen(text) + 1 : 0;
        buttons = input;
        CopyButtonText_14047FA30(&buttons->labels[0], text, length);
        break;
    }
    case 1:
        buttons = input;
        SetLabel(buttons->labels[1], text);
        break;
    case 3:
        buttons = input;
        SetLabel(buttons->labels[2], text);
        break;
    case 7:
        buttons = input;
        SetLabel(buttons->labels[3], text);
        break;
    case 15:
        buttons = input;
        SetLabel(buttons->labels[4], text);
        break;
    case 31:
        buttons = input;
        SetLabel(buttons->labels[5], text);
        break;
    default:
        return;
    }
    if (needsUniqueLine) {
        buttons->uniqueLine |= flag;
    } else {
        buttons->uniqueLine &= ~flag;
    }
    FooterPanel_UpdateLayout_14093E940(panel);
}
