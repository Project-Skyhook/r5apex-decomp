// @decomp-flags /d2SSAOptimizer- /fp:precise
// CPhysBox::DrawDebugTextOverlays implementation.
#include "tier0/platform.h"

extern "C" void sub_14047CBE0(char* buf, int maxLen, const char* fmt, ...);
extern "C" void sub_140CE53E0(void* ent, int line, const char* text, float duration, int r, int g, int b, int a);
extern "C" int sub_140CE5C70(void* ent);

struct IPhysicsObjectVtbl
{
    u8 _pad[208];
    float (*GetMass)(void* self);
};

struct CMassEntry
{
    float threshold;
    u32 pad;
    const char* name;
};

extern "C" u8 g_Global_1427DC120[];
extern "C" u8 g_Global_1427DC288[];

struct CPhysBox_Debug
{
    u8 _pad0[0x3B8];
    void* m_pPhysicsObject;      // 0x3B8
    u8 _pad3C0[0xC8];
    int m_iMaxHealth;            // 0x488
    int m_iHealth;               // 0x48C
    u8 _pad490[0x150];
    u32 m_debugOverlays;         // 0x5E0
    u8 _pad5E4[0x614];
    const char* m_iszBasePropData; // 0xBF8
};

static FORCEINLINE int Base_DrawDebugTextOverlays(CPhysBox_Debug* self)
{
    int line = sub_140CE5C70(self);
    if (self->m_debugOverlays & 1)
    {
        if (self->m_iMaxHealth)
        {
            char buffer[512];
            sub_14047CBE0(buffer, 512, "Health: %i", self->m_iHealth);
            sub_140CE53E0(self, line++, buffer, 0.0f, 255, 255, 255, 255);
        }
        if (self->m_iszBasePropData)
        {
            char buffer[512];
            sub_14047CBE0(buffer, 512, "Base PropData: %s", self->m_iszBasePropData);
            sub_140CE53E0(self, line++, buffer, 0.0f, 255, 255, 255, 255);
        }
    }
    return line;
}

static FORCEINLINE const char* GetMassCategoryName(float mass)
{
    CMassEntry* table = reinterpret_cast<CMassEntry*>(g_Global_1427DC120);
    for (u32 i = 0; i < 0x16; ++i)
    {
        if (table[i].threshold > mass)
            return table[i].name;
    }
    return *reinterpret_cast<const char**>(g_Global_1427DC288);
}

// @decomp va=0x140d8b790 symbol=CPhysBox_DrawDebugTextOverlays status=cleaned name=CPhysBox::vfunc_35 subsys=server_and_world
extern "C" DECOMP_NOINLINE int CPhysBox_DrawDebugTextOverlays(CPhysBox_Debug* self)
{
    int line = Base_DrawDebugTextOverlays(self);
    if (self->m_debugOverlays & 1)
    {
        void* physObj = self->m_pPhysicsObject;
        if (physObj)
        {
            char buffer[512];
            const char* massName = GetMassCategoryName((*reinterpret_cast<IPhysicsObjectVtbl**>(physObj))->GetMass(physObj));
            sub_14047CBE0(
                buffer,
                512,
                "Mass: %.2f kg / %.2f lb (%s)",
                (*reinterpret_cast<IPhysicsObjectVtbl**>(physObj))->GetMass(physObj),
                (*reinterpret_cast<IPhysicsObjectVtbl**>(physObj))->GetMass(physObj) * 2.2f,
                massName);
            sub_140CE53E0(self, line++, buffer, 0.0f, 255, 255, 255, 255);
        }
    }
    return line;
}
