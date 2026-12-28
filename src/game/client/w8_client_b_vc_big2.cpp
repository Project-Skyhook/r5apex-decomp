// Client entity vcall/helper batch 2 (Wave 8 vc_big2)
#include <stdint.h>
#include <string.h>

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int32_t  s32;
typedef int64_t  s64;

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
