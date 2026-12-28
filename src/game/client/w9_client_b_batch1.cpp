// Client entity, VGUI, and Squirrel helpers (Wave 9 batch1)
#include <stdint.h>
#include <string.h>

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int16_t  s16;
typedef int32_t  s32;
typedef int64_t  s64;

struct B1_BaseObj
{
    void** vtbl;
};

struct B1_EntInfo
{
    void* m_pEnt;
    s32 m_nSerial;
    u8 _pad[0x14];
};

struct B1_NetVarDesc
{
    const char* m_pName;
    s32 m_nCat;
    s32 m_nType;
    s32 m_nIdx;
    u8 _pad[0x24];
}; // sizeof = 0x38

struct B1_SQObj
{
    u32 m_type;
    u32 _pad;
    u64 m_val;
}; // sizeof = 0x10

struct B1_SQShared
{
    u8 _pad0[0x4428];
    void* m_pErrCtx;
    u8 _pad1[0x8];
    s32 m_nErrFlag;
};

struct B1_SQVM
{
    u8 _pad0[0x54];
    s32 m_nStackBase;
    B1_SQObj* m_pArgs;
    B1_SQShared* m_pShared;
    u8 _pad1[0x10];
    s32 m_nTop;
    u8 _pad2[0xc];
    B1_SQObj* m_pStack;
};

struct B1_SQRefObj : B1_BaseObj
{
    s32 m_nRefCount;
};

struct B1_SQString : B1_BaseObj
{
    u8 _pad[0x38];
    char m_szText[1];
};

struct B1_DataTable
{
    s32 m_nCount;
    u8 _pad[4];
    u8* m_pColInfo;
};

struct B1_KV
{
    u8 _pad0[3];
    u8 m_iKeyNameLow;     // +0x03
    u8 _pad1[0x24];
    u8 m_iDataType;       // +0x28
    u8 _pad2[1];
    u16 m_iKeyNameHigh;   // +0x2a
    u8 _pad3[4];
    B1_KV* m_pPeer;       // +0x30
    B1_KV* m_pSub;        // +0x38
};

struct B1_WeaponModSlot
{
    s16 m_nModIdx;
    u8 _pad[6];
};

struct B1_WeaponDesc
{
    u8 _pad0[0x2438];
    B1_WeaponModSlot m_slots[1];
    u8 _pad1[0x20f8];
    u32 m_nNumMods; // +0x4538
};

struct B1_ModEntry
{
    u8 _pad0[0x6e4];
    char m_szStrings[1];
};

struct B1_WeaponData2
{
    u8 _pad0[0x12e8];
    const char* m_pSlotNames[1];
};

struct B1_ModTableEntry
{
    u16 m_nModIdx;
    u16 m_nCount;
    u8 _pad[4];
};

struct B1_WeaponFull
{
    u8 _pad0[0x6e4];
    char m_szPool[0xc04];
    const char* m_pNames[0x22a]; // +0x12e8
    u8 _pad1[0x4];
    B1_ModTableEntry m_table[0x1f]; // +0x243c
    u8 _pad2[4];
    u16 m_items[1]; // +0x2538
};

struct B1_SettingDef
{
    u16 m_nType;
    u16 _pad;
    u32 m_nOffset; // low 24 bits
};

struct B1_SettingsBlock
{
    u8 _pad0[8];
    u8* m_pData;      // +0x08
    void* m_pDict;    // +0x10
    void* m_pOwner;   // +0x18
    u8 m_bReadOnly;   // +0x20
};

struct B1_TraceFilterBase : B1_BaseObj
{
    u8 _pad0[0xd0];
    B1_BaseObj* m_pIgnore; // +0xd8
};

struct B1_IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t n) = 0;
};

struct B1_PanelMgr : B1_BaseObj
{
    u8 _pad[0x308];
    s64 m_hMenu; // +0x310
};

struct B1_HandleObj
{
    u32 m_hEnt;
};

struct B1_ScriptEnt
{
    u8 _pad[8];
    u32 m_hEnt;
};

struct B1_ModMapEntry
{
    u16 m_nOffset;
    u8 _pad[0x1e];
};

struct B1_UTLStr
{
    u8 _pad[0x10];
    char m_szBuf[1];
};

extern "C" {
extern B1_NetVarDesc g_b1NetVars[];
extern B1_BaseObj* g_b1GuiSys;
extern u8 g_b1FlagE8;
extern u8 g_b1FlagF8;
extern B1_BaseObj* g_b1EngineClient;
extern B1_PanelMgr* g_b1PanelMgr;
extern B1_BaseObj* g_b1PanelList;
extern B1_BaseObj* g_b1PanelCast;
extern u8 g_b1PanelKey[];
extern const char s_b1Empty[];
extern const char s_b1FmtPlaylist[];
extern const char s_b1NullStr[];
extern const char s_b1CantFindWpn[];
extern const char s_b1NotConn[];
extern const char s_b1String[];
extern const char s_b1WrongArg[];
extern const char s_b1TableErr[];
extern const char s_b1LookupFail[];
extern const char s_b1ExpectedStr[];
extern const char s_b1SettingBadType[];
extern const char s_b1SettingMissing[];
extern const char* g_b1TypeBoolName;
extern const char s_b1MissingWpnMod[];
extern B1_DataTable* g_b1DataTable;
extern B1_BaseObj* g_b1KeySymbolMgr;
extern const char s_b1Commands[];
extern u8 g_b1ModMap[];
extern const char** g_b1ModNames;
extern B1_ScriptEnt** g_b1ScriptEnts;
extern s32 g_b1ScriptEntCount;
extern B1_BaseObj g_b1EntHandleMgr;
extern const char s_b1BtnErr[];
extern const char s_b1NotBool[];

B1_BaseObj* B1_ResolveNetVarEnt(u8* ent, B1_NetVarDesc* desc);
void B1_EmitCmd(void* dst, const char* cmd);
void B1_Warning(const char* fmt, ...);
const char* B1_GetMenuName();
void B1_SetFrameTitle(void* frame, const char* title);
void B1_FrameBase_v106(void* frame);
bool B1_TraceFilterBase_ShouldHit(B1_TraceFilterBase* self, B1_BaseObj* pEntity, s32 mask);
void B1_SQ_ToString(B1_SQVM* vm, B1_SQObj* src, B1_SQObj* dst);
void B1_SQ_TypeError(B1_SQVM* vm, const char* fmt, ...);
s32 B1_DataTable_FindStr(B1_DataTable* dt, s32 col, const char* str);
void B1_SQ_PushInt(B1_SQVM* vm, s32 val);
void B1_SQ_PushString(B1_SQVM* vm, const char* s, s32 len);
void B1_SQ_PushBool(B1_SQVM* vm, bool val);
void B1_SQ_RaiseError(void* ctx, B1_SQVM* vm);
s32 B1_SQ_RawGet(B1_SQVM* vm, s32 idx);
void B1_SQ_PushObject(B1_SQVM* vm, const B1_SQObj* obj);
void B1_SQ_ArrayAppend(B1_SQVM* vm, s32 idx);
void B1_SQ_NewArray(B1_SQVM* vm, s32 size);
B1_SettingsBlock* B1_SQ_GetSettingsBlock(B1_SQVM* vm);
B1_SettingDef* B1_Settings_Find(void* dict, const char* name);
void B1_Settings_Sync(void* owner, u32 offset, u32 size, void* dst);
void B1_Weapon_AddMod(u8* wpn, const char* name);
B1_WeaponDesc* B1_FindWeaponDesc(const char* name);
void* B1_GetScriptVM();
void B1_SQ_NewTable(void* vm, B1_SQObj* out, bool bFlag);
void B1_SQ_TableAppend(void* vm, u64 table, const char* name);
B1_KV* B1_KV_FindKey(B1_KV* kv, const char* name, bool bCreate);
const char* B1_KV_GetString(B1_KV* kv, const char* key, const char* def);
const char* B1_Stristr(const char* haystack, const char* needle);
s32 B1_Stricmp(const char* a, const char* b);
B1_SQObj* B1_GetEntScriptObj(u8* ent);
}

// @decomp symbol=B1_EmitGuiCommand_804C10 va=0x140804c10
extern "C" void B1_EmitGuiCommand_804C10(void* dst, const char* cmd, const char* alt)
{
    if (!cmd[0] && !alt[0])
        return;
    typedef s32 (__fastcall *FnBegin)(B1_BaseObj*);
    typedef void (__fastcall *FnEnd)(B1_BaseObj*, s32);
    typedef void (__fastcall *FnFlush)(B1_BaseObj*, s32, s32);
    s32 tok = ((FnBegin)g_b1GuiSys->vtbl[1])(g_b1GuiSys);
    if (cmd[0] && (!g_b1FlagE8 || g_b1FlagF8))
        B1_EmitCmd(dst, cmd);
    ((FnEnd)g_b1GuiSys->vtbl[0])(g_b1GuiSys, tok);
    ((FnFlush)g_b1GuiSys->vtbl[3])(g_b1GuiSys, 0, 1);
}

// @decomp symbol=B1_SQ_TableGetString_8EE670 va=0x1408ee670
extern "C" s32 B1_SQ_TableGetString_8EE670(B1_SQVM* vm)
{
    s32 ret;
    u32 idx2 = (u32)(vm->m_nTop - 2);
    if (vm->m_pStack[idx2].m_type != 0xa000020u)
    {
        B1_Warning(s_b1TableErr);
        ret = 0;
    }
    else if (B1_SQ_RawGet(vm, -2) < 0)
    {
        B1_Warning(s_b1LookupFail);
        ret = 0;
    }
    else
    {
        u32 idx1 = (u32)(vm->m_nTop - 1);
        if (vm->m_pStack[idx1].m_type != 0x8000010u)
        {
            B1_Warning(s_b1ExpectedStr);
            ret = 0;
        }
        else
        {
            B1_SQString* str = (B1_SQString*)vm->m_pStack[idx1].m_val;
            B1_SQ_PushString(vm, str->m_szText, -1);
            ret = 1;
        }
    }
    if (vm->m_pShared->m_nErrFlag)
    {
        B1_SQ_RaiseError(vm->m_pShared->m_pErrCtx, vm);
        return -1;
    }
    return ret;
}

