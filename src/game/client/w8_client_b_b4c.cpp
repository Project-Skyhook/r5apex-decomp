// Client entity helpers (Wave 8 batch 4-call)
#include <stdint.h>

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int32_t  s32;
typedef int64_t  s64;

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
