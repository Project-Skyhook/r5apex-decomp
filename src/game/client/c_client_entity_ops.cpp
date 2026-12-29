// Client entity ConVar, team, prediction copy, KeyValues, and utility operations.
#include "tier0/platform.h"
#include <stdint.h>
#include <immintrin.h>
#include <intrin.h>
#include <string.h>
#include <malloc.h>
#include <stdarg.h>
#include <math.h>

// ===========================================================================
// Client 1-call XMM leaf helpers (Wave 8 batch 1x)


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

// ===========================================================================
// Client entity helpers (Wave 8 batch 4-call)


struct B4C_Shared {
    u8 _pad0[0x4428];
    void* m_pErr;
    u8 _pad1[8];
    s32 m_nError;
};

struct B4C_SQFrame {
    void* m_pArgs; // +0x00 ..
};

struct B4C_SQArg {
    u8 _pad0[0x18];
    void* m_p18;
    s32 m_n20;
    u32 _pad1;
    void* m_p28;
    u32 _pad2;
    void* m_p38;
};

struct B4C_SQVM {
    u8 _pad0[0x58];
    B4C_SQArg* m_pArgs;
    B4C_Shared* m_pShared;
};

struct B4C_EntEntry {
    void* m_pEnt;
    s32 m_nSerial;
    u8 _pad[0x14];
};

struct B4C_VecElem {
    u8 _pad[0x20];
    u8* m_pEnt;
};

struct B4C_Vec {
    B4C_VecElem* m_pData;
    u8 _pad[0x10];
    s32 m_nCount;
};

struct B4C_Host {
    u8 _pad[0x10];
    B4C_Vec m_vec;
};

struct B4C_KeyOut {
    const char* m_pszVal;
    u8 _pad[6];
    u16 m_nType;
};

extern "C" {
extern B4C_EntEntry g_b4cEntList[]; // 0x141f33f58
extern u8* g_b4cWepInfoArr;         // 0x142327de8
extern const char** g_b4cModStrs;   // 0x164c7c978
extern u8* g_b4cAiSettings;         // 0x16570c5c0
extern u8 g_b4cRuiArr[];            // 0x1646e4688
extern u8 g_b4cStrPool[];           // 0x14c01baa0
extern void* g_b4cVtbl0;            // 0x141457af0
extern void* g_b4cVtbl1;            // 0x14144d4d0
extern void* g_b4cVtbl2;            // 0x14144e918
extern void* g_b4cVtbl3;            // 0x141450750
extern void* g_b4cVtbl4;            // 0x141452b98
extern void* g_b4cVtbl5;            // 0x141453fb8

extern const char s_b4cEmpty[];     // 0x141324120
extern const char s_b4cNoWep[];     // 0x14145cbb0
extern const char s_b4cNotAsset[];  // 0x1414628d0
extern const char s_b4cFnWithMods[];// 0x141462900
extern const char s_b4cFnGlobal[];  // 0x1414628a0
extern const char s_b4cAiUnset[];   // 0x141431e40
extern const char s_b4cPrecache[];  // 0x141462578
extern const char s_b4cEmptyImg[];  // 0x1414625b0
extern const char s_b4cNestedRui[]; // 0x141408c90
extern const char s_b4cLunge1[];    // 0x14145a720
extern const char s_b4cLunge2[];    // 0x14145a770

void B4C_RemoveAt(B4C_Vec* vec, s32 idx);                                   // 0x14090d200
void B4C_Detach(void* ent, s32 a, bool b, s32 c, bool d);                   // 0x140b18df0
void B4C_SQNewTable(B4C_SQVM* v, s32 sz);                                   // 0x141062040
void B4C_Warning(const char* fmt, ...);                                     // 0x1408ddb70
void B4C_SQPushString(B4C_SQVM* v, const char* s, s32 len);                 // 0x141061a50
void B4C_SQPushStringB(B4C_SQVM* v, const char* s, s32 len);                // 0x141061b50
void B4C_SQArrayAppend(B4C_SQVM* v, s32 idx);                               // 0x1410621f0
void B4C_BaseCtor(void* self);                                              // 0x1406161b0
void B4C_Notify1(void* sub);                                                // 0x1407f12f0
void B4C_Notify2(void* sub, s32 a);                                         // 0x1407f15d0
void B4C_FreeStr(void* pool, u16 idx);                                      // 0x1402ee9d0
void B4C_LookupKeyField(B4C_KeyOut* out, const char* w, const char* k, B4C_KeyOut* mods); // 0x1408b3d10
void B4C_SQThrow(void* err, B4C_SQVM* v);                                   // 0x141055b50
const char* B4C_GetClassName(void* self);                                   // 0x1407dc230
void* B4C_FindKey(void* tbl, void* key, s32 a);                             // 0x1404744e0
void B4C_CopyVal(void* src, void* dst);                                     // 0x140c47290
bool B4C_Precache(B4C_SQVM* v, const char* name);                           // 0x1405bdc20
s32  B4C_GetRuiHandle(B4C_SQVM* v, s32 idx);                                // 0x140720a20
void B4C_DestroyRui(void* rui);                                             // 0x1407212c0
bool B4C_PredA(void* self);                                                 // 0x140869210
bool B4C_PredB(void* self);                                                 // 0x140869300







// @decomp va=0x1408f9c20 symbol=B4C_8F9C20 status=cleaned name=sub_1408f9c20 subsys=client_entities
s32 B4C_8F9C20(B4C_SQVM* v) {
    const char* name = (const char*)v->m_pArgs->m_p18 + 0x40;
    if (name && *name) {
        if (!B4C_Precache(v, name))
            B4C_Warning(s_b4cPrecache, name);
    } else {
        B4C_Warning(s_b4cEmptyImg);
    }
    if (!v->m_pShared->m_nError)
        return 0;
    B4C_SQThrow(v->m_pShared->m_pErr, v);
    return -1;
}



}

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client ConVar lookup/get/set/reset helpers
// ---------------------------------------------------------------------------

struct ConVarData
{
    void** vtable;            // +0x00
    u8 pad_08[0x08];          // +0x08
    const char* m_pszDefault; // +0x10
    const char* m_pszString;  // +0x18
    u8 pad_20[0x08];          // +0x20
    float m_fValue;           // +0x28
    int m_nValue;             // +0x2c
};

struct ConVarObj
{
    u8 pad_00[0x40];
    ConVarData m_Inner; // +0x40
};

class ICVarClient
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual ConVarObj* FindVar(const char* pName) = 0; // +0x80
};

class IConVarClient
{
public:
    virtual void vf00() = 0;
    virtual void SetValue(const char* value) = 0; // +0x08 (reversed overload order in MSVC vtable)
    virtual void SetValue(float value) = 0;       // +0x10
    virtual void SetValue(int value) = 0;         // +0x18
    virtual void vf20() = 0;
    virtual void vf28() = 0;
    virtual bool IsFlagSet(int flag) = 0;         // +0x30
};

class IEngineClientCVar
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0;
    virtual void ExecuteClientCmd(const char* pszCmd) = 0; // +0xb8
};

extern ICVarClient* g_pCVarClient;
extern IEngineClientCVar* g_pEngineClientCVar;
extern ConVarObj g_NullConVarClient;
extern bool g_bCVarClientWarned;
extern "C" void Client_Warning(const char* fmt, ...);

static __forceinline ConVarData* LookupConVarData(const char* pName)
{
    ConVarObj* pObj = g_pCVarClient ? g_pCVarClient->FindVar(pName) : &g_NullConVarClient;
    return pObj ? &pObj->m_Inner : nullptr;
}

static __forceinline void WarnInvalidConVar(const char* pName)
{
    if (g_pCVarClient || g_bCVarClientWarned)
        *(volatile bool*)&g_bCVarClientWarned = false;
    Client_Warning("ConVar %s is not valid", pName);
}

static inline void MaybeSavePlayerConfig(ConVarData* pData)
{
    if (((IConVarClient*)pData)->IsFlagSet(0x1000000))
        g_pEngineClientCVar->ExecuteClientCmd("savePlayerConfig");
}

struct ConVarRefClient
{
    ConVarObj* m_pConVar;
    ConVarData* m_pConVarState;

    __forceinline void Init(const char* pName)
    {
        m_pConVar = g_pCVarClient ? g_pCVarClient->FindVar(pName) : &g_NullConVarClient;
        m_pConVarState = m_pConVar ? &m_pConVar->m_Inner : nullptr;
    }

    __forceinline bool IsValid() const
    {
        return m_pConVarState && m_pConVarState != &g_NullConVarClient.m_Inner;
    }
};





// @decomp va=0x1408d48b0 symbol=Client_SetConVarString status=cleaned name=Client_SetConVarString subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_SetConVarString(const char* pName, const char* pValue)
{
    ConVarData* pData = LookupConVarData(pName);
    if (!pData || pData == &g_NullConVarClient.m_Inner)
    {
        WarnInvalidConVar(pName);
        return;
    }
    ((IConVarClient*)pData)->SetValue(pValue);
    MaybeSavePlayerConfig(pData);
}

// @decomp va=0x1408d4990 symbol=Client_SetConVarInt status=cleaned name=Client_SetConVarInt subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_SetConVarInt(const char* pName, int value)
{
    ConVarData* pData = LookupConVarData(pName);
    if (!pData || pData == &g_NullConVarClient.m_Inner)
    {
        WarnInvalidConVar(pName);
        return;
    }
    ((IConVarClient*)pData)->SetValue(value);
    MaybeSavePlayerConfig(pData);
}

// @decomp va=0x1408d4a60 symbol=Client_SetConVarFloat status=cleaned name=Client_SetConVarFloat subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_SetConVarFloat(const char* pName, float value)
{
    ConVarData* pData = LookupConVarData(pName);
    if (!pData || pData == &g_NullConVarClient.m_Inner)
    {
        WarnInvalidConVar(pName);
        return;
    }
    ((IConVarClient*)pData)->SetValue(value);
    MaybeSavePlayerConfig(pData);
}

// @decomp va=0x1408d4b40 symbol=Client_SetConVarBool status=cleaned name=Client_SetConVarBool subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_SetConVarBool(const char* pName, bool value)
{
    ConVarData* pData = LookupConVarData(pName);
    if (!pData || pData == &g_NullConVarClient.m_Inner)
    {
        WarnInvalidConVar(pName);
        return;
    }
    ((IConVarClient*)pData)->SetValue((int)value);
    MaybeSavePlayerConfig(pData);
}

// @decomp va=0x1408d4c20 symbol=Client_ResetConVar status=cleaned name=Client_ResetConVar subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_ResetConVar(const char* pName)
{
    ConVarData* pData = LookupConVarData(pName);
    if (!pData || pData == &g_NullConVarClient.m_Inner)
    {
        WarnInvalidConVar(pName);
        return;
    }
    ((IConVarClient*)pData)->SetValue(pData->m_pszDefault);
    MaybeSavePlayerConfig(pData);
}

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client fast leaf, heap, and Squirrel binding helpers
// ---------------------------------------------------------------------------

// ---- Entity slot / bitfield / local-player helpers ----

struct FW_CEntInfo
{
    void* m_pEntity;    // +0x00
    int m_SerialNumber; // +0x08
    int m_pad0c;
    u8 pad_10[0x10];
};

struct FW_CBaseHandle
{
    u16 m_Index;
    u16 m_Serial;
};

extern FW_CEntInfo g_FWEntList[];
extern FW_CBaseHandle g_FWLocalPlayer;


// @decomp va=0x14087a350 symbol=Client_GetSlotBufferInfo status=cleaned name=Client_GetSlotBufferInfo subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_GetSlotBufferInfo(u8* self, int slot, void** ppBuf, int* pVal)
{
    typedef bool (__fastcall* Fn520)(void*);
    if ((*(Fn520*)(*(u8**)self + 0x520))(self) && (u32)slot <= 12)
    {
        int off;
        switch (slot)
        {
        case 1:  off = 0xc1c; break;
        case 2:  off = 0xc5c; break;
        case 3:  off = 0xc9c; break;
        case 4:  off = 0xcdc; break;
        case 5:  off = 0xd1c; break;
        case 6:  off = 0xd5c; break;
        case 7:  off = 0xd9c; break;
        case 8:  off = 0xddc; break;
        case 9:  off = 0xe1c; break;
        case 10: off = 0xe5c; break;
        case 11: off = 0xe9c; break;
        case 12: off = 0xedc; break;
        default: off = 0xbdc; break;
        }
        *ppBuf = self + off;
        *pVal = *(int*)(self + (size_t)slot * 4 + 0xf1c);
    }
}


// ---- Heap & Median-3 helpers (0x14091d000..0x14091d190) ----

struct FW_HeapState
{
    u8 pad_00[0x12df0];
    u16 weights[1]; // +0x12df0
};

struct FW_SortItem16
{
    u32 f0;   // +0x00
    u32 key2; // +0x04
    u32 f8;   // +0x08
    s32 key1; // +0x0c
}; // sizeof = 0x10

extern FW_HeapState g_FWHeapState;

static __forceinline bool FW_ItemLess(const FW_SortItem16& a, const FW_SortItem16& b)
{
    if (a.key1 < b.key1)
        return true;
    if (a.key1 != b.key1)
        return false;
    return a.key2 > b.key2;
}



// @decomp va=0x14091d190 symbol=Heap_Med3_SortItem16 status=cleaned name=Heap_Med3_SortItem16 subsys=client_entities
extern "C" DECOMP_NOINLINE void Heap_Med3_SortItem16(FW_SortItem16* first, FW_SortItem16* mid, FW_SortItem16* last)
{
    if (FW_ItemLess(*mid, *first))
    {
        FW_SortItem16 t = *mid;
        *mid = *first;
        *first = t;
    }
    if (FW_ItemLess(*last, *mid))
    {
        FW_SortItem16 t = *last;
        *last = *mid;
        *mid = t;
        if (FW_ItemLess(*mid, *first))
        {
            FW_SortItem16 t2 = *mid;
            *mid = *first;
            *first = t2;
        }
    }
}

// ---- Ring buffer slot allocator (0x140889c50) ----

struct FW_NetVarEntRef
{
    int m_nEntityIdx; // +0x00
    int m_nSlots[32]; // +0x04 (pairs: entIdx, varIdx)
    int m_nCount;     // +0x84
}; // sizeof = 0x88

extern int g_FWNextNetVarSlot;
extern FW_NetVarEntRef g_FWNetVarRefs[];
extern "C" void FW_Error(const char* fmt, ...);


// ---- Squirrel bool bindings (0x1407b0fe0, 0x1408f8780) ----

struct FW_SQObj
{
    u32 _type;
    u32 _pad;
    union
    {
        int _integer;
        float _float;
        u64 _raw;
    };
}; // sizeof = 0x10
static_assert(sizeof(FW_SQObj) == 0x10, "FW_SQObj must be 16 bytes");

struct FW_SQShared
{
    u8 pad_0000[0x4428];
    void* _lasterror; // +0x4428
    u8 pad_4430[8];
    int _hasError;    // +0x4438
};

struct FW_SQVM
{
    u8 pad_00[0x58];
    FW_SQObj* _stack;     // +0x58
    FW_SQShared* _shared; // +0x60
};

struct FW_ICVar
{
    virtual void v0() = 0;
    u8 pad_08[0x78];
    virtual void* FindVar(const char* name) = 0; // +0x80 (placeholder)
};

struct FW_ConVarBase
{
    u8 pad_00[0x40];
    int m_nVal; // placeholder
};

extern void* g_pFWCVar;
extern u8 g_FWDefaultConVar[];
extern u8 g_FWDefaultConVarInner[];
extern bool g_bFWCVarWarned;

extern "C" void FW_sq_pushbool(FW_SQVM* v, u32 val);
extern "C" void FW_SQVM_ThrowError(void* err, FW_SQVM* v);

// ===========================================================================
// Client entities hunt batch 1: clones & clean small functions (Wave 8)


struct H1_Shared {
    u8 _pad0[0x4428];
    void* m_pErr;
    u8 _pad1[8];
    s32 m_nError;
};

struct H1_VM {
    u8 _pad0[0x60];
    H1_Shared* m_pShared;
};

struct H1_SQArg {
    u64 val;
    u32 pad;
    u32 type;
};

struct H1_Vtbl7F {
    u8 _pad[0x518];
    bool (*Check)(void*);
};

struct H1_Obj7F {
    H1_Vtbl7F* vtbl;
    u8 _pad[0x9fc];
    s32 f_a04;
    u8 _pad2[0xe0];
    s32 f_ae8;
};

struct H1_SettingDesc {
    u16 m_nType;
    u16 _pad;
    u32 m_nOffset; // low 24 bits
};

struct H1_Globals {
    u8 _pad0[0x10];
    float curtime;
    u8 _pad1[0x14];
    float time28;
    u8 _pad2[0x10];
    s32 state3c;
};

struct H1_Vec {
    float x, y, z;
};

struct H1_Vec4 {
    float x, y, z, w;
};

struct H1_LinkNode {
    u32 m_nTag;
    u8 _pad[0x2c];
    H1_LinkNode* m_pNext;
};

struct H1_FilterVec {
    u64* m_pData;
    u8 _pad[0x98];
    s64 m_nCount;
};

struct H1_FreeList {
    u8 _pad[8];
    u8* m_pData;
    u8 _pad2[0x12];
    u16 m_nCount;
    u16 m_nHead;
};

struct H1_ModEntry {
    u8 _pad[0x10];
    u64 m_nKey;
    u8 _pad2[8];
    void* m_pVal;
    u8 _pad3[8];
};

extern "C" {
extern const char s_h1Empty[];          // 0x141324120
extern const char s_h1NotType[];        // 0x141478e68
extern const char s_h1NoExist[];        // 0x141478e40
extern const char s_h1TypeInt[];        // 0x14131fdf8
extern const char s_h1TypePtr[];        // 0x14131fe18
extern const char s_h1GrappleOff[];     // 0x14145ac78
extern const char s_h1ScrOffCli[];      // 0x14145b4a0
extern const char s_h1ScrOff[];         // 0x14145b630
extern const char s_h1Convar[];         // 0x1413ae024
extern const char s_h1LungePitch[];     // 0x14145afa8
extern const char s_h1LungeFly[];       // 0x14145a6e0
extern const char s_h1IdxRange[];       // 0x14145b850
extern const char s_h1EmptyTbl[];       // 0x1414624d0

extern void* g_h1AF590;                 // 0x1422c7600
extern u8 g_h1B13D0;                    // 0x14171dc2e
extern u8 g_h1B05F0_a;                  // 0x14d415088
extern u64 g_h1B05F0_b;                 // 0x14d415058
extern u64 g_h1B05F0_c;                 // 0x14d415130
extern u8* g_h1GameUI;                  // 0x14d4dcfe8
extern s32 g_h1AF890;                   // 0x14d4d96e4
extern u8* g_h1AiTbl;                   // 0x16570c5c0
extern u32 g_h1StateOff;                // 0x1423880e0
extern u8* g_h1StatePtrs[];             // 0x16859d630
extern s32 g_h1SlotCnt;                 // 0x168592dd4
extern void* g_h1Slots[];               // 0x168590e00
extern H1_Globals* g_h1Globals;         // 0x14171f448
extern u8 g_h1HashTbl[];                // 0x16723fb30
extern void* g_h1SQVM;                  // 0x14d4151f0
extern u8 g_h1Callbacks[];              // 0x14171ff48

H1_SettingDesc* H1_FindSetting(void* tbl, const char* name);    // 0x140fb3e00
void  H1_Warning(const char* fmt, ...);                         // 0x1408ddb70
void  H1_Throw(void* err, H1_VM* v);                            // 0x141055b50
void  H1_GetPair(void* ctx, u8** a, u8** b);                    // 0x140a61020
float H1_905449(u8* a);                                         // 0x140a50aa0
float H1_905849(u8* a);                                         // 0x140a59fd0
void  H1_71C660(void* p);                                       // 0x14071c660
void  H1_71C970(s32 x);                                         // 0x14071c970
s32   H1_4748F0(H1_LinkNode* n, s32 z);                         // 0x1404748f0
float H1_474A20(H1_LinkNode* n, s32 z);                         // 0x140474a20
void  H1_93AC20(u8* self, s32 dir);                             // 0x14093ac20
void  H1_29DFF0(u8* self, bool b);                              // 0x14029dff0
void  H1_29E590(u8* self, bool b);                              // 0x14029e590
void  H1_29EB20(u8* self, bool b);                              // 0x14029eb20
void  H1_9EF160(void* p, s32 a, s32 sz, u64* out);              // 0x1409ef160
bool  H1_84BE90(u8* self);                                      // 0x14084be90
void  H1_84A4A0(u8* self);                                      // 0x14084a4a0
void  H1_SQCall(void* vm, void* fn, H1_SQArg* args, s32 n, void* ret, void* ctx); // 0x141055bf0
bool  H1_IsLunging(u8* self);                                   // 0x140869210
void  H1_868F80(u8* self);                                      // 0x140868f80
void* H1_4847A0(void);                                          // 0x1404847a0
void  H1_487680(void* a, void* b, void* c);                     // 0x140487680
s32   H1_5B9410(const char* name);                              // 0x1405b9410
s32   H1_92B210(void* ui);                                      // 0x14092b210
void* H1_C5BED0(void* a, void* b, void* c, void* d, void* e, void* f); // 0x140c5bed0
void  H1_90D340(void* p);                                       // 0x14090d340
void  H1_61AAE0(u8* self);                                      // 0x14061aae0
void  H1_C47320(void* dst, void* src);                          // 0x140c47320
void  H1_9292C0(u8* self);                                      // 0x1409292c0
void  H1_4A6640(u8* self);                                      // 0x1404a6640

static __forceinline s32 H1_FinishVoid(H1_VM* v) {
    if (!v->m_pShared->m_nError)
        return 0;
    H1_Throw(v->m_pShared->m_pErr, v);
    return -1;
}



// @decomp va=0x1407af590 symbol=H1_7AF590 status=cleaned name=sub_1407af590 subsys=client_entities
s32 H1_7AF590(H1_VM* v) {
    g_h1AF590 = nullptr;
    return H1_FinishVoid(v);
}




// @decomp va=0x14088e820 symbol=H1_88E820 status=cleaned name=ScriptMoverLightweight_Client::vfunc_260 subsys=client_entities
bool H1_88E820(u8* self) {
    if (!self[0x1544])
        return false;
    if (self[0x1440])
        return false;
    if (self[0x1534])
        return false;
    return (u32)(*(s32*)(self + 0x1444) - 1) <= 4u;
}

// @decomp va=0x14088e850 symbol=H1_88E850 status=cleaned name=ScriptMoverLightweight_Client::vfunc_261 subsys=client_entities
bool H1_88E850(u8* self) {
    if (!self[0x1544])
        return false;
    if (self[0x1440])
        return false;
    if (self[0x1534])
        return false;
    return (u32)(*(s32*)(self + 0x14f4) - 1) <= 3u;
}

// @decomp va=0x14087f900 symbol=H1_87F900 status=cleaned name=sub_14087f900 subsys=client_entities
s32 H1_87F900(H1_Obj7F* self) {
    if (!self->vtbl->Check(self))
        return 0;
    return self->f_a04;
}

// @decomp va=0x14087f930 symbol=H1_87F930 status=cleaned name=sub_14087f930 subsys=client_entities
s32 H1_87F930(H1_Obj7F* self) {
    if (!self->vtbl->Check(self))
        return 0;
    return self->f_ae8;
}



// @decomp va=0x1407b4e80 symbol=H1_7B4E80 status=cleaned name=sub_1407b4e80 subsys=client_entities
u8* H1_7B4E80(u8* cmd) {
    u64 pad = (u64)(-(s32)(uintptr_t)cmd) & 7;
    u8* base = cmd + pad;
    H1_71C660(*(void**)(base + 8));
    return base + 0x10;
}

// @decomp va=0x1407b4ed0 symbol=H1_7B4ED0 status=cleaned name=sub_1407b4ed0 subsys=client_entities
u8* H1_7B4ED0(u8* cmd) {
    u64 pad = (u64)(-(s32)(uintptr_t)cmd) & 7;
    u8* base = cmd + pad;
    H1_71C970(*(s32*)(base + 4));
    return base + 8;
}

// @decomp va=0x14084bdb0 symbol=H1_84BDB0 status=cleaned name=sub_14084bdb0 subsys=client_entities
s32 H1_84BDB0(u8* self, u32 tag, s32 defVal) {
    for (H1_LinkNode* n = *(H1_LinkNode**)(self + 0x38); n; n = n->m_pNext) {
        if ((n->m_nTag & 0xffffffu) == tag)
            return H1_4748F0(n, 0);
    }
    return defVal;
}

// @decomp va=0x14084bde0 symbol=H1_84BDE0 status=cleaned name=sub_14084bde0 subsys=client_entities
float H1_84BDE0(u8* self, u32 tag, float defVal) {
    for (H1_LinkNode* n = *(H1_LinkNode**)(self + 0x38); n; n = n->m_pNext) {
        if ((n->m_nTag & 0xffffffu) == tag)
            return H1_474A20(n, 0);
    }
    return defVal;
}



// @decomp va=0x14085f330 symbol=H1_85F330 status=cleaned name=sub_14085f330 subsys=client_entities
bool H1_85F330(u8* self) {
    if (!self[0x31a8]) {
        s32 s = *(s32*)(*(u8**)(self + 0x2240) + g_h1StateOff);
        if (s != 1 && s != 3)
            return false;
    }
    return *(bool*)(self + 0x2f00);
}


// @decomp va=0x14093b5e0 symbol=H1_93B5E0 status=cleaned name=BaseModUI::DropDownMenu::vfunc_113 subsys=client_entities
void H1_93B5E0(u8* self, s32 dir) {
    if (dir > 0) {
        if (self[0x3f4])
            H1_93AC20(self, 0);
    } else if (dir < 0) {
        if (self[0x3f4])
            H1_93AC20(self, 1);
    }
}

// @decomp va=0x140914a80 symbol=H1_914A80 status=cleaned name=sub_140914a80 subsys=client_entities
void H1_914A80(u8* self) {
    if (self[0x10050])
        H1_29DFF0(self, true);
    else if (self[0x10051])
        H1_29E590(self, true);
    else
        H1_29EB20(self, true);
}



// @decomp va=0x140867d40 symbol=H1_867D40 status=cleaned name=sub_140867d40 subsys=client_entities
u8* H1_867D40(u8* self) {
    u8* data = *(u8**)(self + 0x2240);
    return g_h1StatePtrs[*(s32*)(data + g_h1StateOff)];
}


// @decomp va=0x1408681d0 symbol=H1_8681D0 status=cleaned name=C_Player::vfunc_152 subsys=client_entities
bool H1_8681D0(u8* self) {
    s32 s = *(s32*)(*(u8**)(self + 0x2240) + g_h1StateOff);
    return s == 1 || s == 3;
}










// @decomp va=0x140869090 symbol=H1_869090 status=cleaned name=sub_140869090 subsys=client_entities
void H1_869090(u8* self, bool lock) {
    if (!H1_IsLunging(self)) {
        H1_Warning(s_h1LungePitch);
        return;
    }
    self[0x3b11] = lock;
}

// @decomp va=0x140869060 symbol=H1_869060 status=cleaned name=sub_140869060 subsys=client_entities
void H1_869060(u8* self) {
    if (!H1_IsLunging(self)) {
        H1_Warning(s_h1LungeFly);
        return;
    }
    self[0x3b10] = 1;
}

// @decomp va=0x1408692a0 symbol=H1_8692A0 status=cleaned name=sub_1408692a0 subsys=client_entities
bool H1_8692A0(u8* self) {
    if (!H1_IsLunging(self))
        return false;
    return self[0x3ae0] == 0;
}

// @decomp va=0x1408692d0 symbol=H1_8692D0 status=cleaned name=sub_1408692d0 subsys=client_entities
bool H1_8692D0(u8* self) {
    if (!H1_IsLunging(self))
        return false;
    return *(bool*)(self + 0x3ae0);
}


// @decomp va=0x1407abc30 symbol=H1_7ABC30 status=cleaned name=sub_1407abc30 subsys=client_entities
s32 H1_7ABC30(H1_VM* v) {
    g_h1GameUI[0x2fe] = 1;
    return H1_FinishVoid(v);
}


// @decomp va=0x1407aec60 symbol=H1_7AEC60 status=cleaned name=sub_1407aec60 subsys=client_entities
s32 H1_7AEC60(H1_VM* v) {
    return H1_FinishVoid(v);
}

// @decomp va=0x1407a0010 symbol=H1_7A0010 status=cleaned name=sub_1407a0010 subsys=client_entities
void H1_7A0010(s32 idx) {
    void* fn = *(void**)(g_h1Callbacks + (s64)idx * 0x20);
    if (fn)
        H1_SQCall(g_h1SQVM, fn, nullptr, 0, nullptr, nullptr);
}

// @decomp va=0x140868350 symbol=H1_868350 status=cleaned name=sub_140868350 subsys=client_entities
void H1_868350(u8* self) {
    self[0x2c7c] = 0;
    *(s32*)(self + 0x2c80) = 0;
    self[0x2c94] = 0;
    H1_868F80(self);
    *(s32*)(self + 0x2c90) = 0;
    self[0x1bdd] = 0;
}


// @decomp va=0x1407886f0 symbol=H1_7886F0 status=cleaned name=sub_1407886f0 subsys=client_entities
void H1_7886F0(void* p) {
    void* ui = g_h1GameUI;
    H1_487680(H1_4847A0(), ui, p);
}

// @decomp va=0x1408b27d0 symbol=H1_8B27D0 status=cleaned name=sub_1408b27d0 subsys=client_entities
s32 H1_8B27D0(const char* name) {
    if (name && *name)
        return H1_5B9410(name);
    H1_Warning(s_h1EmptyTbl);
    return -1;
}




// @decomp va=0x1408978d0 symbol=H1_8978D0 status=cleaned name=C_ScriptMoverTrainNode::vfunc_8 subsys=client_entities
void H1_8978D0(u8* self) {
    H1_61AAE0(self);
    *(s32*)(self + 0x9f8) = self[0x9ec];
}

// @decomp va=0x140867de0 symbol=H1_867DE0 status=cleaned name=sub_140867de0 subsys=client_entities
s32 H1_867DE0(u8* self, void* dst) {
    H1_C47320(dst, self + 0x2240);
    return 1;
}

}

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client entity helpers, bitset/list utilities, and heap ops
// ---------------------------------------------------------------------------

struct CClientEntInfo
{
    void* m_pEntity;     // +0x00
    int m_SerialNumber;  // +0x08
    int m_pad0c;
    u8 m_pad10[0x10];
};

extern CClientEntInfo g_ClientEntityList[];
extern int g_nTrackedEntCount;
extern u32* g_pTrackedEnts;
extern u32 g_hCurrentTrackedEnt;
extern u8 g_CollisionRuleData[];
extern u8* g_pClientGlobals;

struct NamedIntEntry
{
    const char* name;
    int value;
};
extern NamedIntEntry g_ParticleQueryNameMap[4];

struct ClientLinkedNode
{
    u8 pad_00[0x08];
    u16 prev; // +0x08
    u16 next; // +0x0a
    u8 pad_0c[0x04];
};

struct ClientGlobalLinkedList
{
    ClientLinkedNode* m_pMemory; // +0x00
    u16 m_nCapacity;             // +0x08
    u8 pad_0a[0x0e];
    u16 m_Head;                  // +0x18
    u16 m_Tail;                  // +0x1a
    u16 pad_1c;
    u16 m_Count;                 // +0x1e
    u16 pad_20;
    u16 m_nMaxUsed;              // +0x22
};
extern ClientGlobalLinkedList g_GlobalLinkedList;

struct ClientMemberNode
{
    u8 pad_00[0x0c];
    u16 prev; // +0x0c
    u16 next; // +0x0e
};

struct ClientMemberList
{
    ClientMemberNode* m_pMemory; // +0x00
    u16 m_nCapacity;             // +0x08
    u8 pad_0a[0x0e];
    u16 m_Head;                  // +0x18
    u16 m_Tail;                  // +0x1a
    u16 pad_1c;
    u16 m_Count;                 // +0x1e
    u16 pad_20;
    u16 m_nMaxUsed;              // +0x22
};

struct ClientHashEntry
{
    u64 key;      // +0x00
    u64 pad_08;   // +0x08
    u8* value;    // +0x10
    u64 pad_18;   // +0x18
};
extern u8 g_ClientHashTable[];
extern const char g_szEmptyHashStr[];

struct ClientTable50
{
    char name[0x50];
};
extern int g_nTable50Count;
extern ClientTable50 g_Table50[];

struct ClientTable30
{
    char name[0x30];
};
extern int g_nTable30Count;
extern ClientTable30 g_Table30[];

extern const char** g_pIndirectStringTable;

extern int g_nGameMoveHullOffset;
extern int g_nGameMoveHullStride;

struct ClientHeapPair
{
    int lo;
    int hi;
};

struct ClientDirtyBucket
{
    u32 start;
    u32 count;
};

struct ClientDirtySlot
{
    ClientDirtyBucket buckets[32768]; // +0x00000
    u32 count;                        // +0x40000
};
extern ClientDirtySlot g_DirtySlots[28];
extern u32* g_pDirtyIndexList;
extern u64* g_pDirtyBitset;

struct ClientHeapState
{
    u8 pad_00[0x12df0];
    u16 weights[1]; // +0x12df0
};
extern ClientHeapState g_HeapState;

static inline void* ClientResolveHandle(u32 handle)
{
    if (handle == 0xFFFFFFFFu)
        return nullptr;
    CClientEntInfo* info = &g_ClientEntityList[handle & 0xFFFFu];
    if (info->m_SerialNumber == (int)(handle >> 16))
        return info->m_pEntity;
    return nullptr;
}

static inline int ClientToLower(int c)
{
    return (unsigned int)(c - 'A') <= 25u ? (c + 32) : c;
}

static inline int ClientStricmp(const char* s1, const char* s2)
{
    for (;;)
    {
        int c1 = (unsigned char)s1[0];
        int c2 = (unsigned char)s2[0];
        if (c1 != c2)
        {
            if (c2 == 0)
                return c1 - c2;
            int l1 = ClientToLower(c1);
            int l2 = ClientToLower(c2);
            if (l1 != l2)
                return l1 - l2;
        }
        else if (c1 == 0)
        {
            return 0;
        }

        c1 = (unsigned char)s1[1];
        c2 = (unsigned char)s2[1];
        s1 += 2;
        s2 += 2;
        if (c1 != c2)
        {
            if (c2 == 0)
                return c1 - c2;
            int l1 = ClientToLower(c1);
            int l2 = ClientToLower(c2);
            if (l1 != l2)
                return l1 - l2;
        }
        else if (c1 == 0)
        {
            return 0;
        }
    }
}










// @decomp va=0x140875f30 symbol=Client_CopyFieldString13 status=cleaned name=Client_CopyFieldString13 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_CopyFieldString13(u8* pData, u8* pStruct, char* pOut)
{
    int seqOff;
    if (pOut == (char*)(pStruct + 0xbdc))      seqOff = 0xf1c;
    else if (pOut == (char*)(pStruct + 0xc1c)) seqOff = 0xf20;
    else if (pOut == (char*)(pStruct + 0xc5c)) seqOff = 0xf24;
    else if (pOut == (char*)(pStruct + 0xc9c)) seqOff = 0xf28;
    else if (pOut == (char*)(pStruct + 0xcdc)) seqOff = 0xf2c;
    else if (pOut == (char*)(pStruct + 0xd1c)) seqOff = 0xf30;
    else if (pOut == (char*)(pStruct + 0xd5c)) seqOff = 0xf34;
    else if (pOut == (char*)(pStruct + 0xd9c)) seqOff = 0xf38;
    else if (pOut == (char*)(pStruct + 0xddc)) seqOff = 0xf3c;
    else if (pOut == (char*)(pStruct + 0xe1c)) seqOff = 0xf40;
    else if (pOut == (char*)(pStruct + 0xe5c)) seqOff = 0xf44;
    else if (pOut == (char*)(pStruct + 0xe9c)) seqOff = 0xf48;
    else if (pOut == (char*)(pStruct + 0xedc)) seqOff = 0xf4c;
    else                                       seqOff = 0xf1c;

    int* pSeq = (int*)(pStruct + seqOff);
    *pSeq = (*pSeq + 1) % 256;

    u8* pProp = *(u8**)(pData + 0x38);
    int maxLen = *(int*)(pProp + 0x18);
    if (maxLen > 0)
    {
        int i = 0;
        if (maxLen - 1 > 0)
        {
            do
            {
                char c = (*(const char**)(pData + 0x20))[i];
                pOut[i] = c;
                if (!c)
                    break;
                ++i;
            } while (i < *(int*)(*(u8**)(pData + 0x38) + 0x18) - 1);
        }
        pOut[*(int*)(*(u8**)(pData + 0x38) + 0x18) - 1] = '\0';
    }
}


// @decomp va=0x14087bd00 symbol=Client_CopyFieldString4 status=cleaned name=Client_CopyFieldString4 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_CopyFieldString4(u8* pData, u8* pStruct, char* pOut)
{
    if (pOut == (char*)(pStruct + 0xb30))
        *(int*)(pStruct + 0xbb0) = (*(int*)(pStruct + 0xbb0) + 1) % 256;
    else if (pOut == (char*)(pStruct + 0xb70))
        *(int*)(pStruct + 0xbb4) = (*(int*)(pStruct + 0xbb4) + 1) % 256;
    else if (pOut == (char*)(pStruct + 0xbb8))
        *(int*)(pStruct + 0xcb8) = (*(int*)(pStruct + 0xcb8) + 1) % 256;
    else if (pOut == (char*)(pStruct + 0xc38))
        *(int*)(pStruct + 0xcbc) = (*(int*)(pStruct + 0xcbc) + 1) % 256;

    u8* pProp = *(u8**)(pData + 0x38);
    int maxLen = *(int*)(pProp + 0x18);
    if (maxLen > 0)
    {
        int i = 0;
        if (maxLen - 1 > 0)
        {
            do
            {
                char c = (*(const char**)(pData + 0x20))[i];
                pOut[i] = c;
                if (!c)
                    break;
                ++i;
            } while (i < *(int*)(*(u8**)(pData + 0x38) + 0x18) - 1);
        }
        pOut[*(int*)(*(u8**)(pData + 0x38) + 0x18) - 1] = '\0';
    }
}



// @decomp va=0x1408dfdb0 symbol=Client_FindTableStringExact status=cleaned name=Client_FindTableStringExact subsys=client_entities
extern "C" DECOMP_NOINLINE int Client_FindTableStringExact(const char* pName)
{
    if (!pName[0])
        return -1;

    for (int i = 1; i < g_nTable50Count; ++i)
    {
        if (strcmp(pName, g_Table50[i].name) == 0)
            return i;
    }
    return -1;
}






// @decomp va=0x14091cf00 symbol=Heap_Adjust_U16Weighted status=cleaned name=Heap_Adjust_U16Weighted subsys=client_entities
extern "C" DECOMP_NOINLINE void Heap_Adjust_U16Weighted(u16* pFirst, ptrdiff_t holeIndex, ptrdiff_t bottom, u16* pVal)
{
    ptrdiff_t topIndex = holeIndex;
    ptrdiff_t idx = holeIndex;
    ptrdiff_t half = (bottom - 1) >> 1;

    while (idx < half)
    {
        idx = 2 * idx + 2;
        if (g_HeapState.weights[pFirst[idx]] < g_HeapState.weights[pFirst[idx - 1]])
            --idx;
        pFirst[holeIndex] = pFirst[idx];
        holeIndex = idx;
    }
    if (idx == half && (bottom & 1) == 0)
    {
        pFirst[holeIndex] = pFirst[bottom - 1];
        holeIndex = bottom - 1;
    }

    for (ptrdiff_t parent = (holeIndex - 1) >> 1; topIndex < holeIndex; holeIndex = parent, parent = (holeIndex - 1) >> 1)
    {
        if (g_HeapState.weights[pFirst[parent]] >= g_HeapState.weights[*pVal])
            break;
        pFirst[holeIndex] = pFirst[parent];
    }
    pFirst[holeIndex] = *pVal;
}

// ===========================================================================
// Client entity medium clean batch 1 (Wave 8)

// ---------------------------------------------------------------------------
// Source Engine client mod assembly, ConCommand, Squirrel & slot helpers
// ---------------------------------------------------------------------------

struct MED1_Shared
{
    u8    pad_00[0x4428];
    void* m_pErr;
    u8    pad_4430[8];
    s32   m_nError;
};

#pragma pack(push, 4)
struct MED1_SQObj
{
    u32 _type;
    union
    {
        struct
        {
            u32 _pad04;
            union
            {
                s32   _i;
                float _f;
                u64   _u64;
                void* _p;
            };
        };
    };
};
#pragma pack(pop)
static_assert(sizeof(MED1_SQObj) == 0x10, "MED1_SQObj must be 16 bytes");

struct MED1_SQVM
{
    u8           pad_00[0x54];
    s32          m_nTop;       // +0x54
    MED1_SQObj*  m_pArgs;      // +0x58
    MED1_Shared* m_pShared;    // +0x60
    u8           pad_68[0x10];
    s32          m_nStackBase; // +0x78
    u8           pad_7c[0x0c];
    MED1_SQObj*  m_pStack;     // +0x88
};

struct MED1_ConCmd
{
    u8          pad_00[0x04];
    s32         m_nArgc;        // +0x04
    u8          pad_08[0x408];
    const char* m_ppArgv[1];    // +0x410
};

struct MED1_ModItem
{
    u8 pad_00[0x18];
    u8 m_bA;
    u8 m_bB;
    u8 pad_1a[6];
};
static_assert(sizeof(MED1_ModItem) == 0x20, "MED1_ModItem");

struct MED1_SlotEntry
{
    u16 m_nId;
    u16 m_nNext;
    u8  pad_04[0x14];
    u8  m_obj[0x28];
};
static_assert(sizeof(MED1_SlotEntry) == 0x40, "MED1_SlotEntry");

struct MED1_Pool
{
    u8              pad_00[0x08];
    MED1_SlotEntry* m_pMem;     // +0x08
    u16             m_nCap;     // +0x10
    u8              pad_12[0x0e];
    u32             m_nCount;   // +0x20
    u16             m_nFree;    // +0x24
    u16             m_nHigh;    // +0x26
};

struct MED1_OutPair
{
    u64 a;
    u64 b;
};

extern u64 g_nMed1ModItemCount;
extern MED1_ModItem g_Med1ModItems[];
extern u8 g_Med1ModTypes[];
extern u32 g_Med1BitMask[];
extern u64 g_nMed1BitCount;
extern const char g_szMed1Empty[];

extern "C" void MED1_Msg(const char* fmt, ...);
extern "C" bool MED1_DispatchMod(u16* pItem);
extern "C" void MED1_RegRandom(u64 hash, void* fn);
extern "C" void MED1_RandomCb(void);
extern "C" s32  MED1_Atoi(const char* s);
extern "C" u16* MED1_FindSlot(MED1_Pool* pPool, u16 idx);
extern "C" void MED1_DestroySlotObj(u8* pObj);
extern "C" u32* MED1_NewUserData(MED1_SQVM* v, u32 size);
extern "C" void MED1_SetReleaseHook(MED1_SQVM* v, s32 unused, u64 tag);
extern "C" void MED1_ReleaseHookCb(void);
extern "C" s64  MED1_CountUtf16(void* pStr, s16* pTerm);
extern "C" void MED1_SQ_788D60(MED1_SQObj* opt, const char* a, const char* b);
extern "C" void MED1_SQ_786B70(MED1_SQObj* opt, const char* a);
extern "C" void MED1_SQ_7FACC0(s32 a, float b, u8 c);
extern "C" void MED1_SQThrow(void* err, MED1_SQVM* v);

static __forceinline s32 MED1_FinishVoid(MED1_SQVM* v)
{
    MED1_Shared* sh = v->m_pShared;
    if (!sh->m_nError)
        return 0;
    MED1_SQThrow(sh->m_pErr, v);
    return -1;
}


// @decomp va=0x1408b1980 symbol=MED1_8B1980 status=cleaned name=sub_1408b1980 subsys=client_entities
extern "C" DECOMP_NOINLINE void MED1_8B1980(u8* self)
{
    if (*(s32*)(self + 0x38) == 0)
    {
        u64 h = 0;
        const char* s = "SquirrelRandomInt";
        while (*s)
        {
            h = (h + (s64)*s) * 0x401;
            h ^= (h >> 6);
            ++s;
        }
        MED1_RegRandom(h, (void*)&MED1_RandomCb);
    }
    MED1_SQVM* v = *(MED1_SQVM**)(self + 8);
    *(void**)((u8*)v->m_pShared + 0x4390) = (void*)&MED1_RandomCb;
}







// @decomp va=0x1408492d0 symbol=MED1_8492D0 status=cleaned name=sub_1408492d0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 MED1_8492D0(MED1_SQVM* v)
{
    MED1_SQObj* args = v->m_pArgs;
    s32 rawB = args[3]._i;
    float f = (args[2]._type == 0x5000004u) ? args[2]._f : (float)args[2]._i;
    s32 i = (args[1]._type == 0x5000002u) ? args[1]._i : (s32)args[1]._f;
    MED1_SQ_7FACC0(i, f, rawB != 0);
    return MED1_FinishVoid(v);
}

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client prediction copy helpers & field describers
// ---------------------------------------------------------------------------

struct PredTypeDesc
{
    int fieldType;        // +0x00
    int pad_04;           // +0x04
    const char* fieldName;// +0x08
    int fieldOffset;      // +0x10
    int pad_14;           // +0x14
    int flags;            // +0x18
};

struct PredDataMap
{
    u8 pad_00[0x10];
    const char* dataClassName; // +0x10
};

struct PredCopyFnState
{
    u8 pad_00[0x30];
    void (__fastcall* m_pfnReport)(const char* pClassName, const char* pFieldName, const char* pTypeName, bool bWarn, bool bPrint, bool bError, const char* pMsg); // +0x30
};

struct CEntInfoPred
{
    void* m_pEntity;     // +0x00
    int m_SerialNumber;  // +0x08
    int m_pad0c;
    u8 pad_10[0x10];
}; // sizeof = 0x20

struct IModelInfoPred
{
    virtual void vfunc0() = 0;
    virtual const void* GetModel(int modelindex) = 0;          // +0x08
    virtual void vfunc2() = 0;
    virtual const char* GetModelName(const void* model) = 0;   // +0x18
};

struct PredListEntry
{
    u8 pad_00[0x08];
    const char* m_pszName; // +0x08
    u8 pad_10[0x70];
}; // sizeof = 0x80

struct PredListVec
{
    PredListEntry* m_pMemory; // +0x00
    u8 pad_08[0x10];
    int m_Size;               // +0x18
};

struct PredEntityBase
{
    virtual const char* GetDebugName(); // placeholder
};

extern CEntInfoPred g_EntListPred[];
extern IModelInfoPred* g_pModelInfoPred;
extern const char* g_pszPredFieldTypeNames[];
extern u8 g_PredGlobalClassName;

extern "C" void PredictionCopy_ReportError(void* self, void* pDataMap, void* pField, const char* fmt, ...);
extern "C" void PredictionCopy_ReportDiff(void* self, void* pDataMap, void* pField, int diffType, const char* fmt, ...);
extern "C" void Pred_StrCopy(const char* pSrc, char* pDst, int maxLen);
extern "C" void* COM_GetPrintMessageBuffer(void);
extern "C" int Pred_VsnprintfInternal(u64 options, char* buf, size_t bufCount, const char* fmt, void* locale, va_list ap);
extern "C" int Pred_StrCmp(const char* a, const char* b);
extern "C" void* Pred_GetEntityClassDesc(void* pEnt);
extern "C" const char* Pred_FormatEntityName(void* pClassNameField, void* pDefault);

static __forceinline void* ResolveEHandlePred(const u32* pHandle)
{
    u32 h = *pHandle;
    if (h == 0xFFFFFFFFu)
        return nullptr;
    CEntInfoPred* pInfo = &g_EntListPred[(u16)h];
    if (pInfo->m_SerialNumber != (int)(h >> 16))
        return nullptr;
    return pInfo->m_pEntity;
}

// @decomp va=0x1409076b0 symbol=Pred_SwapMemoryBuffers status=cleaned name=Pred_SwapMemoryBuffers subsys=client_entities
extern "C" DECOMP_NOINLINE void Pred_SwapMemoryBuffers(void* pA, void* pB, size_t nBytes)
{
    void* pTemp = _alloca(nBytes);
    memcpy(pTemp, pA, nBytes);
    memcpy(pA, pB, nBytes);
    memcpy(pB, pTemp, nBytes);
}

// @decomp va=0x140907ca0 symbol=CPredictionCopy_DescribeField_Int status=cleaned name=CPredictionCopy::DescribeField<int> subsys=client_entities
extern "C" DECOMP_NOINLINE void CPredictionCopy_DescribeField_Int(void* self, void* pDataMap, PredTypeDesc* pField, int diffType, const int* pOut, const int* pIn, int count)
{
    if (diffType == 0)
    {
        if (count > 1)
        {
            for (int i = 0; i < count; ++i)
            {
                if (pIn[i] != pOut[i])
                {
                    PredictionCopy_ReportError(self, pDataMap, pField,
                        "int array element %i differs (net %i pred %i) diff(%i)\n",
                        i, pIn[i], pOut[i], pOut[i] - pIn[i]);
                }
            }
        }
        else
        {
            PredictionCopy_ReportError(self, pDataMap, pField,
                "int differs (net %i pred %i) diff(%i)\n",
                *pIn, *pOut, *pOut - *pIn);
        }
    }

    if (pField->flags & 0x800)
    {
        const void* pModel = g_pModelInfoPred->GetModel(*pOut);
        if (pModel)
        {
            char szModelName[512];
            szModelName[0] = '\0';
            const char* pszName = g_pModelInfoPred->GetModelName(pModel);
            if (pszName)
            {
                Pred_StrCopy(pszName, szModelName, 512);
            }
            else
            {
                szModelName[0] = '\0';
            }
            PredictionCopy_ReportDiff(self, pDataMap, pField, diffType,
                "integer (%i->%s)\n", *pOut, szModelName);
            return;
        }
    }

    PredictionCopy_ReportDiff(self, pDataMap, pField, diffType,
        "integer (%i)\n", *pOut);
}

struct PredColor32
{
    u8 r, g, b, a;
};

struct PredVec3
{
    float x, y, z;
};

struct PredQuat
{
    float x, y, z, w;
};

struct PredEHandle
{
    u32 m_Index;
    __forceinline void* Get() const
    {
        if (m_Index == 0xFFFFFFFFu)
            return nullptr;
        CEntInfoPred* pInfo = &g_EntListPred[(u16)m_Index];
        if (pInfo->m_SerialNumber != (int)(m_Index >> 16))
            return nullptr;
        return pInfo->m_pEntity;
    }
    __forceinline int GetEntryIndex() const
    {
        return (m_Index != 0xFFFFFFFFu) ? (int)(u16)m_Index : 0xFFFF;
    }
    __forceinline void* GetFull() const
    {
        if (m_Index == 0xFFFFFFFFu)
            return nullptr;
        CEntInfoPred* pInfo = &g_EntListPred[GetEntryIndex()];
        if (pInfo->m_SerialNumber != (int)(m_Index >> 16))
            return nullptr;
        return pInfo->m_pEntity;
    }
};

// @decomp va=0x140907ff0 symbol=CPredictionCopy_DescribeField_Vector status=cleaned name=CPredictionCopy::DescribeField<Vector> subsys=client_entities
extern "C" DECOMP_NOINLINE void CPredictionCopy_DescribeField_Vector(void* self, void* pDataMap, void* pField, int diffType, const PredVec3* pOut, const PredVec3* pIn)
{
    if (diffType == 0)
    {
        PredVec3 delta;
        delta.x = pOut->x - pIn->x;
        delta.y = pOut->y - pIn->y;
        delta.z = pOut->z - pIn->z;
        PredictionCopy_ReportError(self, pDataMap, pField,
            "vec[] differs (1st diff) (net %f %f %f - pred %f %f %f) delta(%f %f %f)\n",
            (double)pIn->x, (double)pIn->y, (double)pIn->z,
            (double)pOut->x, (double)pOut->y, (double)pOut->z,
            (double)delta.x, (double)delta.y, (double)delta.z);
    }
    PredictionCopy_ReportDiff(self, pDataMap, pField, diffType,
        "vector (%f %f %f)\n",
        (double)pOut->x, (double)pOut->y, (double)pOut->z);
}

// ===========================================================================
// Client entity turbo batch 1 (Wave 8)

// ---------------------------------------------------------------------------
// Source Engine client entity, Squirrel, mod, and weapon helpers
// ---------------------------------------------------------------------------

struct T1_Shared { u8 pad[0x4428]; void* m_pErr; u8 pad2[8]; s32 m_nError; };
struct T1_SQObj { u32 type; u32 pad; u64 u; };
struct T1_VM { u8 pad[0x58]; T1_SQObj* m_pArgs; T1_Shared* m_pShared; u8 pad2[0x10]; s32 m_nStackBase; u8 pad3[0xc]; T1_SQObj* m_pStack; };
struct T1_EntInfo { u8* m_pEntity; s32 m_SerialNumber; s32 m_pad0c; u8 pad[0x10]; };
struct T1_VecNode { u8 pad[0x28]; u8* m_pData; u8 pad2[0x98]; s64 m_nCount; };
struct T1_Elem12 { s32 a; s32 b; u16 c; u16 d; };
struct T1_Tbl { T1_Elem12* m_pData; u8 pad[0x10]; s32 m_nCount; };

extern u32   g_nT1Mode_912;
extern u8*   g_pT1_8CEC;
extern void* g_pT1_781A;
extern u8    g_bT1_781B;
extern void* g_pT1_791;
extern u8    g_bT1_8D4;
extern u8    g_T1_8D4Obj[];
extern T1_EntInfo g_T1_EntList[];
extern u8    g_T1_8AE_End[];
extern u8    g_T1_8EA_Tbl[];
extern u32   g_nT1_782_Count;
extern u8    g_T1_782_Arr[];
extern void* g_pT1_782_VM;
extern T1_Tbl g_T1_803_Tbl;
extern u8    g_T1_803_Map[];
extern s32   g_nT1_803_Max;
extern void* g_pT1_8EB_Type;
extern void* g_pT1_7AC_Obj;
extern u8    g_T1_78D_Key[];
extern u8    g_T1_78D_Arr[];
extern void* g_pT1_787_Mgr;

extern "C" void T1_91A770(void* a, void* b);
extern "C" void T1_91B1D0(void* a, void* b);
extern "C" void T1_222240(void* a, const char* fmt, va_list ap);
extern "C" void T1_88A9C0(void* p);
extern "C" void T1_61E720(void* p);
extern "C" u8   T1_8B1740(void* p);
extern "C" void T1_Warning(const char* fmt, ...);
extern "C" void T1_78E990(u8 a, u8 b);
extern "C" void T1_8AE380(u8* self);
extern "C" void T1_8FE730(u8* vec);
extern "C" void T1_A4DE10(u8* self, const char* s);
extern "C" void T1_8B7B30(T1_VM* v, s32 a, s32 b);
extern "C" void T1_SQThrow(void* err, T1_VM* v);
extern "C" void* T1_86BC40(u8* self);
extern "C" void* T1_86BCA0(u8* self);
extern "C" void T1_7EFEA0(u8* col, void* a, void* b);
extern "C" void T1_B34440(u8* sh, u8* slot);
extern "C" void T1_117FCF0(void* ptr, s32 mode);
extern "C" void T1_84C870(u8* self);
extern "C" void T1_84C6E0(u8* parent, u8* child);
extern "C" s32  T1_C95E10(void* map, const char* key);
extern "C" s32  T1_842EA0(T1_Tbl* tbl);
extern "C" u16  T1_1B4CB0(void* map, const char* key, s32* pIdx);
extern "C" void T1_7D7E40(u8* p, s32 flag);
extern "C" void T1_7C0BE0(u8* p, s32 idx);
extern "C" void T1_ConMsg(const char* fmt, ...);

// @decomp va=0x140912a20 symbol=T1_912A20 status=cleaned name=sub_140912a20 subsys=client_entities
extern "C" DECOMP_NOINLINE void T1_912A20(void* unused, void* a, void* b)
{
    (void)unused;
    if (g_nT1Mode_912)
        T1_91A770(a, b);
    else
        T1_91B1D0(a, b);
}


// @decomp va=0x1407b4fa0 symbol=T1_7B4FA0 status=cleaned name=sub_1407b4fa0 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* T1_7B4FA0(u8* p)
{
    p += (-(s32)(size_t)p) & 7;
    **(u32**)(p + 8) = *(u32*)(p + 0x10);
    return p + 0x18;
}

// @decomp va=0x1408cecf0 symbol=T1_8CECF0 status=cleaned name=sub_1408cecf0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool T1_8CECF0(u32 bit)
{
    return (*(u32*)(g_pT1_8CEC + 0xa3c) & (1u << bit)) != 0;
}

// @decomp va=0x1408eb320 symbol=T1_8EB320 status=cleaned name=sub_1408eb320 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* T1_8EB320(u8* p, const char* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    T1_222240(p, fmt, ap);
    va_end(ap);
    return p + 9;
}

// @decomp va=0x14088abd0 symbol=T1_88ABD0 status=cleaned name=shared_vfunc_88abd0 subsys=client_entities
extern "C" DECOMP_NOINLINE void T1_88ABD0(u8* self)
{
    T1_88A9C0(self - 0x18);
    T1_61E720(self);
}

// @decomp va=0x140781a30 symbol=T1_781A30 status=cleaned name=sub_140781a30 subsys=client_entities
extern "C" DECOMP_NOINLINE void T1_781A30(void)
{
    g_bT1_781B = T1_8B1740(g_pT1_781A);
}

// @decomp va=0x1407915d0 symbol=T1_7915D0 status=cleaned name=sub_1407915d0 subsys=client_entities
extern "C" DECOMP_NOINLINE void T1_7915D0(s32 id)
{
    typedef bool (__fastcall* Fn)(void*, s32);
    if (!(*(Fn*)(*(u8**)g_pT1_791 + 0xdd8))(g_pT1_791, id))
        T1_Warning("Unable to execute this message");
}

// @decomp va=0x140936580 symbol=T1_936580 status=cleaned name=CHorizontalCommunityChatRoomList::vfunc_104 subsys=client_entities
extern "C" DECOMP_NOINLINE void T1_936580(u8* self)
{
    typedef void (__fastcall* Fn)(u8*);
    (*(Fn*)(*(u8**)self + 0x28))(self);
    self[0x35d] = 0;
    *(u64*)(self + 0x350) = 0xffffffffffffffffull;
    T1_78E990(8, 0);
}

// @decomp va=0x1408d4fc0 symbol=T1_8D4FC0 status=cleaned name=sub_1408d4fc0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool T1_8D4FC0(const void* key)
{
    u8* p = g_bT1_8D4 == 0 ? nullptr : g_T1_8D4Obj;
    typedef void* (__fastcall* Fn)(void*, const void*, s32);
    return (*(Fn*)(*(u8**)p + 0x20))(p, key, 0) != nullptr;
}

// @decomp va=0x1407b4f70 symbol=T1_7B4F70 status=cleaned name=sub_1407b4f70 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* T1_7B4F70(u8* p)
{
    p += (-(s32)(size_t)p) & 7;
    typedef void (__fastcall* Fn)(void*, void*);
    (*(Fn*)p)(*(void**)(p + 8), *(void**)(p + 0x10));
    return p + 0x18;
}




// @decomp va=0x140858e30 symbol=T1_858E30 status=cleaned name=sub_140858e30 subsys=client_entities
extern "C" DECOMP_NOINLINE void T1_858E30(u8* self)
{
    void* mn = T1_86BC40(self);
    void* mx = T1_86BCA0(self);
    T1_7EFEA0(self + 0x458, mn, mx);
}

// ===========================================================================
// Client entity turbo batch 4 (Wave 8) — zero-XMM integer/pointer helpers

// ---------------------------------------------------------------------------
// Shared structs & externs
// ---------------------------------------------------------------------------

struct T4_EntInfo
{
    u8* m_pEntity;
    s32 m_SerialNumber;
    s32 m_pad0c;
    u8* m_pPrev;
    u8* m_pNext;
};
static_assert(sizeof(T4_EntInfo) == 0x20, "T4_EntInfo");

struct T4_HandlePair
{
    u32 handle;
    s32 idx;
};

struct T4_LinkNode
{
    u8 pad0[0x30];
    s32 slot;
    u32 pad1;
};
static_assert(sizeof(T4_LinkNode) == 0x38, "T4_LinkNode");

struct T4_ChildList
{
    u32 pad0;
    T4_HandlePair items[16];
    s32 count;
};

struct T4_HashBucket
{
    void** data;
    u8 pad[0x10];
    s32 count;
    s32 pad2;
};
static_assert(sizeof(T4_HashBucket) == 0x20, "T4_HashBucket");

struct T4_PoolBucket
{
    u32 pad0[3];
    u32 head;
    u32 tail;
    u32 commit;
};

struct T4_MemSlot
{
    u8 pad[0x240];
};
static_assert(sizeof(T4_MemSlot) == 0x240, "T4_MemSlot");

struct T4_CmdArgs
{
    u32 pad;
    s32 argc;
    u8 pad2[0x408];
    const char* argv[1];
};

struct T4_ConVarPair
{
    u8* pRef;
    u8* pBase;
};

struct T4_EntityLink
{
    u8** ppObj;
    u8 pad[0x10];
    T4_EntityLink* next;
};

struct T4_TblEntry
{
    u8 pad[0x10];
    u8 type;
    u8 flags;
    u8 pad2[0x0e];
};
static_assert(sizeof(T4_TblEntry) == 0x20, "T4_TblEntry");

struct T4_SettingSlot
{
    u64 key;
    u64 pad;
    void** val;
    u64 pad2;
};
static_assert(sizeof(T4_SettingSlot) == 0x20, "T4_SettingSlot");

struct T4_GlobalState
{
    u8* pHead;
    u8* pTail;
    void* pExtra;
    u8 bActive;
    u8 pad[3];
    u32 evt1;
    u32 evt2;
    u8 pad2[0x10020];
    u8 slots[1];
};

extern T4_EntInfo g_T4_EntList[];
extern T4_LinkNode g_T4_Links[];
extern s32 g_nT4_87F_Count;
extern u32* g_pT4_87F_Arr;
extern void* g_pT4_87F_Ctx;
extern void* g_pT4_87F_VM;

extern u32 (*g_pT4_HashFn)(void*);
extern bool (*g_pT4_EqFn)(void*, void*);
extern u8 g_bT4_HashPow2;
extern s32 g_nT4_HashBuckets;
extern u32 g_nT4_HashMask;
extern T4_HashBucket* g_pT4_HashTbl;
extern const char g_szT4_Empty[];

extern u8 g_T4_PoolNodes[];
extern u8 g_T4_PoolBase[];
extern s32 g_nT4_PoolFreeHead;
extern u8 g_T4_PoolCS[];
extern "C" __declspec(dllimport) void T4_Lock(void*);
extern "C" __declspec(dllimport) void T4_Unlock(void*);

extern u8 g_T4_8E4_Src[];
extern s32 g_nT4_83B_CountA;
extern void** g_pT4_83B_ArrA;
extern s32 g_nT4_83B_CountB;
extern void** g_pT4_83B_ArrB;
extern u8 g_T4_83B_KeyA[];
extern u8 g_T4_83B_KeyB[];

extern u8 g_T4_911_Bits[];
extern void* g_pT4_911_Owner;

extern u8 g_T4_925_DefaultBase[];
extern u8 g_T4_925_DefaultRef[];
extern void* g_pT4_925_CVar;
extern u8 g_bT4_925_Flag;

extern u8 g_T4_8B2_Head[];
extern T4_TblEntry g_T4_8EA_Tbl[];
extern void* g_pT4_8EA_Mat;
extern void* g_pT4_8EA_Other;
extern void* g_pT4_87F_Loc;
extern void* g_pT4_787_Engine;
extern void* g_pT4_787_HUD;
extern void* g_pT4_787_Entity;
extern void* g_pT4_922_Svc;
extern void* g_pT4_786_AppA;
extern void* g_pT4_786_AppB;
extern void* g_pT4_786_Mgr;
extern void* g_pT4_924_State;
extern void* g_pT4_924_AppA;
extern void* g_pT4_924_AppB;
extern u8 g_T4_924_Name[];
extern char g_szT4_789_Buf[];
extern void* g_pT4_8CE_Mgr;
extern T4_SettingSlot g_T4_8B3_Table[];
extern const char* g_pT4_8B3_TypeStr;
extern T4_GlobalState g_T4_8AD_State;
extern "C" __declspec(dllimport) void T4_EnterCS(void*);
extern "C" __declspec(dllimport) void T4_LeaveCS(void*);

extern "C" void T4_88A9C0(u8* ent);
extern "C" void T4_88A1B0(u8* ent, T4_LinkNode* node, u32* pOutA, u32* pOutB, bool flag);
extern "C" void* T4_7D9330(u8* ent);
extern "C" void T4_1055BF0(void* vm, void* ctx, void* arg, s32 n);
extern "C" void* T4_8FF8F0(void* tbl, u32* pHash, u64 key);
extern "C" u32 T4_46CB70(u64 key);
extern "C" u32 T4_46CC50(u64 key);
extern "C" void* T4_119FA5C(void* p, s32 a, void* k1, void* k2, s32 b);
extern "C" s32 T4_11ADD80(const char* s);
extern "C" void T4_47CBE0(char* dst, s32 cap, const char* fmt, ...);
extern "C" void T4_11BD6D0(char* dst, const char* src, s64 cap);
extern "C" u64 T4_47BD30(void* ctx, const char* s);
extern "C" void T4_5B9410(const char* s);
extern "C" const char* T4_68DB80(void* ctx, s32 id);
extern "C" bool T4_7F77A0(void* ent, void* b, void* c, void* d);
extern "C" void T4_7A67D0(void* hud, void* ent, void* u0, void* u1, s32 pad, s32 a, s32 b, s32 c);
extern "C" void T4_7D91B0(u8* ent);
extern "C" void T4_220BF0(void* out, void* buf);
extern "C" void* T4_98E380(void* mgr, void* p);
extern "C" void T4_949A90(void);
extern "C" void T4_94AF70(void* p);
extern "C" void T4_Warning(const char* fmt, ...);
extern "C" u64 T4_FB3590(const char* s);
extern "C" u8* T4_FB3E00(void* schema, const char* name);
extern "C" const char* T4_8FEF80(void* val, u64 h);
extern "C" void T4_45BF20(u32 h, s32 a, s32 b);

static inline u8* T4_LookupEnt(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    T4_EntInfo* e = &g_T4_EntList[(u16)h];
    if (e->m_SerialNumber != (s32)(h >> 16))
        return nullptr;
    return e->m_pEntity;
}














// @decomp va=0x1408b2940 symbol=T4_8B2940 status=cleaned name=sub_1408b2940 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* T4_8B2940(void)
{
    typedef s32 (__fastcall* IdxFn)(void*, s32);
    typedef u8* (__fastcall* GetFn)(void*);
    s32 idx = (*(IdxFn*)(*(u8**)g_pT4_787_Engine + 0x130))(g_pT4_787_Engine, 0);
    if (idx <= 0)
        return nullptr;
    u8* slot = g_T4_EntList[idx].m_pEntity;
    if (slot)
    {
        u8* ent = (*(GetFn*)(*(u8**)slot + 0x30))(slot);
        if (ent)
        {
            if (!*(u64*)(ent + 0x80))
            {
                T4_7D91B0(ent);
                if (!*(u64*)(ent + 0x80))
                    return nullptr;
            }
            return ent;
        }
    }
    return nullptr;
}

// @decomp va=0x1409224b0 symbol=T4_9224B0 status=cleaned name=sub_1409224b0 subsys=client_entities
extern "C" DECOMP_NOINLINE void T4_9224B0(void* self, void* a, void* b, s32 c, void* d, void* out)
{
    typedef void* (__fastcall* GetFn)(void*);
    typedef void (__fastcall* FmtFn)(void*, void*, void*, void*, s32, void*, void*);
    char buf[0x180];
    void* p = (*(GetFn*)(*(u8**)self + 0x10))(self);
    (*(FmtFn*)(*(u8**)g_pT4_922_Svc + 0x40))(g_pT4_922_Svc, p, a, b, c, d, buf);
    T4_220BF0(out, buf);
}



// @decomp va=0x140924cc0 symbol=T4_924CC0 status=cleaned name=CGameUI::TransitionToMainMenuFromLoadingProgress subsys=client_entities
extern "C" DECOMP_NOINLINE void T4_924CC0(void)
{
    typedef void* (__fastcall* GetFn)(void*, s64);
    typedef void* (__fastcall* FindFn)(void*, void*, void*);
    T4_949A90();
    s64 id = *(s64*)((u8*)g_pT4_924_State + 0x318);
    if (id == -1)
        return;
    void* root = (*(GetFn*)(*(u8**)g_pT4_924_AppA + 0x98))(g_pT4_924_AppA, id);
    if (!root)
        return;
    void* panel = (*(FindFn*)(*(u8**)g_pT4_924_AppB + 0x270))(g_pT4_924_AppB, root, g_T4_924_Name);
    if (panel)
        T4_94AF70(panel);
}

// @decomp va=0x140789660 symbol=T4_789660 status=cleaned name=sub_140789660 subsys=client_entities
extern "C" DECOMP_NOINLINE const char* T4_789660(void)
{
    typedef const char* (__fastcall* StrFn)(void*);
    typedef s32 (__fastcall* IntFn)(void*);
    const char* name = (*(StrFn*)(*(u8**)g_pT4_787_Engine + 0xa48))(g_pT4_787_Engine);
    if ((*(IntFn*)(*(u8**)g_pT4_787_Engine + 0x5f0))(g_pT4_787_Engine))
    {
        T4_47CBE0(g_szT4_789_Buf, 0x40, "*mm* %s", name);
        return g_szT4_789_Buf;
    }
    return name;
}

// ===========================================================================
// Client entity turbo batch 5 (Wave 8)

// ---------------------------------------------------------------------------
// Shared structs & externs
// ---------------------------------------------------------------------------

struct T5_Shared { u8 pad[0x4428]; void* m_pErr; u8 pad2[8]; s32 m_nError; };
struct T5_SQObj { u32 type; u32 pad; union { s32 i; float f; u64 u; void* p; }; };
struct T5_VM
{
    u8 pad[0x58];
    T5_SQObj* m_pArgs;
    T5_Shared* m_pShared;
    u8 pad2[0x10];
    s32 m_nStackBase;
    u8 pad3[0xc];
    T5_SQObj* m_pStack;
};
struct T5_VarSlot
{
    u8 pad0[8];
    void* pObj;
    u8 pad1[0xc];
    s32 varIdx;
    u8 pad2[8];
};
static_assert(sizeof(T5_VarSlot) == 0x28, "T5_VarSlot");

struct T5_TreeNode
{
    u16 left;
    u16 right;
    u32 pad0;
    u64 key;
    void* val;
};
static_assert(sizeof(T5_TreeNode) == 0x18, "T5_TreeNode");

struct T5_BufSlot
{
    char text[0x100];
    s32 flags;
};
static_assert(sizeof(T5_BufSlot) == 0x104, "T5_BufSlot");

struct T5_BtnEntry
{
    s32 code;
    u8 pad[0x20];
};
static_assert(sizeof(T5_BtnEntry) == 0x24, "T5_BtnEntry");

struct T5_EntInfo
{
    u8* m_pEntity;
    s32 m_SerialNumber;
    s32 m_pad0c;
    u8 pad[0x10];
};
static_assert(sizeof(T5_EntInfo) == 0x20, "T5_EntInfo");

struct T5_Vec3 { float x, y, z; };

struct T5_Talker
{
    u8 pad0[8];
    s32 muted;
    char name[1];
};

extern T5_VarSlot g_T5_Vars[];
extern s32 (*g_pT5_FindVar)(void* ctx, const char* name, s32 a, u8 b);
extern u16 g_nT5_TreeRoot;
extern T5_TreeNode* g_pT5_TreeNodes;
extern bool (*g_pT5_TreeLess)(const void* a, const void* b);

extern s32 g_nT5_791_Mode;
extern void* g_pT5_791_Svc;
extern u8 g_T5_791_Cls[];
extern u8 g_T5_791_Iid[];
extern s32 g_nT5_791_Head;
extern s32 g_nT5_791_Tail;
extern s32 g_nT5_791_Extra;
extern T5_BufSlot g_T5_791_Ring[];

extern u32 g_nT5_MainThreadId;
extern void* g_T5_ThreadCtxA[];
extern void* g_T5_ThreadCtxB[];
extern void* g_pT5_VMMain;
extern void* g_pT5_VMOther;

extern void* g_pT5_Engine;
extern T5_BtnEntry g_T5_Buttons[];
extern const char g_szT5_Empty[];
extern void* g_pT5_ResMgr;
extern void* g_pT5_Alloc;

extern u8 g_bT5_7AF_Valid;
extern u32 g_nT5_7AF_Handle;
extern void* g_pT5_7AF_Mgr;

extern T5_EntInfo g_T5_EntList[];
extern void* g_pT5_TraceHelper;
extern void* g_pT5_MenuMgr;
extern s32 g_nT5_MenuCount;
extern void** g_pT5_MenuArr;
extern u8 g_T5_TalkerBuf[];
extern s64 g_nT5_TalkerTime;

extern void* g_pT5_CursorA;
extern void* g_pT5_CursorB;
extern void* g_pT5_InputA;
extern void* g_pT5_InputB;
extern void* g_pT5_PanelMgr;
extern u8 g_T5_GridMgr[];
extern s32 g_nT5_CursorDepth;

struct T5_Globals { u8 pad[0x10]; float curtime; };
extern T5_Globals* g_pT5Globals;
extern u32 g_nT5_Off_868;

extern "C" s32 T5_720A20(T5_VM* v, s32 idx);
extern "C" void T5_Warning(const char* fmt, ...);
extern "C" void T5_SQThrow(void* err, T5_VM* v);
extern "C" u16* T5_9015C0(T5_TreeNode* nodes, u16 idx);
extern "C" __declspec(dllimport) s32 T5_CoCreate(void* clsid, void* unk, u32 ctx, void* iid, void** out);
extern "C" void T5_91D210(const char* s);
extern "C" void T5_11BD6D0(char* dst, const char* src, s64 cap);
extern "C" __declspec(dllimport) u32 T5_GetCurrentThreadId(void);
extern "C" void T5_109AED0(void* v, void* obj, T5_SQObj* out);
extern "C" void T5_10833A0(void* v, const char* fmt, const char* exp, const char* got);
extern "C" void T5_1061A50(T5_VM* v, const char* s, s32 len);
extern "C" u16 T5_771020(const char* tag, const char* name);
extern "C" void T5_1061CD0(T5_VM* v, s32 b);
extern "C" void* T5_4744E0(void* kv, const char* key, bool create);
extern "C" const char* T5_474AE0(void* kv, const char* key, const char* def);
extern "C" void* T5_462930(void);
extern "C" void T5_Memset(void* p, s32 v, s64 n);
extern "C" void* T5_90CB20(void* p);
extern "C" u8* T5_7D8850(u8* ent);
extern "C" bool T5_8AE210(void* self, void* node, s32 flags);
extern "C" u8* T5_7861B0(void* obj);
extern "C" bool T5_92B0E0(void* mgr);
extern "C" void T5_7868B0(u8* menu);
extern "C" s64 T5_466C70(void);
extern "C" void T5_5A90B0(T5_VM* v, void* ent);
extern "C" bool T5_752AB0(void);
extern "C" void T5_4C98C0(void* self, void* p);
extern "C" s32 T5_11ADD80(const char* s);
extern "C" void T5_945050(void* self, s32 code);
extern "C" void* T5_472FB0(void* kv, const char* a, const char* b, s32 id);
extern "C" bool T5_86E850(u8* self, s32 idx);
extern "C" void T5_91E290(void* sub, s32 slot, s32 a, float f0, float f1, bool b, float f2);
extern "C" bool T5_869210(u8* self);
extern "C" void* T5_119FA5C(void* p, s32 a, void* k1, void* k2, s32 b);
extern "C" void T5_7D49D0(u8* self, T5_Vec3* out);
extern u8 g_T5_868_KeyA[];
extern u8 g_T5_868_KeyB[];





// @decomp va=0x1407ae4e0 symbol=T5_7AE4E0 status=cleaned name=sub_1407ae4e0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 T5_7AE4E0(T5_VM* v)
{
    T5_SQObj* arg = &v->m_pArgs[1];
    s32 btn = (arg->type == 0x5000002u) ? arg->i : (s32)arg->f;
    const char* s;
    if ((u32)btn <= 0x8au)
    {
        typedef const char* (__fastcall* Fn)(void*, s32, s32);
        s = (*(Fn*)(*(u8**)g_pT5_Engine + 0x600))(g_pT5_Engine, g_T5_Buttons[btn].code, 0);
    }
    else
    {
        T5_Warning("Invalid button ID: %d", btn);
        s = g_szT5_Empty;
    }
    T5_1061A50(v, s, -1);
    T5_Shared* sh = v->m_pShared;
    if (!sh->m_nError)
        return 1;
    T5_SQThrow(sh->m_pErr, v);
    return -1;
}



// @decomp va=0x14090caa0 symbol=T5_90CAA0 status=cleaned name=sub_14090caa0 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* T5_90CAA0(void)
{
    if (!g_pT5_Alloc)
        g_pT5_Alloc = T5_462930();
    typedef void* (__fastcall* Fn)(void*, s64);
    void* raw = (*(Fn*)(*(u8**)g_pT5_Alloc + 8))(g_pT5_Alloc, 0xb40);
    T5_Memset(raw, 0, 0xb40);
    u8* obj = raw ? (u8*)T5_90CB20(raw) : nullptr;
    return obj ? (obj + 0xa00) : nullptr;
}






// @decomp va=0x140923a40 symbol=T5_923A40 status=cleaned name=sub_140923a40 subsys=client_entities
extern "C" DECOMP_NOINLINE void T5_923A40(void)
{
    typedef bool (__fastcall* BoolFn)(void*);
    typedef void (__fastcall* VoidFn)(void*, s32, s32);
    if (T5_752AB0())
        return;
    if (T5_GetCurrentThreadId() != g_nT5_MainThreadId)
        return;
    if (!g_pT5_InputA)
        return;
    bool skip;
    if (g_pT5_InputB && (*(BoolFn*)(*(u8**)g_pT5_InputB + 0x5d8))(g_pT5_InputB))
    {
        skip = true;
    }
    else
    {
        skip = false;
        ++g_nT5_CursorDepth;
    }
    (*(VoidFn*)(*(u8**)g_pT5_InputA + 0x58))(g_pT5_InputA, -1, 0);
    if (!skip)
        --g_nT5_CursorDepth;
}


// @decomp va=0x14092f0c0 symbol=T5_92F0C0 status=cleaned name=GridButton::vfunc_110 subsys=client_entities
extern "C" DECOMP_NOINLINE void T5_92F0C0(u8* self, s32 code)
{
    typedef void* (__fastcall* GetFn)(void*, s32);
    typedef void (__fastcall* PostFn)(void*, void*);
    T5_945050(self, code);
    if (code == 0x6c)
    {
        void* kv = (*(GetFn*)(*(u8**)g_T5_GridMgr + 8))(g_T5_GridMgr, 0x50);
        void* msg = kv ? T5_472FB0(kv, "ItemClicked", "itemID", *(s32*)(self + 0x778)) : nullptr;
        (*(PostFn*)(*(u8**)self + 0x1c0))(self, msg);
    }
}


// @decomp va=0x1408690e0 symbol=T5_8690E0 status=cleaned name=sub_1408690e0 subsys=client_entities
extern "C" DECOMP_NOINLINE float T5_8690E0(u8* self)
{
    if (!T5_869210(self))
    {
        T5_Warning("Lunge_GetSmoothTime: Should only be called while lunging.\n");
        return 0.0f;
    }
    return *(float*)(self + 0x3b18);
}


// @decomp va=0x1408b0d90 symbol=T5_8B0D90 status=cleaned name=C_PlayerVehicle::vfunc_199 subsys=client_entities
extern "C" DECOMP_NOINLINE T5_Vec3* T5_8B0D90(u8* self, T5_Vec3* out)
{
    typedef T5_Vec3* (__fastcall* Fn)(void*);
    if (*(s32*)(self + 0x1328) == 2)
    {
        T5_Vec3 tmp = *(*(Fn*)(*(u8**)self + 0x40))(self);
        tmp.z += 13.0f;
        *out = tmp;
        return out;
    }
    T5_7D49D0(self, out);
    return out;
}

// ===========================================================================
// Client entity turbo batch 10 (Wave 8) — zero-XMM helpers

// ---------------------------------------------------------------------------
// Shared structs & externs
// ---------------------------------------------------------------------------

struct T10_SQObj { u32 type; u32 pad; union { s32 i; float f; u64 u; void* p; }; };
struct T10_Shared { u8 pad[0x4428]; void* m_pErr; u8 pad2[8]; s32 m_nError; };
struct T10_VM
{
    u8 pad[0x58];
    T10_SQObj* m_pArgs;
    T10_Shared* m_pShared;
    u8 pad2[0x10];
    s32 m_nStackBase;
    u8 pad3[0xc];
    T10_SQObj* m_pStack;
};

struct T10_BufSlot
{
    char text[0x100];
    s32 flags;
};
static_assert(sizeof(T10_BufSlot) == 0x104, "T10_BufSlot");

struct T10_Chunk
{
    T10_Chunk* next;
    u32 cap;
    u32 cur;
    u8 data[1];
};

struct T10_FieldDef
{
    T10_FieldDef* next;
    const char* name;
    const char* typeName;
    u8 pad[0x10];
};

struct T10_StructDef
{
    T10_StructDef* next;
    u8 pad[0x10];
    const char* name;
    T10_FieldDef* fields;
    s32 id;
    u32 pad2;
};

struct T10_UtlVec
{
    u8* m_pData;
    s64 m_nAllocated;
    s64 m_nGrowSize;
    s32 m_nCount;
    u32 pad;
};

struct T10_Item32 { u8 data[0x20]; };
struct T10_Item16 { u64 a; s32 b; u32 pad; };

struct T10_AllocVtbl { void* (*Alloc)(void*, s64); void* (*Alloc2)(void*, s64); void* (*Pad)(void*); void* (*Realloc)(void*, void*, s64); };
struct T10_Alloc { T10_AllocVtbl* vtbl; };

extern u8 g_T10_Lock_8F4[];
extern u32 g_T10_Bits_8F4[];
extern u8 g_T10_Lock_7AB[];
extern s32 g_nT10_7AE_Mode;
extern void* g_pT10_7AE_Svc;
extern u8 g_T10_7AE_Cls[];
extern u8 g_T10_7AE_Iid[];
extern s32 g_nT10_7AE_Head;
extern s32 g_nT10_7AE_Tail;
extern s32 g_nT10_7AE_Extra;
extern T10_BufSlot g_T10_7AE_Ring[];
extern void* g_T10_Topos[];
extern T10_Chunk* g_pT10_TopChunk;
extern T10_Alloc* g_pT10_TopoAlloc;
extern s32 g_nT10_TopoChunkSz;
extern T10_StructDef* g_T10_Structs[];
extern u32 g_nT10_MainThreadId;
extern void* g_T10_ThreadCtxA[];
extern void* g_T10_ThreadCtxB[];
extern void* g_pT10_VMMain;
extern void* g_pT10_VMOther;
extern T10_Alloc* g_pT10_Alloc;
extern void* g_pT10_TraceVtbl;
extern void* g_pT10_TraceHelper;
extern void* g_pT10_88A_Vtbl0;
extern void* g_pT10_88A_Vtbl1;
extern void* g_pT10_88A_Vtbl2;
extern void* g_pT10_88A_Vtbl3;
extern void* g_pT10_88A_Vtbl4;
extern void* g_pT10_88A_Owner;
extern void* g_pT10_Random;
extern void* g_pT10_853_Vtbl0;
extern void* g_pT10_853_Vtbl1;
extern void* g_pT10_853_Vtbl2;
extern void* g_pT10_853_Vtbl3;
extern void* g_pT10_853_Vtbl4;
extern T10_UtlVec g_T10_853_Vec;
extern T10_UtlVec g_T10_902_Vec;
extern T10_UtlVec g_T10_8FF_Vec;
extern void* g_pT10_7A0_Ctx;
extern u8 g_bT10_7A0_Active;
extern void* g_pT10_7A0_App;
extern void* g_pT10_7A0_Mgr;
extern void* g_pT10_7A0_VM;
extern void* g_pT10_8A0_Vtbl0;
extern void* g_pT10_8A0_Vtbl1;
extern void* g_pT10_8A0_Vtbl2;
extern void* g_pT10_8A0_Vtbl3;
extern void* g_pT10_8A0_Vtbl4;
extern void* g_pT10_8A0_Vtbl5;
extern void* g_pT10_8A0_Vtbl6;
extern void* g_pT10_Engine;
extern const char g_szT10_Empty[];

extern "C" __declspec(dllimport) void T10_EnterCS(void* cs);
extern "C" __declspec(dllimport) void T10_LeaveCS(void* cs);
extern "C" __declspec(dllimport) void T10_Lock(void* l);
extern "C" __declspec(dllimport) void T10_Unlock(void* l);
extern "C" __declspec(dllimport) s32 T10_CoCreate(void* c, void* u, u32 ctx, void* iid, void** out);
extern "C" __declspec(dllimport) u32 T10_GetCurrentThreadId(void);
extern "C" bool T10_8CACE0(T10_VM* v, s32 idx, u16* out);
extern "C" void T10_1061CD0(T10_VM* v, s32 b);
extern "C" void T10_SQThrow(void* err, T10_VM* v);
extern "C" u64 T10_FB3590(const char* s);
extern "C" bool T10_FB35F0(u64 h, const char* mod, void* out);
extern "C" void T10_Warning(const char* fmt, ...);
extern "C" const char* T10_465100(void);
extern "C" void T10_1061A50(T10_VM* v, const char* s, s32 len);
extern "C" void T10_91D210(const char* s);
extern "C" void T10_11BD6D0(char* dst, const char* src, s64 cap);
extern "C" u8* T10_720DC0(T10_VM* v, s32 idx);
extern "C" void T10_71C660(u8* p);
extern "C" void T10_7B4E80(void);
extern "C" s32 T10_1062F70(T10_VM* v, const char* name);
extern "C" void T10_464C60(const char* fmt, ...);
extern "C" s32 T10_10630C0(T10_VM* v, const char* name, const char* type, void* out);
extern "C" void T10_109AED0(T10_VM* v, void* obj, T10_SQObj* out);
extern "C" void T10_10833A0(T10_VM* v, const char* fmt, const char* exp, const char* got);
extern "C" s32 T10_8894E0(const char* name, const char* key, s32 a, s32 b, void* c);
extern "C" void T10_1E9C50(T10_UtlVec* v, s64 delta);
extern "C" T10_Alloc* T10_462930(void);
extern "C" u8* T10_7D8850(u8* ent);
extern "C" u8* T10_7DCA10(u8* ent);
extern "C" void T10_8FE730(void* vec);
extern "C" void T10_886A00(u8* self);
extern "C" const char* T10_222110(char* buf, const char* fmt, ...);
extern "C" void T10_10651E0(T10_VM* v, const char* msg);
extern "C" void T10_1061C70(T10_VM* v, s32 val);
extern "C" void T10_5EB5A0(u8* self);
extern "C" void* T10_98E380(void* mgr, void* panel);
extern "C" void T10_1055BF0(void* vm, void* ctx, T10_SQObj* args, s32 n);
extern "C" void T10_6161B0(u8* self);


// @decomp va=0x1408590b0 symbol=T10_8590B0 status=cleaned name=sub_1408590b0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool T10_8590B0(void* unused, const char* cls, const char* mod)
{
    (void)unused;
    if (!cls || !cls[0])
    {
        T10_Warning("Null string for className");
        return false;
    }
    if (!mod || !mod[0])
    {
        T10_Warning("Null string for modName");
        return false;
    }
    u64 h = T10_FB3590(cls);
    if (!h)
    {
        T10_Warning("Given classname '%s' is invalid", cls);
        return false;
    }
    u32 dummy;
    return T10_FB35F0(h, mod, &dummy);
}

// @decomp va=0x1407ab0b0 symbol=T10_7AB0B0 status=cleaned name=sub_1407ab0b0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 T10_7AB0B0(T10_VM* v)
{
    T10_Lock(g_T10_Lock_7AB);
    const char* s = T10_465100();
    T10_Unlock(g_T10_Lock_7AB);
    T10_1061A50(v, s, -1);
    T10_Shared* sh = v->m_pShared;
    if (!sh->m_nError)
        return 1;
    T10_SQThrow(sh->m_pErr, v);
    return -1;
}














static inline void* T10_GetCurVM(void)
{
    u32 tid = T10_GetCurrentThreadId();
    s32 idx = (tid != g_nT10_MainThreadId) ? 1 : 0;
    s32 slot = *(s32*)((u8*)g_T10_ThreadCtxA + idx * 4);
    void* ctx = nullptr;
    if (slot)
        ctx = g_T10_ThreadCtxB[(s64)idx * 0x200 + slot];
    if (!ctx)
        ctx = idx ? g_pT10_VMOther : g_pT10_VMMain;
    return ctx;
}

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client team, playlist, and gamemode query helpers
// ---------------------------------------------------------------------------

struct C_TeamStub
{
    u8 pad_000[0xa00];
    int m_iStat[4];       // +0xa00..+0xa0f
    u8 pad_a10[0x04];
    int m_iTeamNumber;    // +0xa14
    u8 pad_a18[0x20];
    char m_szTeamName[1]; // +0xa38
};

struct TeamOverrideEntry
{
    int stat[4];
    u8 pad[0x08];
};

extern C_TeamStub** g_pTeamList;
extern int g_nTeamCount;
extern u8 g_TeamOverrideFlags[];
extern TeamOverrideEntry g_TeamOverrideStats[];

class IEngineClientPlaylist
{
public:
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0;
    virtual void vf0e0() = 0; virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0; virtual void vf1f8() = 0;
    virtual void vf200() = 0; virtual void vf208() = 0;
    virtual int GetPlaylistCount() = 0;                                                       // +0x210
    virtual const char* GetPlaylistName(int idx) = 0;                                         // +0x218
    virtual const char* GetPlaylistVarString(const char* pPlaylist, const char* pVar) = 0;    // +0x220
    virtual const char* GetPlaylistVarOrUseValueOriginal(const char* pP, const char* pV) = 0; // +0x228
    virtual void vf230() = 0; virtual void vf238() = 0; virtual void vf240() = 0; virtual void vf248() = 0;
    virtual void vf250() = 0; virtual void vf258() = 0; virtual void vf260() = 0; virtual void vf268() = 0;
    virtual void vf270() = 0; virtual void vf278() = 0; virtual void vf280() = 0; virtual void vf288() = 0;
    virtual const char* GetGamemodeVar(const char* pGamemode, const char* pVar) = 0;          // +0x290
    virtual void vf298() = 0;
    virtual const char* GetCurrentPlaylistName() = 0;                                         // +0x2a0
    virtual void vf2a8() = 0;
    virtual const char* GetCurrentPlaylistVarString(const char* pVar) = 0;                    // +0x2b0
    virtual void vf2b8() = 0;
    virtual const char* GetCurrentPlaylistVarOrUseValue(const char* pVar) = 0;                // +0x2c0
    virtual void vf2c8() = 0; virtual void vf2d0() = 0; virtual void vf2d8() = 0; virtual void vf2e0() = 0;
    virtual u8 GetCurrentPlaylistGamemodesCount() = 0;                                        // +0x2e8
    virtual u8 GetPlaylistGamemodesCount(const char* pPlaylist) = 0;                          // +0x2f0
    virtual void vf2f8() = 0; virtual void vf300() = 0; virtual void vf308() = 0;
    virtual const char* GetCurrentPlaylistGamemodeByIndexVar(u8 idx, const char* pVar) = 0;   // +0x310
    virtual u8 GetCurrentPlaylistGamemodeByIndexMapsCount(u8 idx) = 0;                        // +0x318
    virtual u8 GetPlaylistGamemodeByIndexMapsCount(const char* pPlaylist, u8 idx) = 0;        // +0x320
    virtual void vf328() = 0; virtual void vf330() = 0;
    virtual u8 GetCurrentPlaylistMapsCount() = 0;                                             // +0x338
    virtual u8 GetPlaylistMapsCount(const char* pPlaylist) = 0;                               // +0x340
    virtual void vf348() = 0; virtual void vf350() = 0; virtual void vf358() = 0; virtual void vf360() = 0;
    virtual void vf368() = 0; virtual void vf370() = 0; virtual void vf378() = 0;
    virtual bool AreWeMatchmaking() = 0;                                                      // +0x380
    virtual void vf388() = 0; virtual void vf390() = 0; virtual void vf398() = 0; virtual void vf3a0() = 0;
    virtual void vf3a8() = 0; virtual void vf3b0() = 0; virtual void vf3b8() = 0; virtual void vf3c0() = 0;
    virtual void vf3c8() = 0; virtual void vf3d0() = 0; virtual void vf3d8() = 0; virtual void vf3e0() = 0;
    virtual void vf3e8() = 0; virtual void vf3f0() = 0; virtual void vf3f8() = 0; virtual void vf400() = 0;
    virtual void vf408() = 0; virtual void vf410() = 0; virtual void vf418() = 0; virtual void vf420() = 0;
    virtual void vf428() = 0; virtual void vf430() = 0; virtual void vf438() = 0; virtual void vf440() = 0;
    virtual void vf448() = 0; virtual void vf450() = 0; virtual void vf458() = 0; virtual void vf460() = 0;
    virtual void vf468() = 0; virtual void vf470() = 0; virtual void vf478() = 0; virtual void vf480() = 0;
    virtual void vf488() = 0; virtual void vf490() = 0; virtual void vf498() = 0; virtual void vf4a0() = 0;
    virtual void vf4a8() = 0; virtual void vf4b0() = 0; virtual void vf4b8() = 0; virtual void vf4c0() = 0;
    virtual void vf4c8() = 0; virtual void vf4d0() = 0; virtual void vf4d8() = 0; virtual void vf4e0() = 0;
    virtual void vf4e8() = 0; virtual void vf4f0() = 0; virtual void vf4f8() = 0; virtual void vf500() = 0;
    virtual void vf508() = 0; virtual void vf510() = 0; virtual void vf518() = 0; virtual void vf520() = 0;
    virtual void vf528() = 0; virtual void vf530() = 0; virtual void vf538() = 0; virtual void vf540() = 0;
    virtual void vf548() = 0; virtual void vf550() = 0; virtual void vf558() = 0; virtual void vf560() = 0;
    virtual void vf568() = 0; virtual void vf570() = 0; virtual void vf578() = 0; virtual void vf580() = 0;
    virtual void vf588() = 0; virtual void vf590() = 0; virtual void vf598() = 0; virtual void vf5a0() = 0;
    virtual void vf5a8() = 0; virtual void vf5b0() = 0; virtual void vf5b8() = 0; virtual void vf5c0() = 0;
    virtual void vf5c8() = 0; virtual void vf5d0() = 0; virtual void vf5d8() = 0; virtual void vf5e0() = 0;
    virtual void vf5e8() = 0; virtual void vf5f0() = 0; virtual void vf5f8() = 0; virtual void vf600() = 0;
    virtual void vf608() = 0; virtual void vf610() = 0; virtual void vf618() = 0; virtual void vf620() = 0;
    virtual bool IsConnectedOrPlaying() = 0;                                                  // +0x628
};

extern IEngineClientPlaylist* g_pEngineClientPlaylist;
extern "C" void Client_Warning(const char* fmt, ...);
extern "C" __declspec(dllimport) u32 __stdcall GetCurrentThreadId(void);
extern u32 g_dwServerThreadId;
extern int g_nVMContextIdx[2];
extern void* g_pVMContextSlots[2][512];
extern void* g_pClientVM;
extern void* g_pServerVM;
extern void* g_pActiveVM;

static __forceinline bool Client_IsPlaylistContextAvailable()
{
    if (g_pEngineClientPlaylist->IsConnectedOrPlaying())
        return true;
    int side = (GetCurrentThreadId() != g_dwServerThreadId) ? 1 : 0;
    void* pVM = nullptr;
    if (g_nVMContextIdx[side])
        pVM = g_pVMContextSlots[side][g_nVMContextIdx[side]];
    if (!pVM)
        pVM = !side ? g_pClientVM : g_pServerVM;
    return pVM != g_pActiveVM;
}

static inline C_TeamStub* GetTeamByIndex(int idx)
{
    for (int i = 0; i < g_nTeamCount; ++i)
    {
        if (g_pTeamList[i]->m_iTeamNumber == idx)
            return g_pTeamList[i];
    }
    return nullptr;
}

// @decomp va=0x14082b5e0 symbol=Client_GetTeamName status=cleaned name=Client_GetTeamName subsys=client_entities
extern "C" DECOMP_NOINLINE const char* Client_GetTeamName(int teamNum)
{
    if (teamNum < 0 || teamNum >= g_nTeamCount)
    {
        Client_Warning("Invalid team index: %d", teamNum);
        return nullptr;
    }
    return GetTeamByIndex(teamNum)->m_szTeamName;
}

// @decomp va=0x14082b660 symbol=Client_GetTeamStat0 status=cleaned name=Client_GetTeamStat0 subsys=client_entities
extern "C" DECOMP_NOINLINE int Client_GetTeamStat0(int teamNum)
{
    if (teamNum < 0 || teamNum >= g_nTeamCount)
    {
        Client_Warning("Invalid team index: %d", teamNum);
        return 0;
    }
    C_TeamStub* pTeam = GetTeamByIndex(teamNum);
    int idx = pTeam->m_iTeamNumber;
    if ((u32)idx <= 3u && g_TeamOverrideFlags[idx])
        return g_TeamOverrideStats[idx].stat[0];
    return pTeam->m_iStat[0];
}

// @decomp va=0x14082b700 symbol=Client_GetTeamStat1 status=cleaned name=Client_GetTeamStat1 subsys=client_entities
extern "C" DECOMP_NOINLINE int Client_GetTeamStat1(int teamNum)
{
    if (teamNum < 0 || teamNum >= g_nTeamCount)
    {
        Client_Warning("Invalid team index: %d", teamNum);
        return 0;
    }
    C_TeamStub* pTeam = GetTeamByIndex(teamNum);
    int idx = pTeam->m_iTeamNumber;
    if ((u32)idx <= 3u && g_TeamOverrideFlags[idx])
        return g_TeamOverrideStats[idx].stat[1];
    return pTeam->m_iStat[1];
}

// @decomp va=0x14082b7a0 symbol=Client_GetTeamStat2 status=cleaned name=Client_GetTeamStat2 subsys=client_entities
extern "C" DECOMP_NOINLINE int Client_GetTeamStat2(int teamNum)
{
    if (teamNum < 0 || teamNum >= g_nTeamCount)
    {
        Client_Warning("Invalid team index: %d", teamNum);
        return 0;
    }
    C_TeamStub* pTeam = GetTeamByIndex(teamNum);
    int idx = pTeam->m_iTeamNumber;
    if ((u32)idx <= 3u && g_TeamOverrideFlags[idx])
        return g_TeamOverrideStats[idx].stat[2];
    return pTeam->m_iStat[2];
}

// @decomp va=0x14082b840 symbol=Client_GetTeamStat3 status=cleaned name=Client_GetTeamStat3 subsys=client_entities
extern "C" DECOMP_NOINLINE int Client_GetTeamStat3(int teamNum)
{
    if (teamNum < 0 || teamNum >= g_nTeamCount)
    {
        Client_Warning("Invalid team index: %d", teamNum);
        return 0;
    }
    C_TeamStub* pTeam = GetTeamByIndex(teamNum);
    int idx = pTeam->m_iTeamNumber;
    if ((u32)idx <= 3u && g_TeamOverrideFlags[idx])
        return g_TeamOverrideStats[idx].stat[3];
    return pTeam->m_iStat[3];
}

// ===========================================================================
// Client entity vcall batch 1a (Wave 8)

// ---------------------------------------------------------------------------
// Source Engine client NetVar, RUI, entity, and pool helpers
// ---------------------------------------------------------------------------

struct VC1A_EntInfo
{
    u8* m_pEntity;      // +0x00
    s32 m_SerialNumber; // +0x08
    s32 m_pad0c;
    u8  pad_10[0x10];
};

struct VC1A_NvDesc
{
    u8  pad_00[0x0c];
    s32 m_nType;        // +0x0c
    s32 m_nOffset;      // +0x10
    u8  pad_14[0x24];
};
static_assert(sizeof(VC1A_NvDesc) == 0x38, "VC1A_NvDesc");

struct VC1A_NvVtbl
{
    u8   pad_00[0x748];
    bool (*GetBool)(void*, s32);        // +0x748
    u8   pad_750[0x18];
    u32* (*GetEntH)(void*, u32*, s32);  // +0x768
};

struct VC1A_NvEnt
{
    VC1A_NvVtbl* vtbl;
};

struct VC1A_Slot
{
    u16 m_nId;
    u16 m_nNext;
    u32 m_pad04;
    u8* m_pPtr;
    u64 m_pad10;
};
static_assert(sizeof(VC1A_Slot) == 0x18, "VC1A_Slot");

struct VC1A_Pool
{
    u8         pad_00[0x08];
    VC1A_Slot* m_pMem;   // +0x08
    u8         pad_10[0x12];
    u16        m_nCount; // +0x22
    u16        m_nFree;  // +0x24
};

struct VC1A_AllocVtbl
{
    u8   pad_00[0x28];
    void (*Free)(void*, void*); // +0x28
};

struct VC1A_Alloc
{
    VC1A_AllocVtbl* vtbl;
};

struct VC1A_RuiQuery
{
    void* p0;
    u64   p8;
};

struct VC1A_RuiSlot
{
    void* m_pRui;
    u8    pad_08[0x20];
};
static_assert(sizeof(VC1A_RuiSlot) == 0x28, "VC1A_RuiSlot");

struct VC1A_EntListObj
{
    void* vtbl;
    u8    pad_08[0x200000];
    u8*   m_pActiveHead; // +0x200008
    u8    pad_200010[0x18];
    u8    m_sub[0x80028];
    u64   m_nVal;        // +0x280050
};

struct VC1A_VecElem904
{
    u8  pad_00[0x20];
    u8* m_pEnt;
};
static_assert(sizeof(VC1A_VecElem904) == 0x28, "VC1A_VecElem904");

struct VC1A_Vec904
{
    VC1A_VecElem904* m_pData; // +0x00 (+0x10 in host)
    u8               pad_08[0x10];
    s32              m_nCount; // +0x18 (+0x28 in host)
};

struct VC1A_Host904
{
    u8          pad_00[0x08];
    u8*         m_pOwner; // +0x08
    VC1A_Vec904 m_vec;    // +0x10
};

struct VC1A_PairNode
{
    u8* m_pEnt;
    s32 m_nVal;
};

extern VC1A_EntInfo g_vc1aEntList[];
extern VC1A_NvDesc  g_vc1aNvDescs[];
extern VC1A_NvEnt*  g_pVc1aGlobalNv;
extern VC1A_Alloc*  g_pVc1aAlloc;
extern void*        g_vc1aRuiKeys[];
extern VC1A_RuiSlot g_vc1aRuiSlots[];
extern void* (*g_pfnVc1aFindVar)(VC1A_RuiQuery*, const char*, s32, u8);
extern void*        g_pVc1aEntListVtbl;
extern void*        g_pVc1aModUi;
extern void*        g_pVc1aInputCfg;
extern u8*          g_pVc1aMenuState;
extern u8*          g_pVc1aFileSys;
extern u8*          g_pVc1aMgr;
extern const char   g_szVc1aNotEnt[];
extern const char   g_szVc1aNotBool[];

extern "C" s32   VC1A_FindNetVar(const char* name, bool* outLocal);
extern "C" bool  VC1A_FindNetVarSimple(const char* name, s32* outIdx);
extern "C" void  VC1A_Warning(const char* fmt, ...);
extern "C" bool  VC1A_RuiValid(void* r);
extern "C" void  VC1A_RuiSetStr(void* slot, const char* s);
extern "C" VC1A_Alloc* VC1A_CreateAlloc(void);
extern "C" void  VC1A_UnlinkSlot(VC1A_Pool* p, u16 idx);
extern "C" void  VC1A_Call_93DAB0(void* p);
extern "C" s32   VC1A_Call_229970(s32 a, s32 b);
extern "C" void  VC1A_Call_4A7CF0(void* self, u16 key);
extern "C" void  VC1A_RemoveVecAt(VC1A_Vec904* v, s32 idx);
extern "C" void  VC1A_EntListRemove(VC1A_EntListObj* self, s64 idx);
extern "C" void  __declspec(dllimport) VC1A_FreeEntListSub(void* sub);
extern "C" void  VC1A_Call_869FC0(u8* self);
extern "C" void  VC1A_Call_898F30(u8* sub);
extern "C" void  VC1A_Call_5C8440(u8* self, u16 idx, s32 zero);
extern "C" void* VC1A_Call_A13FF0(u8* pEnt);
extern "C" const char* VC1A_Call_8E3230(void* a, const char* b);

static __forceinline u8* VC1A_Resolve(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    VC1A_EntInfo* e = &g_vc1aEntList[(u16)h];
    if (e->m_SerialNumber != (s32)(h >> 16))
        return nullptr;
    return e->m_pEntity;
}










// @decomp va=0x1407a1ff0 symbol=VC1A_7A1FF0 status=cleaned name=sub_1407a1ff0 subsys=client_entities
extern "C" DECOMP_NOINLINE void VC1A_7A1FF0(VC1A_Pool* pPool, u16 idx)
{
    if (!g_pVc1aAlloc)
        g_pVc1aAlloc = VC1A_CreateAlloc();
    g_pVc1aAlloc->vtbl->Free(g_pVc1aAlloc, pPool->m_pMem[idx].m_pPtr);
    if (idx != 0xffffu)
    {
        VC1A_UnlinkSlot(pPool, idx);
        pPool->m_pMem[idx].m_nId = idx;
        pPool->m_pMem[idx].m_nNext = pPool->m_nFree;
        pPool->m_nCount -= 1;
        pPool->m_nFree = idx;
    }
}


// @decomp va=0x140904d00 symbol=VC1A_904D00 status=cleaned name=sub_140904d00 subsys=client_entities
extern "C" DECOMP_NOINLINE void VC1A_904D00(VC1A_Host904* self, u8* target)
{
    s32 count = self->m_vec.m_nCount;
    for (s32 i = 0; i < count; ++i)
    {
        if (self->m_vec.m_pData[i].m_pEnt == target)
        {
            if (i != -1)
            {
                if (self->m_pOwner)
                {
                    typedef void (__fastcall* Fn)(u8*);
                    (*(Fn*)(*(u8**)self->m_pOwner + 0x350))(self->m_pOwner);
                }
                self->m_vec.m_pData[i].m_pEnt = nullptr;
                VC1A_RemoveVecAt(&self->m_vec, i);
            }
            return;
        }
    }
}

// ===========================================================================
// Client entity vcall batch 1b (Wave 8)

// ---------------------------------------------------------------------------
// Source Engine client menu, console, Squirrel, trace & UI helpers
// ---------------------------------------------------------------------------

struct VC1B_Shared
{
    u8    pad_00[0x4428];
    void* m_pErr;
    u8    pad_4430[8];
    s32   m_nError;
};

struct VC1B_VM
{
    u8           pad_00[0x60];
    VC1B_Shared* m_pShared;
};

struct VC1B_AllocVtbl
{
    u8    pad_00[0x08];
    void* (*Alloc)(void*, s64);
};

struct VC1B_Alloc
{
    VC1B_AllocVtbl* vtbl;
};

struct VC1B_ConVar
{
    u8  pad_00[0x6c];
    s32 m_nValue;
};

struct VC1B_BtnKey
{
    u16 a;
    u16 b;
    u16 c;
};

extern VC1B_Alloc* g_pVc1bAlloc;
extern void*       g_pVc1bEngine;
extern void*       g_pVc1bEngine2;
extern void*       g_pVc1bEngineTrace;
extern void*       g_pVc1bMenuType;
extern void*       g_pVc1bCvarA;
extern void*       g_pVc1bPanelMgr;
extern void*       g_pVc1bFileSys;
extern VC1B_ConVar* g_pVc1bTraceCvar;
extern s32         g_nVc1bWidth;
extern s32         g_nVc1bHeight;
extern u8          g_bVc1bFlagA;
extern u8          g_bVc1bFlagB;
extern void*       g_pVc1bTraceFilterVtbl;
extern void*       g_pVc1bRuiMgr;

extern "C" void  VC1B_Warning(const char* fmt, ...);
extern "C" void* VC1B_GetPanel(void* obj);
extern "C" void  VC1B_CloseMenu(void* panel);
extern "C" s32   VC1B_Snprintf(char* buf, s32 len, const char* fmt, ...);
extern "C" void  VC1B_PrecacheLevel(const char* path, const char* map, s32 zero);
extern "C" bool  VC1B_CanExec(const char* file);
extern "C" void  VC1B_Call_8DF6F0(void* p, void* a, void* b, void* c);
extern "C" void  VC1B_Call_487110(void* p, s32 zero);
extern "C" void  VC1B_Call_4A6F70(void* p);
extern "C" void  VC1B_Call_92B380(void* mgr, s32 a, s32 b);
extern "C" VC1B_Alloc* VC1B_CreateAlloc(void);
extern "C" void  VC1B_InitRuiBtn(void* p, s32 a, s32 b, const char* name);
extern "C" void  VC1B_RayInit(void* ray, const void* a, const void* b);
extern "C" void  VC1B_PostTrace(void* tr, const void* end);
extern "C" u16   VC1B_Call_8E3230(void* a, const char* b);
extern "C" void  VC1B_Call_8AEEC0(void* self, void* a, void* b, s32 c, void* d, s32 e, void* f);
extern "C" void  VC1B_SQThrow(void* err, VC1B_VM* v);

// @decomp va=0x140789010 symbol=VC1B_789010 status=cleaned name=sub_140789010 subsys=client_entities
extern "C" DECOMP_NOINLINE void VC1B_789010(void* obj)
{
    if (!VC1B_GetPanel(obj))
        return;
    s32 w = g_nVc1bWidth;
    if (w < 0)
        return;
    s32 h = g_nVc1bHeight;
    if (h < 0)
        return;
    char cmd[256];
    VC1B_Snprintf(cmd, 0x100, "mat_setvideomode %d %d %d %d; mat_savechanges\n", h, w, g_bVc1bFlagB != 0, g_bVc1bFlagA != 0);
    typedef void (__fastcall* Fn)(void*, const char*);
    (*(Fn*)(*(u8**)g_pVc1bEngine + 0xb8))(g_pVc1bEngine, cmd);
}





// @decomp va=0x1407ac6e0 symbol=VC1B_7AC6E0 status=cleaned name=sub_1407ac6e0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 VC1B_7AC6E0(VC1B_VM* v)
{
    typedef void* (__fastcall* Fn)(void*);
    void* p = (*(Fn*)(*(u8**)g_pVc1bCvarA + 0x58))(g_pVc1bCvarA);
    VC1B_Call_487110(p, 0);
    VC1B_Shared* sh = v->m_pShared;
    if (!sh->m_nError)
        return 0;
    VC1B_SQThrow(sh->m_pErr, v);
    return -1;
}

// @decomp va=0x1409284b0 symbol=VC1B_9284B0 status=cleaned name=shared_vfunc_9284b0 subsys=client_entities
extern "C" DECOMP_NOINLINE void VC1B_9284B0(u8* self)
{
    typedef void (__fastcall* Fn)(u8*);
    (*(Fn*)(*(u8**)self + 0x9b8))(self);
    s32 a = *(s32*)(self + 0x41c);
    s32 b = *(s32*)(self + 0x418);
    VC1B_Call_4A6F70(self);
    VC1B_Call_92B380(g_pVc1bPanelMgr, a, b);
}


// @decomp va=0x140788cd0 symbol=VC1B_788CD0 status=cleaned name=sub_140788cd0 subsys=client_entities
extern "C" DECOMP_NOINLINE void VC1B_788CD0(const char* name)
{
    if (!VC1B_CanExec(name))
        return;
    char cmd[128];
    VC1B_Snprintf(cmd, 0x80, "exec %s", name);
    typedef void (__fastcall* Fn)(void*, const char*);
    (*(Fn*)(*(u8**)g_pVc1bEngine + 0xb8))(g_pVc1bEngine, cmd);
}



// @decomp va=0x1408e5020 symbol=VC1B_8E5020 status=cleaned name=sub_1408e5020 subsys=client_entities
extern "C" DECOMP_NOINLINE void VC1B_8E5020(u8* self, void* ctx, u16 id, const char* name, VC1B_BtnKey* out)
{
    out->a = id;
    out->b = 1;
    if (self[0x11] & 2)
    {
        char buf[0x400];
        typedef bool (__fastcall* Fn)(void*, const char*, s32, s32, char*, s32, void*);
        bool ok = (*(Fn*)(*(u8**)g_pVc1bFileSys + 0xa18))(g_pVc1bFileSys, name, 0, 0, buf, 0x400, nullptr);
        name = ok ? buf : name;
    }
    out->c = VC1B_Call_8E3230(ctx, name);
}

// ===========================================================================
// Client entity vcall/helper batch 2 (Wave 8 vc_big2)


struct VCB2_EntEntry {
    u8* m_pEnt;
    s32 m_nSerial;
    u8 _pad[0x14];
};

struct VCB2_AllocVtbl {
    u8 _pad[8];
    void* (*Alloc)(void*, s64);
};

struct VCB2_Alloc {
    VCB2_AllocVtbl* vtbl;
};

struct VCB2_Shared {
    u8 _pad0[0x4428];
    void* m_pErr;
    u8 _pad1[8];
    s32 m_nError;
};

struct VCB2_Arg {
    s32 m_nType;
    union {
        struct { s32 m_pad4; s32 m_i; };
        struct { s32 m_pad4f; float m_f; };
        struct { u32 _p0[3]; u32 m_u28; u32 _p1[3]; void* m_p38; };
    };
};

struct VCB2_VM {
    u8 _pad0[0x58];
    u8* m_pArgs;
    VCB2_Shared* m_pShared;
};

struct VCB2_MenuVtbl {
    u8 _pad[0x170];
    void* (*GetType)(void*);
};

struct VCB2_Menu {
    VCB2_MenuVtbl* vtbl;
};

struct VCB2_Node {
    u8* m_pKey;
    VCB2_Node* m_pPrev;
    VCB2_Node* m_pNext;
    VCB2_Node* m_pOther;
};

struct VCB2_MgrVtbl {
    u8 _pad[8];
    VCB2_Node* (*GetHead)(void*, u8*);
};

struct VCB2_Mgr {
    VCB2_MgrVtbl* vtbl;
};

struct VCB2_InputVtbl {
    u8 _pad[0x600];
    const char* (*GetBtnName)(void*, s32, s32);
};

struct VCB2_Input {
    VCB2_InputVtbl* vtbl;
};

struct VCB2_NvVtbl {
    u8 _pad[0x748];
    bool (*GetBool)(void*, s32);
    u8 _pad2[0x18];
    u32* (*GetEntH)(void*, u32*, s32);
};

struct VCB2_NvEnt {
    VCB2_NvVtbl* vtbl;
};

struct VCB2_NvDesc {
    u8 _pad0[0x0c];
    s32 m_nType;
    s32 m_nOffset;
    u8 _pad1[0x24];
};

struct VCB2_WepSysVtbl {
    u8 _pad[0x48];
    u32 (*FindWep)(void*, const char*);
};

struct VCB2_WepSys {
    VCB2_WepSysVtbl* vtbl;
};

struct VCB2_StrSlot {
    u8* m_pData;
    s64 m_nCap;
    u64 _pad;
    s64 m_nLen;
};

struct VCB2_FilterVec {
    u8** m_pData;
    s64 m_nAlloc;
    s64 m_nGrow;
    s64 m_nInit;
    u8 _pad[0x80];
    s64 m_nCount;
};

struct VCB2_CheckVtbl {
    u8 _pad[0xc28];
    bool (*Check)(void*, u64);
};

struct VCB2_CheckMgr {
    VCB2_CheckVtbl* vtbl;
};

struct VCB2_ConVar {
    u8 _pad[0x6c];
    s32 m_nValue;
};

struct VCB2_RuiFind {
    void* p0;
    u64 p8;
};

extern "C" {
extern VCB2_EntEntry g_vcb2EntList[];   // 0x141f33f58
extern VCB2_Alloc* g_vcb2Alloc;         // 0x14d40b538
extern void* g_vcb2Singleton1;          // 0x14d4dcfe0
extern u8 g_vcb2Sing1Dead;              // 0x14d4dcfce
extern void* g_vcb2Sing1Vtbl;           // 0x141486650
extern void* g_vcb2Sing1DefFn;          // 0x1402194d0
extern void* g_vcb2Singleton2;          // 0x14d4d9710
extern void* g_vcb2Sing2Inst;           // 0x14d4d9708
extern void* g_vcb2Sing2Vtbl;           // 0x141479a20
extern void* g_vcb2Sing2Cb1;            // 0x14090c2a0
extern void* g_vcb2Sing2Cb2;            // 0x14090c2c0
extern const char s_vcb2VoiceMask[];    // 0x141479610
extern const char s_vcb2ReqState[];     // 0x141479930
extern const char s_vcb2NotMenu[];      // 0x14141b0c0
extern const char s_vcb2EmptyWep[];     // 0x14145c9f0
extern const char s_vcb2BadWep[];       // 0x14145cb10
extern const char s_vcb2BadBtn[];       // 0x1414195e8
extern const char s_vcb2Empty[];        // 0x141324120
extern const char s_vcb2NotBool[];      // 0x14145d6e0
extern const char s_vcb2NotEnt[];       // 0x14145d590
extern const char s_vcb2NoVar[];        // 0x1414094a8
extern void* g_vcb2MenuType;            // 0x14d4dcfe8
extern s32 g_vcb2MenuCnt;               // 0x16453b148
extern VCB2_Menu** g_vcb2MenuArr;       // 0x16453b130
extern u16 g_vcb2DefWepIdx;             // 0x14286b4d8
extern VCB2_WepSys* g_vcb2WepSys;       // 0x14d415010
extern VCB2_Mgr* g_vcb2Mgr;             // 0x142322cf0
extern u8 g_vcb2ListFlag;               // 0x141720778
extern VCB2_Input* g_vcb2Input;         // 0x14d415040
extern s32 g_vcb2BtnCodes[];            // 0x141720780
extern VCB2_NvDesc g_vcb2NvDescs[];     // 0x1685a01a0
extern u8 g_vcb2RuiSlots[];             // 0x1646e4680
extern s32 (*g_vcb2FindVar)(VCB2_RuiFind*, const char*, s32, u8); // 0x14d4109f8
extern VCB2_ConVar* g_vcb2Cvar78D;      // 0x142333ce8
extern VCB2_CheckMgr* g_vcb2CheckMgr;   // 0x14d415040

VCB2_Alloc* VCB2_CreateAlloc(void);                             // 0x140462930
void VCB2_RegCmd(const char* name, void* cb);                   // 0x1408aca20
VCB2_Menu* VCB2_GetPanel(void* obj);                            // 0x1407861b0
void VCB2_Warning(const char* fmt, ...);                        // 0x1408ddb70
bool VCB2_MenuActive(void* type);                               // 0x14092b0e0
void VCB2_MenuPush(VCB2_Menu*** arr, VCB2_Menu** p);            // 0x1401e97e0
void VCB2_MenuClose(VCB2_Menu* m);                              // 0x140786720
u16* VCB2_LookupWep(const char* name);                          // 0x1408e3b70
void VCB2_Unlink(u8* ent);                                      // 0x14084c690
void VCB2_ClearList(u8* ent, s32 flag);                         // 0x14084c500
void VCB2_PushStr(VCB2_VM* v, const char* s, s32 len);          // 0x141061a50
void VCB2_Throw(void* err, VCB2_VM* v);                         // 0x141055b50
void VCB2_FreeBuf(void* p, s64 cap);                            // 0x1401c8320
void VCB2_GrowVec(VCB2_FilterVec* v, s64 add);                  // 0x1406b65d0
s32  VCB2_GetRuiHandle(VCB2_VM* v, s32 idx);                    // 0x140720a20
u64  VCB2_GetMatchKey(void);                                    // 0x14047c4b0
bool VCB2_GetMatchInfo(u64 key, u8* out);                       // 0x14034c100
u32  VCB2_GetTickCount(void);                                   // 0x140466c70
void* VCB2_GetNvTable(u8* self, const char* name);              // 0x1407bee60
s32  VCB2_FindNvInTable(const char* name, void* tbl, s32 a, s32 b, u64 c); // 0x1408894e0
s32  VCB2_FindNetVar(const char* name, bool* outLocal);         // 0x14086e990







// @decomp va=0x1407ae430 symbol=VCB2_7AE430 status=cleaned name=sub_1407ae430 subsys=client_entities
s32 VCB2_7AE430(VCB2_VM* v) {
    u8* a = v->m_pArgs;
    u32 id = (*(s32*)(a + 0x10) == 0x5000002) ? *(u32*)(a + 0x18) : (u32)(s32)*(float*)(a + 0x18);
    const char* name;
    if (id <= 0x8a) {
        name = g_vcb2Input->vtbl->GetBtnName(g_vcb2Input, g_vcb2BtnCodes[(s64)(s32)id * 9], 1);
    } else {
        VCB2_Warning(s_vcb2BadBtn, id);
        name = s_vcb2Empty;
    }
    VCB2_PushStr(v, name, -1);
    if (!v->m_pShared->m_nError)
        return 1;
    VCB2_Throw(v->m_pShared->m_pErr, v);
    return -1;
}




}

// ===========================================================================
// Client entity helpers (Wave 9 near-exact refinements)


struct NM_VecElem
{
    u8 _pad[0x20];
    u8* m_pEnt;
};

struct NM_Vec
{
    NM_VecElem* m_pData;
    u8 _pad[0x10];
    s32 m_nCount;
};

struct NM_Host
{
    u8 _pad[0x10];
    NM_Vec m_vec;
};

struct NM_EntEntry
{
    void* m_pEnt;
    s32 m_nSerial;
    u8 _pad[0x14];
};

struct NM_Vector
{
    float x, y, z;
};

struct NM_LightParams
{
    float m_vecPos[3];
    float m_flRadius;
    float m_flOne;
    float m_flBias;
    u8 m_bUseRadius;
    u8 m_bFlag1;
    u8 m_bFlag2;
    u8 m_bFlag3;
};

struct NM_AllocObj
{
    void* m_pVtbl;
    void* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;
    s32 m_nCount;
};

struct NM_DualAllocObj
{
    void* m_pVtbl;
    u8 _pad0[0x10];
    NM_AllocObj m_a; // +0x18 (offset differs, inline buffer)
};

struct NM_DualObj
{
    void* m_pVtbl;
    u8 _pad0[0x10];
    void* m_pMem0;
    s64 m_nAlloc0;
    s64 m_nGrow0;
    u8 _pad1[0x18];
    void* m_pMem1;
    s64 m_nAlloc1;
    s64 m_nGrow1;
};

struct NM_IMemAlloc
{
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0; // +0x28
};

struct NM_EntLink
{
    void* m_pEnt;        // +0x00
    s32 m_nSerial;       // +0x08
    s32 m_pad0c;         // +0x0c
    NM_EntLink* m_pPrev; // +0x10
    NM_EntLink* m_pNext; // +0x18
};

struct NM_EntList
{
    void* m_pVtbl;                  // +0x00
    NM_EntLink m_entries[0x10000];  // +0x08 (size 0x200000)
    NM_EntLink* m_pActiveHead;      // +0x200008
    NM_EntLink* m_pActiveTail;      // +0x200010
    NM_EntLink* m_pFreeHead;        // +0x200018
    NM_EntLink* m_pFreeTail;        // +0x200020
};

struct NM_SQObj
{
    u8 _pad0[0x10];
    u32 m_nType;
};

struct NM_SQVM
{
    u8 _pad0[0x58];
    NM_SQObj* m_pArgs;
};

struct NM_CUtlIntVec
{
    s32* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;
    s32 m_Size;
};

struct NM_EntHandleInfo
{
    void* m_pEnt;
    s32 m_nSerial;
    u8 _pad[0x14];
};

extern "C" {
extern NM_EntEntry g_nmEntList[];      // 0x141f33f58
extern NM_IMemAlloc* g_pMemAlloc;      // 0x14d40b528
extern u8* g_nmAiSettings;             // 0x16570c5c0
extern u8* g_nmWepInfoArr;             // 0x142327de8
extern u16 g_nmInvalidWepIdx;          // 0x14286b498
extern void* g_nmWepLookup;            // 0x14d415020
extern u32 g_nmLocalEntHandle;         // 0x141732af8
extern char g_nmBuf64[0x40];           // 0x1642b1ec0
extern NM_CUtlIntVec g_nmPendingVec;   // 0x164c68c90
extern void* g_nmVtbl911;              // 0x14147a860
extern void* g_nmVtbl90A_a;            // 0x1413db140
extern void* g_nmVtbl90A_b;            // 0x1413ea040
extern s32 g_nmOff1;                   // 0x1423883c8
extern s32 g_nmOff2;                   // 0x142387f28

extern const char s_nmLunge1[];
extern const char s_nmLunge2[];
extern const char s_nmFmtS[];
extern const char s_nmEmpty[];
extern const char s_nmErrDot[];
extern const char s_nmErrMiss[];
extern const char s_nmErrEmpty[];
extern const char s_nmKvRoot[];
extern const char s_nmKvKey[];
extern const char s_nmKvDef[];
extern const char s_nmWepWarn1[];
extern const char s_nmWepWarn2[];
extern const char s_nmNoWep[];
extern const char s_nmBadModArg[];
extern const char s_nmModErr[];

void NM_RemoveAt(NM_Vec* vec, s32 idx);
void NM_Detach(void* ent, s32 a, bool b, s32 c, bool d);
u8 NM_IsLungingA(void* ent);
u8 NM_IsLungingB(void* ent);
void NM_Warning(const char* fmt, ...);
float NM_QueryLight(void* pObj, const NM_LightParams* pParams);
NM_IMemAlloc* NM_CreateMemAlloc();
void* NM_GetMin(void* ent);
void* NM_GetMax(void* ent);
void NM_SetBounds(void* box, void* mn, void* mx);
void NM_Base8DF(void* self, void* a, void* b, void* c);
void* NM_GetAttachCtx(void* self);
s32 NM_LookupAttach(void* ent, void* ctx, s32 a, s32 b);
void NM_GetAttachInt(void* ent, void* target, s32 idx, s32* outVal);
void NM_GetAttachFloat(void* ent, void* target, s32 idx, float* outVal);
void* NM_KvFind(void* kv, const char* key, bool bCreate);
const char* NM_KvGetString(void* kv, const char* key, const char* defVal);
void NM_DestroySub90D(void* p);
void NM_DestroyBase83B(void* p);
u16* NM_LookupWepData(const char* name);
u8 NM_CalcModBitfield(NM_SQVM* vm, s32 argIdx, void* wepInfo, u32* outBits);
const char* NM_GetPickupWepName(void* ent);
void NM_GrowIntVec(NM_CUtlIntVec* vec, s64 delta);
s32 NM_Snprintf(char* dst, size_t n, const char* fmt, ...);
void* NM_StrNormalize(char* s);
u8 NM_CheckAsset(char* s, void* norm);
u64 NM_HashCase(const char* s);
u64 NM_HashNoCase(const char* s);
void* NM_CopyMem(void* dst, const void* src, size_t n);
}

static __forceinline void* NM_GetEntityFromHandle(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    NM_EntEntry* e = &g_nmEntList[h & 0xFFFFu];
    if (e->m_nSerial != (s32)(h >> 16))
        return nullptr;
    return e->m_pEnt;
}

static __forceinline void NM_FreeMem(void* p)
{
    if (!g_pMemAlloc)
        g_pMemAlloc = NM_CreateMemAlloc();
    g_pMemAlloc->Free(p);
}

// ---------------------------------------------------------------------------
// @decomp symbol=NM_KvLookup927 status=cleaned va=0x140927fa0
extern "C" void NM_KvLookup927(u8* self, const char* key, u8* outFlag)
{
    *outFlag = 0;
    void* node = NM_KvFind(NM_KvFind(*(void**)(self + 0x6e8), s_nmKvRoot, false), key, false);
    if (!node)
        return;
    const char* val = NM_KvGetString(node, s_nmKvKey, s_nmKvDef);
    typedef void (__fastcall *Fn)(u8*, const char*, u8*);
    (*(Fn*)(*(u8**)self + 0x9f8))(self, val, outFlag);
}

// ---------------------------------------------------------------------------
// @decomp symbol=NM_CheckAiState8CE status=cleaned va=0x1408cee50
extern "C" bool NM_CheckAiState8CE(u8* self)
{
    typedef bool (__fastcall *FnBool)(u8*);
    u8** vtbl = *(u8***)self;
    if (((FnBool)vtbl[0x4d8 / 8])(self))
        return true;
    vtbl = *(u8***)self;
    if (!((FnBool)vtbl[0x598 / 8])(self))
        return false;
    s32 idx = *(s32*)(self + 0x1a34);
    s32 state = *(s32*)(g_nmAiSettings + (s64)idx * 0x1ac8 + 0xf90);
    switch (state)
    {
    case 0:
    case 1:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 10:
    case 15:
    case 16:
        return true;
    default:
        return false;
    }
}

// ===========================================================================
// Client entity single-call helpers (Wave 9 batch 1)


struct OC_SQObj
{
    u64 m_val;
    u32 m_pad8;
    u32 m_type;
};

struct OC_EntEntry
{
    void* m_pEnt;
    s32 m_nSerial;
    u8 _pad[0x14];
};

struct OC_VecElem
{
    u8 _pad[0x20];
    u8* m_pEnt;
};

struct OC_Host
{
    u8 _pad[0x10];
    OC_VecElem* m_pData;
    u8 _pad2[0x10];
    s32 m_nCount;
};

struct OC_HashEntry
{
    u64 m_nKey;
    u64 m_nPad;
    u8* m_pVal;
    u64 m_nPad2;
};

struct OC_ScriptNetCat
{
    s32 m_nMax[5];
    s32 m_nCur[5];
    u8 _pad[0x1e4]; // sizeof = 0x20c (524)
};

struct OC_EntLink
{
    u8 _pad[0x18];
    OC_EntLink* m_pNext;
};

struct OC_EntList
{
    void* m_pVtbl;
    u8 _pad0[0x200000];
    OC_EntLink* m_pActiveHead;
    u8 _pad1[0x18];
    u8 m_tailObj[0x80028];
    u64 m_q280050;
};

extern "C" {
extern OC_EntEntry g_ocEntList[];
extern u8* g_ocGlobals;
extern u8* g_ocStateFlags;
extern void* g_ocVtblEntList;
extern void (*g_ocTailDtor)(void*);
extern OC_ScriptNetCat g_ocNetCats[];
extern const char* g_ocCatNames[];
extern const char s_ocTooMany[];
extern OC_HashEntry g_ocHash[];
extern void* g_ocVtblDoor0;
extern void* g_ocVtblDoor10;
extern void* g_ocVtblDoor18;
extern void* g_ocVtblDoor20;
extern void* g_ocVtblDoor28;

void OC_SQPushCall(void* a, void* b, OC_SQObj* args, s32 nArgs, void* e, void* f);
void OC_RemoveEnt(OC_EntList* self, s64 entnum);
void OC_ClearEffect(u8* ent);
void OC_NotifyEffect(u8* ent, bool bFlag, s32 mode);
void OC_DestroyEffect(u8* self);
void OC_InitBig8A6(u8* self);
u8* OC_GetViewEnt();
void OC_UpdateView(u8* ent);
u8* OC_StepNodeA(u8* node, s32 mode);
u8* OC_StepNodeB(u8* node, s32 mode);
void OC_Warning(const char* fmt, ...);
void OC_BaseCtor696(u8* self);
u8 OC_GetGameMode();
void OC_HashRead8(u8* table, s32 key, s32 size, u64* outVal);
}

static __forceinline void* OC_GetEntity(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    OC_EntEntry* e = &g_ocEntList[h & 0xFFFFu];
    if (e->m_nSerial != (s32)(h >> 16))
        return nullptr;
    return e->m_pEnt;
}

// @decomp symbol=OC_AllocScriptNetVar_888DD0 status=cleaned va=0x140888dd0
extern "C" s32 OC_AllocScriptNetVar_888DD0(OC_ScriptNetCat* cat, s32 slot, const char* name)
{
    s32 cur = cat->m_nCur[slot];
    s32 max = cat->m_nMax[slot];
    if (cur >= max)
    {
        s64 idx = cat - g_ocNetCats;
        OC_Warning(s_ocTooMany, name, g_ocCatNames[idx], max);
        return -1;
    }
    cat->m_nCur[slot] = cur + 1;
    return cur;
}
