// w8_client_b_t3.cpp — Upper client_entities helpers (batch t3)
#include <math.h>
#include <stdint.h>

typedef int32_t s32;
typedef int64_t s64;
typedef uint32_t u32;
typedef uint64_t u64;
typedef uint8_t u8;

struct T3_Vec3
{
    float x, y, z;
};

#pragma pack(push, 1)
struct T3_Entity
{
    u8 pad0[0x510];
    s32 m_i510;
    u8 pad1[0x4ec];
    float m_fA00;
    u8 pad2[0x1c];
    float m_fA20;
    float m_fA24;
    u8 pad3[0x24];
    float m_fA4C;
    float m_fA50;
    u8 pad4[0x9f0];
    s32 m_i1444;
    u8 pad5[0x68];
    float m_f14B0;
    u8 pad6[0x30];
    float m_f14E4[1];
    u8 pad7[0x674];
    s32 m_i1B5C;
    u8 pad8[0x25];
    u8 m_b1B85;
    u8 pad9[0x51e];
    float m_f20A4;
    float m_f20A8;
    float m_f20AC;
    u8 pad10[0xc];
    float m_f20BC;
    float m_f20C0;
    float m_f20C4;
    u8 pad11[0xd4];
    s32 m_i219C;
    u8 pad12[0x4];
    s32 m_i21A4;
    u8 pad13[0x98];
    u8 *m_p2240;
};
#pragma pack(pop)

// @decomp va=0x140905200 symbol=T3_905200 status=cleaned name=T3_905200 subsys=client_entities
extern "C" float T3_905200(void *self)
{
    float denom = (float)(*(s32 *)((u8 *)self + 0x510));
    typedef bool (*Fn)(void *);
    if ((*(Fn **)((u8 *)self))[0x4b8 / 8](self) && denom > 0.0f)
    {
        return (float)(u32)(*(s32 *)((u8 *)self + 0x21a4)) / denom;
    }
    return 0.0f;
}

// @decomp va=0x140905130 symbol=T3_905130 status=cleaned name=T3_905130 subsys=client_entities
extern "C" T3_Vec3 T3_905130(void *self)
{
    typedef T3_Vec3 *(*Fn)(void *, T3_Vec3 *);
    T3_Vec3 tmp;
    return *(*(Fn **)((u8 *)self))[0x648 / 8](self, &tmp);
}

struct T3_AlignJob
{
    void (*fn)(void *, float, float, float);
    void *ctx;
    float a;
    float b;
    float c;
    u32 pad;
};

// @decomp va=0x1407b4f00 symbol=T3_7B4F00 status=cleaned name=T3_7B4F00 subsys=client_entities
extern "C" u8 *T3_7B4F00(u8 *raw)
{
    u32 mis = (u32)(uintptr_t)raw;
    mis = (u32)(-(s32)mis) & 7u;
    T3_AlignJob *job = (T3_AlignJob *)(raw + mis);
    job->fn(job->ctx, job->a, job->b, job->c);
    return (u8 *)(job + 1);
}

// @decomp va=0x140905360 symbol=T3_905360 status=cleaned name=T3_905360 subsys=client_entities
extern "C" float T3_905360(void *self)
{
    if (self)
    {
        typedef void *(*Fn)(void *);
        void *sub = (*(Fn **)((u8 *)self))[0x548 / 8](self);
        if (sub)
            return (float)(*(s32 *)((u8 *)sub + 0x1690));
    }
    return 0.0f;
}

// @decomp va=0x14087a280 symbol=T3_87A280 status=cleaned name=T3_87A280 subsys=client_entities
extern "C" float T3_87A280(void *self)
{
    typedef bool (*Fn)(void *);
    if (!(*(Fn **)((u8 *)self))[0x520 / 8](self))
        return 0.0f;
    return *(float *)((u8 *)self + 0xa00);
}

extern "C" void T3_61E8E0(void *p);

// @decomp va=0x14088abf0 symbol=T3_88ABF0 status=cleaned name=T3_88ABF0 subsys=client_entities
extern "C" void T3_88ABF0(u8 *self)
{
    typedef void (*Fn)(void *, float);
    void *base = self - 0x18;
    (*(Fn **)((u8 *)base))[0x3a0 / 8](base, -1293.0f);
    T3_61E8E0(self);
}

// @decomp va=0x140905040 symbol=T3_905040 status=cleaned name=T3_905040 subsys=client_entities
extern "C" T3_Vec3 T3_905040(u8 *self)
{
    typedef T3_Vec3 *(*Fn)(void *);
    void *sub = self + 0x10;
    return *(*(Fn **)((u8 *)sub))[0x10 / 8](sub);
}

extern "C" bool T3_7F16F0(void *self);
extern "C" const float *T3_7EF950(void *self, float *outMat);


extern "C" void T3_8DDB70(const char *fmt, ...);
extern "C" void T3_42AFD0(const T3_Vec3 *in, const T3_Vec3 *axis, float radians, T3_Vec3 *out);


extern "C" float T3_856E50(void *self);
extern "C" void T3_857980(T3_Vec3 *out, void *self);


struct T3_EntSlot
{
    void *ent;
    u32 serial;
    u32 pad0;
    u32 pad1;
    u8 pad2[0x10];
};

extern T3_EntSlot g_T3_EntList[];
extern "C" void T3_A61020(void *a, void **outEnt, void *outExtra);
extern "C" s32 T3_A5A6A0(void *ent);


struct T3_TraceParams
{
    u8 pad0[0x10];
    T3_Vec3 start;
    float pad1;
    T3_Vec3 end;
    u8 pad2[0x34];
    void *ent;
    u8 pad3[0x110];
};

extern "C" bool T3_84BE90(T3_TraceParams *p);

// @decomp va=0x1408ba680 symbol=T3_8BA680 status=cleaned name=T3_8BA680 subsys=client_entities
extern "C" bool T3_8BA680(void *ent, const T3_Vec3 *end, const T3_Vec3 *start)
{
    if (!ent)
    {
        T3_8DDB70("Must have a valid entity to check pass through direction\n");
        return false;
    }
    T3_TraceParams p;
    p.end.x = end->x;
    p.end.y = end->y;
    p.end.z = end->z;
    p.start.x = start->x;
    p.start.y = start->y;
    p.start.z = start->z;
    p.pad1 = 0.0f;
    p.ent = ent;
    return T3_84BE90(&p);
}

struct T3_Globals
{
    u8 pad0[0x10];
    float curtime;
};

extern T3_Globals *g_pT3Globals;
extern "C" void T3_7D7290(void *self, float t, s32 flags);

// @decomp va=0x14089b310 symbol=T3_89B310 status=cleaned name=T3_89B310 subsys=client_entities
extern "C" void T3_89B310(u8 *self)
{
    float dt = g_pT3Globals->curtime - *(float *)(self + 0xa4c);
    float v = dt * *(float *)(self + 0xa20) + *(float *)(self + 0xa24);
    float maxv = *(float *)(self + 0xa50);
    *(float *)(self + 0xa24) = v;
    if (v > maxv && maxv > 0.0f)
    {
        *(float *)(self + 0xa24) = fmodf(v, maxv);
    }
    T3_7D7290(self, g_pT3Globals->curtime, 0);
    *(float *)(self + 0xa4c) = g_pT3Globals->curtime;
}

struct T3_HandleSlot
{
    void *ptr;
    u8 pad[0x20];
};

extern T3_HandleSlot g_T3_Handles[];
extern void *(*g_pT3_FindField)(void *ctx, void *name, s32 a, u8 b);
extern "C" bool T3_937EF0(void *self);


#pragma float_control(precise, on)
struct T3_Proxy
{
    u8 pad[0x8];
    u8 *ent;
    s32 idx;
};

extern "C" void T3_7D7E40(u8 *ent, s32 mask);

// @decomp va=0x1407bfcf0 symbol=T3_7BFCF0 status=cleaned name=T3_7BFCF0 subsys=client_entities
extern "C" void T3_7BFCF0(T3_Proxy *self, float val)
{
    float old = *(float *)(self->ent + (s64)self->idx * 4 + 0x14e4);
    if (old == val)
        return;
    if (old == 0.0f || val == 0.0f)
    {
        T3_7D7E40(self->ent, 0x10);
    }
    *(float *)(self->ent + (s64)self->idx * 4 + 0x14e4) = val;
    if (*(u8 *)(self->ent + 0xee8) == 0)
    {
        T3_7D7E40(self->ent, 8);
    }
}
#pragma float_control(precise, off)

extern u32 g_T3_FovOff;
extern "C" float T3_860F40(u8 *self);


extern "C" float T3_8610C0(u8 *self, void *out);
extern "C" float T3_683D90(u8 *self);


extern "C" float T3_891F60(u8 *self, float t);
extern "C" const char *T3_7DC230(u8 *self);

// @decomp va=0x140890bf0 symbol=T3_890BF0 status=cleaned name=T3_890BF0 subsys=client_entities
extern "C" float T3_890BF0(u8 *self)
{
    s32 state = *(s32 *)(self + 0x1444);
    if (state == 4)
        return T3_891F60(self, g_pT3Globals->curtime);
    if (state != 0)
    {
        T3_8DDB70("Mover %s is not stopped or moving to a train node\n", T3_7DC230(self));
        return 0.0f;
    }
    return *(float *)(self + 0x14b0);
}

extern "C" float T3_42FE50(void *self);


extern "C" void T3_8B1C50(void *out, void *self);
extern "C" void T3_42C5D0(const void *in, T3_Vec3 *out);

// @decomp va=0x1408b1dd0 symbol=T3_8B1DD0 status=cleaned name=T3_8B1DD0 subsys=client_entities
extern "C" T3_Vec3 *T3_8B1DD0(T3_Vec3 *out, void *self)
{
    u8 q[16];
    T3_8B1C50(q, self);
    T3_Vec3 ang;
    T3_42C5D0(q, &ang);
    out->x = ang.x;
    out->y = ang.y;
    out->z = ang.z;
    return out;
}

extern "C" float T3_A43ED0(void *ent);


extern "C" float T3_868750(void *self);
extern "C" float T3_868820(void *self);

