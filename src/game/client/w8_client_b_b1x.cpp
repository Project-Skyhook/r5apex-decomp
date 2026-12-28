// Client 1-call XMM leaf helpers (Wave 8 batch 1x)
#include <stdint.h>
#include <immintrin.h>
#include <intrin.h>

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int32_t  s32;
typedef int64_t  s64;

struct B1X_EntEntry {
    void* m_pEnt;
    s32 m_nSerial;
    u8 _pad[0x14];
};

struct B1X_Globals {
    u8 _pad0[0x10];
    float curtime;      // +0x10
    u8 _pad1[0x14];
    float time28;       // +0x28
};

struct B1X_Vec {
    float x, y, z;
};

struct __declspec(align(16)) B1X_Quat {
    float x, y, z, w;
};

struct B1X_ConVar {
    u8 _pad0[0x68];
    float m_fValue;
    s32 m_nValue;
};

struct B1X_Rect {
    float a, b, c, d;
};

struct B1X_Pair {
    u8* first;
    u8* second;
};

extern "C" {
extern B1X_EntEntry g_b1xEntList[];     // 0x141f33f58
extern B1X_Globals* g_b1xGlobals;       // 0x14171f448
extern B1X_ConVar* g_b1xCvarD4D;        // 0x142320198
extern B1X_ConVar* g_b1xCvar5ED;        // 0x14232a8d8
extern u8 g_b1xBase8CE[];                // 0x167215070
extern u8* g_b1xGlobal8AF;              // 0x168160a78
extern u8 g_b1xTimerStarted;            // 0x168590b3e
extern u64 g_b1xTimerStart;             // 0x164c710a8
extern double g_b1xTimerScale;          // 0x14d40bac0
extern u32 g_b1xOff85F;                 // 0x142386208
extern s32 g_b1xGlobal85F;              // 0x1685acbd4
extern const char s_b1xTimerNotStart[]; // 0x141466238
extern const char s_b1xHealthFrac[];    // 0x141466098
extern u32 g_b1xOff0B3[];               // placeholder
extern u32 g_b1xOffB0, g_b1xOffB1, g_b1xOffB2, g_b1xOffB3, g_b1xOffB4, g_b1xOffB5;
extern u32 g_b1xOffB6, g_b1xOffB7, g_b1xOffB8, g_b1xOffB9, g_b1xOffBA;
extern float g_b1xZeroVec[3];           // 0x167215060
extern B1X_Quat g_b1xQuatIdent;         // 0x1415bd720
extern B1X_Vec g_b1xVec85F;             // 0x16a2e4e60

void  B1X_GetPair(void* ctx, u8** a, u8** b);                   // 0x140a61020
float B1X_90555E(void* a, void* b);                             // 0x140a61230
void* B1X_78304A(void* ent);                                    // 0x1407d9330
void  B1X_7B50EC(void* a, void* b, void* c, s32 d, s32 e, void* f, s32 g, s32 h); // 0x140722880
void  B1X_7B4FF1(void* a, void* b, void* c, s32 d, float e);    // 0x1407221c0
void  B1X_8CED50(void* a, void* b, void* c, void* d, s32 e, s32 f, s32 g, s32 h, float i); // 0x140b768a0
void  B1X_8B3522(void* out, void* b, void* c, B1X_Vec* v);      // 0x1408ed2e0
s32   B1X_91E849(void* ent, s32 val);                           // 0x1405fa690
void  B1X_Warning(const char* fmt, ...);                        // 0x1408ddb70
void  B1X_85FB40(u8* self, s32 g, s32* outA, s32* outB, bool flag); // 0x14089d7c0
float B1X_856E82(void* ent);                                    // 0x140865d90
u64*  B1X_8D4DE9(u64* out);                                     // 0x1411bbd44
void  B1X_80CADA(u8* self, B1X_Vec* vel, bool flag);            // 0x14086c220
bool  B1X_869210(u8* self);                                     // 0x140869210
void  B1X_82553F(u8* self, B1X_Vec* orig, B1X_Vec* vel, void* p, bool b1, bool b2, float f); // 0x140824a90
u8*   B1X_A5E580(void* ctx);                                    // 0x140a5e580
float B1X_8AF9E0(float t);                                      // 0x1408af9e0
void  B1X_897A0B(const B1X_Quat* a, const B1X_Quat* b, B1X_Quat* out); // 0x14042e2f0
void  B1X_85EF20_H(u8* self, B1X_Vec* out, bool flag);          // 0x140858710
void  B1X_84C080(void* self);                                   // 0x14084c080
float B1X_892138(float target, float cur, float step);          // 0x1404e1cc0


// @decomp va=0x1409057e0 symbol=B1X_9057E0 status=cleaned name=sub_1409057e0 subsys=client_entities
float B1X_9057E0(void* ctx, void* unused) {
    u8* a;
    u8* b;
    B1X_GetPair(ctx, &a, &b);
    if (!a)
        return 0.0f;
    return *(float*)(a + 0x1ba0);
}

// @decomp va=0x1409057a0 symbol=B1X_9057A0 status=cleaned name=sub_1409057a0 subsys=client_entities
float B1X_9057A0(void* ctx, void* unused) {
    u8* a;
    u8* b;
    B1X_GetPair(ctx, &a, &b);
    if (!a)
        return 0.0f;
    return (float)*(s32*)(a + 0x133c);
}








// @decomp va=0x14085ed00 symbol=B1X_85ED00 status=cleaned name=sub_14085ed00 subsys=client_entities
void B1X_85ED00(u8* self, B1X_Vec* out) {
    if (g_b1xCvar5ED->m_nValue != 0 || !B1X_869210(self)) {
        out->x = *(float*)(self + 0x2098) + out->x;
        out->y = *(float*)(self + 0x209c) + out->y;
        out->z = *(float*)(self + 0x20a0) + out->z;
    }
}







// @decomp va=0x14091e810 symbol=B1X_91E810 status=cleaned name=sub_14091e810 subsys=client_entities
bool B1X_91E810(u8* self, s32 lo, s32 hi, float t) {
    if (self[0x13c])
        return false;
    u8* ent = *(u8**)(self + 0x1c0);
    s32 v = B1X_91E849(ent, *(s32*)(ent + 0xf2c));
    if (v >= lo && v <= hi)
        return *(bool*)(*(u8**)(self + 0x1c0) + 0xf00);
    return (g_b1xGlobals->curtime - t) > 0.2f;
}

// @decomp va=0x1408cc130 symbol=B1X_8CC130 status=cleaned name=sub_1408cc130 subsys=client_entities
float B1X_8CC130(void) {
    if (!g_b1xTimerStarted) {
        B1X_Warning(s_b1xTimerNotStart);
        return 0.0f;
    }
    u64 now = __rdtsc();
    g_b1xTimerStarted = 0;
    u64 diff = now - g_b1xTimerStart;
    g_b1xTimerStart = diff;
    return (float)((double)diff * g_b1xTimerScale);
}

// @decomp va=0x1408ced10 symbol=B1X_8CED10 status=cleaned name=sub_1408ced10 subsys=client_entities
void B1X_8CED10(void* a, void* b, void* c, s32 d, s32 e, s32 f, s32 g, float h) {
    B1X_8CED50(a, b, c, g_b1xBase8CE, d, e, f, g, h);
}
}
