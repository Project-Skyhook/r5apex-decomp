#include "tier0/platform.h"
#include <string.h>
#include "tier0/pointer_bits.h"

namespace
{
struct Child
{
    byte pad00[0x27c];
    byte flags;
};
struct TextEntry
{
    struct Methods
    {
        void* pad00[15];
        void (*SetVisible)(TextEntry*, bool);
        void* pad80[52];
        void (*SetCursor)(TextEntry*, int);
        void* pad228[173];
        void (*GetText)(TextEntry*, char*, int);
        void* pad798[11];
        void (*Update)(TextEntry*);
        void* pad7F8[6];
        void (*SelectAll)(TextEntry*);
        void* pad830[23];
        void (*EnableEdit)(TextEntry*, bool);
    }* methods;
    byte pad08[0x764];
    bool editing;
    byte pad76D[0x3];
    void* saved;
    byte pad778[0x28];
    Child* child;
};
extern "C" void CUtlString_SetDirect(void*, const char*, size_t);
extern "C" void TextEntry_SelectAllText(TextEntry*, bool);
}

// @decomp va=0x140504240 symbol=TextEntry_StartEdit status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_StartEdit(TextEntry* self)
{
    if (!self->editing)
    {
        const auto* methods = self->methods;
        char text[1024];
        self->editing = true;
        methods->GetText(self, text, sizeof(text));
        auto* saved = &self->saved;
        s64 length = -1;
        const char* source = PointerOps::ThroughCarry(text);
        do { ++length; } while (source[length]);
        CUtlString_SetDirect(saved, text, length + 1);
        self->methods->SetCursor(self, 3);
        self->methods->EnableEdit(self, true);
        self->methods->SelectAll(self);
        self->methods->Update(self);
        self->methods->SetVisible(self, false);
        TextEntry_SelectAllText(self, false);
        self->child->flags |= 0x10;
    }
}
