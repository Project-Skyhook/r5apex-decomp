// Server CPrecacheOtherList helpers: dispatch trace impact and destroy precache other list.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <stdarg.h>

namespace GameUtils
{
extern "C" int Vsnprintf_1411ABF48(u64, char*, size_t, const char*, void*, va_list);
extern "C" u64* Options_1401B5A00();
extern char text_16A3370F0[1024];
struct Entity;
struct Trace;
struct Methods
{
    void* first[0x100 / 8];
    unsigned (*Capabilities)(Entity*);
    void* second[(0x228 - 0x108) / 8];
    bool (*IsTriggered)(Entity*, Entity*);
    void* third[(0x2d8 - 0x230) / 8];
    void (*Impact)(Entity*, Entity*, Trace*, void*, void*, u16, int, int, int, void*, void*);
};
struct Entity { Methods* methods; char pad[0x50]; short index; };
struct Trace
{
    char pad[0x10];
    byte position[16];
    byte normal[16];
    float fraction;
    char reserved[0x14];
    byte surface;
    byte unused;
    byte flags;
    byte more[0x15];
    Entity* entity;
    int extra;
    int hitbox;
};
extern byte* globals_14D4EC368;
extern void DestroyList_1404800A0(void*);
extern byte methods_1414D92F8;
extern void DestroySystem_140BBF470(void*);
extern void Free_14117FCF0(void*, size_t);
}
using namespace GameUtils;

// @decomp va=0x140e38f20 symbol=DispatchTraceImpact_140E38F20 status=cleaned name=DispatchTraceImpact subsys=server_and_world
extern "C" DECOMP_NOINLINE bool DispatchTraceImpact_140E38F20(Trace* trace, int, int type, void* source, void* context)
{
    Entity* entity = trace->entity;
    if (!entity || entity->index == -1)
        return false;
    byte* data = *reinterpret_cast<byte**>(globals_14D4EC368 + 0x78);
    if (!reinterpret_cast<short*>(data + 0x40)[entity->index] || (trace->flags & 4) || trace->fraction == 1.0f)
        return false;
    entity->methods->Impact(entity, entity, trace, trace->position, trace->normal, trace->surface,
                            trace->hitbox, 2, type, source, context);
    return true;
}

// @decomp va=0x140e38ff0 symbol=DestroyPrecacheOtherList_140E38FF0 status=cleaned name=CPrecacheOtherList::vfunc_10 subsys=server_and_world
extern "C" DECOMP_NOINLINE byte* DestroyPrecacheOtherList_140E38FF0(byte* self, unsigned flags)
{
    DestroyList_1404800A0(self + 0x18);
    *reinterpret_cast<void**>(self) = &methods_1414D92F8;
    DestroySystem_140BBF470(self);
    if (flags & 1)
        Free_14117FCF0(self, 0x78);
    return self;
}
