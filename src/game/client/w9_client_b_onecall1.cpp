// Client entity single-call helpers (Wave 9 batch 1)
#include <stdint.h>

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int32_t  s32;
typedef int64_t  s64;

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

// @decomp symbol=OC_AllocScriptNetVar_888DD0 va=0x140888dd0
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

