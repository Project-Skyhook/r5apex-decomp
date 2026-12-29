// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// Source Engine client entities: precise floating-point helpers (200-399 B).
#include "tier0/platform.h"

namespace
{
struct Vec3
{
    float x, y, z;
};

struct EntHandleEntry
{
    void* m_pEntity;
    s32   m_SerialNumber;
    u8    pad_0C[0x14];
};

struct GlobalVars
{
    u8    pad_00[0x10];
    float m_curTime10;
};

struct ConVarF
{
    u8    pad_00[0x68];
    float m_flValue;
};

struct FileSysVtbl
{
    u8 pad_00[0xE8];
    void (*Printf)(void* self, void* file, const char* fmt, ...);
};
struct FileSysVtbl8
{
    u8 pad_00[0x18];
    void (*Close)(void* self, void* file);
};
struct FileSys
{
    FileSysVtbl*  vtbl;
    FileSysVtbl8* vtbl8;
};
struct FPSPanel74B
{
    u8    pad_00[0x330];
    void* m_file;
    u8    pad_338[0x20];
    s32   m_total;
    s32   m_buckets[61];
};

struct ModelInfo89B
{
    u32 pad_00;
    s32 m_w;
    s32 m_h;
};
struct MdlSys89BVtbl
{
    u8 pad_00[0x68];
    ModelInfo89B* (*GetInfo)(void* self, void* mdl);
};
struct MdlSys89B { MdlSys89BVtbl* vtbl; };
struct Sprite89BVtbl
{
    u8 pad_00[0x58];
    void* (*GetModel)(void* self);
};
struct Sprite89B
{
    Sprite89BVtbl* vtbl;
    u8             pad_08[0xA20];
    float          m_scaleA28;
    float          m_modeA2C;
    u8             m_bA30;
    u8             pad_A31[0x13];
    float          m_wA44;
    float          m_hA48;
};

struct Base696Vtbl
{
    u8 pad_00[0x2C0];
    s32 (*GetTeam)(void* self);
};
struct Base696 { Base696Vtbl* vtbl; };
struct TeamEnt696
{
    u8  pad_00[0x3F0];
    s32 m_team;
};

struct Player701
{
    u8 pad_00[0x16B0];
    u8 m_sub16B0[0x100];
    u8 pad_17B0[0x9D4];
    u8 m_b2184;
    u8 pad_2185[0xAF7];
    u8 m_b2C7C;
};
struct Spec701Vtbl
{
    u8 pad_00[0x50];
    void (*Action50)(void* self, s32 zero, s32 val);
    u8 pad_58[0x188];
    float (*GetTime1E0)(void* self);
    u8 pad_1E8[0x10];
    void (*SetTime1F8)(void* self, float t);
};
struct Spec701 { Spec701Vtbl* vtbl; };

extern "C"
{
    extern EntHandleEntry g_EntityList_141f33f58[];
    extern GlobalVars* g_14171f448;
    extern u32 g_14172e9cc;
    extern u32 g_141732b04;
    extern void sub_1408ddb70(const char* fmt, ...);

    extern FileSys* g_14d40b390;
    extern MdlSys89B* g_14d413e20;

    extern float sub_14064a2b0(void* a, void* b, void* c);
    extern float sub_140649e30(void* a, void* b, s32 zero);

    extern bool sub_14082d9c0(s32 a, s32 b);

    extern Spec701 g_1422d0710;
    extern ConVarF* g_1422c2138;
    extern bool sub_140867f10(Player701* p);
    extern u8 sub_1407d1380(Player701* p);
    extern void* sub_1407d09f0(Player701* p);
    extern bool sub_1407cf1d0(void* sub, void* w);
    extern s32 sub_1407d0800(Player701* p, void* w);
}

static FORCEINLINE void* ResolveHandle(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    EntHandleEntry* e = &g_EntityList_141f33f58[h & 0xFFFFu];
    return (e->m_SerialNumber == (s32)(h >> 16)) ? e->m_pEntity : nullptr;
}
} // namespace

// @decomp va=0x14074be20 symbol=sub_14074be20 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void sub_14074be20(FPSPanel74B* self)
{
    if (self->m_total > 0)
    {
        g_14d40b390->vtbl->Printf(g_14d40b390, self->m_file, "\n\nTotal Frames : %3i\n\n", self->m_total);
        g_14d40b390->vtbl->Printf(g_14d40b390, self->m_file, "Frame Rate, Number of Frames, Percent of Frames\n");
        for (s32 i = 0; i <= 60; ++i)
        {
            s32 n = self->m_buckets[i];
            float pct = ((float)n / (float)self->m_total) * 100.0f;
            g_14d40b390->vtbl->Printf(g_14d40b390, self->m_file, "%3i, %3i, %5.1f\n", i, n, (double)pct);
            self->m_buckets[i] = 0;
        }
    }
    g_14d40b390->vtbl8->Close(&g_14d40b390->vtbl8, self->m_file);
    self->m_file = nullptr;
    self->m_total = 0;
}

// @decomp va=0x14089b3a0 symbol=sub_14089b3a0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void sub_14089b3a0(Sprite89B* self, Vec3* mins, Vec3* maxs)
{
    float s;
    if (self->m_modeA2C == 0.0f)
        s = self->m_scaleA28;
    else
        s = (self->m_wA44 > self->m_hA48) ? self->m_wA44 : self->m_hA48;
    s *= 0.5f;
    if (!self->m_bA30)
    {
        ModelInfo89B* info = g_14d413e20->vtbl->GetInfo(g_14d413e20, self->vtbl->GetModel(self));
        if (info)
        {
            s32 dim = (info->m_w > info->m_h) ? info->m_w : info->m_h;
            s *= (float)dim;
        }
    }
    mins->x = -s; mins->y = -s; mins->z = -s;
    maxs->x = s; maxs->y = s; maxs->z = s;
}

// @decomp va=0x1406cb540 symbol=sub_1406cb540 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE float sub_1406cb540(void* a, void* b, void* c, s32 mode, s32 kind, s32 amount, float* outScale)
{
    float base = sub_14064a2b0(a, b, c);
    if (base <= 0.0f)
        return 0.0f;
    float dist = sub_140649e30(a, b, 0);
    if (dist <= 0.0f)
        return 0.0f;
    if (kind == 14)
        return (float)amount * 0.003921568859368563f * base;
    float f = 1440000.0f / (dist * dist);
    if (f < 0.0f) f = 0.0f;
    else if (f > 1.0f) f = 1.0f;
    if (mode != 9)
    {
        if (*outScale == 0.0f)
            *outScale = 1.0f;
        *outScale *= dist * 0.004999999888241291f;
    }
    return f * base;
}

// @decomp va=0x14088fdd0 symbol=sub_14088fdd0 status=cleaned subsys=client_entities
extern "C" bool sub_14088fdd0(float dur, float easeIn, float easeOut)
{
    if (0.0f >= dur)
    {
        sub_1408ddb70("Duration (%.3f) must be greater than zero.\n", dur);
        return false;
    }
    if (0.0f > easeIn)
    {
        sub_1408ddb70("Ease-in time (%.3f) must be greater than or equal to zero.\n", easeIn);
        return false;
    }
    if (0.0f > easeOut)
    {
        sub_1408ddb70("Ease-out time (%.3f) must be greater than or equal to zero.\n", easeOut);
        return false;
    }
    if (easeIn + easeOut > dur)
    {
        sub_1408ddb70("Duration (%.3f) must be greater than the combined ease-in (%.3f) and the ease-out (%.3f) times.\n", dur, easeIn, easeOut);
        return false;
    }
    union { float f; u32 u; } cv;
    cv.f = dur;
    if ((cv.u & 0x7F800000u) == 0x7F800000u)
    {
        sub_1408ddb70("Duration is infinite.\n");
        return false;
    }
    return true;
}

// @decomp va=0x1406962a0 symbol=shared_vfunc_6962a0 status=cleaned subsys=client_entities
extern "C" void shared_vfunc_6962a0(u8* self10, Vec3* out)
{
    if (self10[0x13B0])
    {
        TeamEnt696* loc = (TeamEnt696*)ResolveHandle(g_14172e9cc);
        s32 localTeam = loc ? loc->m_team : 0;
        Base696* base = (Base696*)(self10 - 0x10);
        if (sub_14082d9c0(base->vtbl->GetTeam(base), localTeam))
        {
            out->x = (float)self10[0x13B1] / 255.0f;
            out->y = (float)self10[0x13B2] / 255.0f;
            out->z = (float)self10[0x13B3] / 255.0f;
            return;
        }
    }
    out->x = (float)self10[0x40] / 255.0f;
    out->y = (float)self10[0x41] / 255.0f;
    out->z = (float)self10[0x42] / 255.0f;
}

// @decomp va=0x140701270 symbol=sub_140701270 status=cleaned subsys=client_entities
extern "C" void sub_140701270()
{
    Player701* p = (Player701*)ResolveHandle(g_141732b04);
    if (!p || sub_140867f10(p) || p->m_b2184 == 1)
        return;
    if (!p->m_b2C7C && sub_1407d1380(p) == 3)
        return;
    float lastTime = g_1422d0710.vtbl->GetTime1E0(&g_1422d0710);
    float dt = g_14171f448->m_curTime10 - lastTime;
    if (dt > 0.0f && g_1422c2138->m_flValue > dt)
        return;
    void* w = sub_1407d09f0(p);
    if (!w || sub_1407cf1d0(p->m_sub16B0, w))
        return;
    g_1422d0710.vtbl->SetTime1F8(&g_1422d0710, g_14171f448->m_curTime10);
    s32 val = sub_1407d0800(p, w);
    g_1422d0710.vtbl->Action50(&g_1422d0710, 0, val);
}
