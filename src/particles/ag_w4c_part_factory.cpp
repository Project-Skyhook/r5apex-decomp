// Source Engine CEntityFactory creation helpers.

#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

struct IMemAlloc
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

extern "C" {
extern IMemAlloc* g_pMemAlloc_14d40b538;
extern void*      g_Vtbl_1414db6e8[];

IMemAlloc* __fastcall CreateGlobalMemAlloc_140462930();
u8*        __fastcall sub_140b69700(u8* p);
bool       __fastcall shared_vfunc_ce4cd0(u8* p, void* name);
void       __fastcall sub_140cc5120(u8* p);
}

// @decomp va=0x140bc1ee0 symbol=CEntityFactory_Create_140BC1EE0 status=cleaned name=CEntityFactory::vfunc_0 subsys=particles
extern "C" DECOMP_NOINLINE void* CEntityFactory_Create_140BC1EE0(void*, void* name)
{
    if (!g_pMemAlloc_14d40b538)
        g_pMemAlloc_14d40b538 = CreateGlobalMemAlloc_140462930();
    u8* raw = static_cast<u8*>(g_pMemAlloc_14d40b538->Allocate(0x15d0));
    std::memset(raw, 0, 0x15d0);
    u8* ent = raw ? sub_140b69700(raw) : nullptr;
    if (!shared_vfunc_ce4cd0(ent, name))
    {
        if (ent)
        {
            *reinterpret_cast<void***>(ent) = g_Vtbl_1414db6e8;
            sub_140cc5120(ent);
            if (!g_pMemAlloc_14d40b538)
                g_pMemAlloc_14d40b538 = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14d40b538->Free(ent);
            return nullptr;
        }
    }
    if (!ent)
    {
        _ReadWriteBarrier();
        return nullptr;
    }
    return ent + 0x40;
}
