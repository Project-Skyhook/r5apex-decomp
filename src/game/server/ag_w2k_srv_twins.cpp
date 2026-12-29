// Server-side entity release, teleport target assignment, and entity constructor.
#include "tier0/platform.h"

namespace AgW2KSrvTwins
{
// -----------------------------------------------------------------------------
// ReleaseEntity_140E07E30 (0x140e07e30)
// -----------------------------------------------------------------------------
struct EntVec
{
    u8** entries;
    u8 pad[0x10];
    s32 count;

    FORCEINLINE s32 Find(u8* ent) const
    {
        for (s32 i = 0; i < count; ++i)
        {
            if (entries[i] == ent)
                return i;
        }
        return -1;
    }
};

extern "C" EntVec g_Entities_1427B6ED8;
extern "C" void* g_vtbl_1415653C8;
extern "C" void Move_14119E100(void* dst, const void* src, size_t bytes);
extern "C" void DestroySub_140D0D0C0(void* p);
extern "C" void BaseDtor_140CE49C0(void* p);

// @decomp va=0x140e07e30 size=168 status=cleaned symbol=ReleaseEntity_140E07E30 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ReleaseEntity_140E07E30(u8* self)
{
    *reinterpret_cast<void**>(self) = &g_vtbl_1415653C8;
    EntVec& entities = g_Entities_1427B6ED8;
    s32 index = entities.Find(self);
    if (index != -1)
    {
        s64 remaining = entities.count - index - 1;
        if (remaining > 0)
            Move_14119E100(&entities.entries[index], &entities.entries[index + 1], remaining * sizeof(u8*));
        --entities.count;
    }
    *reinterpret_cast<s32*>(self + 0xb4c) = -1;
    DestroySub_140D0D0C0(self + 0xb10);
    BaseDtor_140CE49C0(self);
}

// -----------------------------------------------------------------------------
// SetTeleportTarget_140D69820 (0x140d69820)
// -----------------------------------------------------------------------------
extern "C" const char* GetString_140C947A0(const void* param);
extern "C" const char* InternString_14047BDA0(void* pool, const char* str);
extern "C" u8 g_StringPool_1657893A8[];

struct TargetEnt
{
    u8 pad[0xb30];
    const char* target;
};

// @decomp va=0x140d69820 size=68 status=cleaned symbol=SetTeleportTarget_140D69820 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetTeleportTarget_140D69820(TargetEnt* self, const u8* input)
{
    const char* name = GetString_140C947A0(input + 0x10);
    if (name && *name)
    {
        const char* interned = InternString_14047BDA0(g_StringPool_1657893A8, name);
        self->target = (interned && *interned) ? interned : nullptr;
    }
    else
    {
        self->target = nullptr;
    }
}

// -----------------------------------------------------------------------------
// ServerEnt_Ctor_140D8F1B0 (0x140d8f1b0)
// -----------------------------------------------------------------------------
struct OutputField
{
    void* vtbl;
    volatile s32 m_nVal;
    u8 pad[0x0c];
    volatile s32 m_nHandle;
    volatile s32 m_nType;
};

struct EntCtorObj
{
    void* vtbl;
    u8 pad08[0x634];
    u8 m_b63C;
    u8 pad63D[0x4d3];
    void* m_subVtbl;
    u8 padB18[0x30];
    float m_flB48;
};

extern "C" void* BaseCtor_140D03E00(EntCtorObj* self);
extern "C" void* g_vtbl_14154F508;
extern "C" void* g_vtbl_1414DA970;

// @decomp va=0x140d8f1b0 size=88 status=cleaned symbol=ServerEnt_Ctor_140D8F1B0 subsys=server_and_world
extern "C" DECOMP_NOINLINE EntCtorObj* ServerEnt_Ctor_140D8F1B0(EntCtorObj* self)
{
    BaseCtor_140D03E00(self);
    self->vtbl = &g_vtbl_14154F508;
    OutputField* out = reinterpret_cast<OutputField*>(&self->m_subVtbl);
    out->m_nVal = 0;
    out->m_nHandle = -1;
    out->m_nType = 0;
    out->vtbl = &g_vtbl_1414DA970;
    self->m_b63C = 1;
    self->m_flB48 = -1.0f;
    return self;
}
} // namespace AgW2KSrvTwins
