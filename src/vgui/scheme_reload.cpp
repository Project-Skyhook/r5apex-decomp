#include "tier0/platform.h"

namespace
{
struct Scheme
{
    struct Methods
    {
        void* pad[6];
        const char* (*Tag)(Scheme*);
        const char* (*File)(Scheme*);
    }* methods;
};
struct SchemeManager
{
    struct Methods
    {
        void* pad;
        int (*Load)(SchemeManager*, const char*, const char*);
        void* pad10[8];
        void (*Shutdown)(SchemeManager*, bool);
    }* methods;
    Scheme** schemes;
    byte reserved[16];
    int count;
};
}

// @decomp va=0x140522e00 symbol=SchemeManager_Reload status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SchemeManager_Reload(SchemeManager* self)
{
    const int count = self->count;
    self->methods->Shutdown(self, false);
    for (int i = 1; i < count; ++i)
    {
        Scheme* scheme = self->schemes[i];
        auto methods = self->methods;
        const char* tag = scheme->methods->Tag(scheme);
        const char* file = scheme->methods->File(scheme);
        methods->Load(self, file, tag);
    }
}
