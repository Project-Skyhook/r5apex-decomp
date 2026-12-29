// @decomp-ltcg
// HUD and RUI matched functions (< 400 B).

#include <stdint.h>
#include <string.h>
#include "tier0/platform.h"

namespace AgS4eHudCore {

// ---------------------------------------------------------------------------
// 0x14096d500 (180 B) sub_14096d500
// ---------------------------------------------------------------------------
struct GameState {
    u8  pad_00[0x1FF];
    u8  m_bActive;     // +0x1FF
    u8  pad_200[0x10];
    u8  m_Entries[0xF0A4];
    s32 m_nCount;      // +0xF2B4
};

struct PlayerEnt {
    u8  pad_00[0x2220];
    u64 m_nKey;        // +0x2220
};

struct IEngine {
    void** vtable;
    bool IsFlag348() {
        typedef bool (*Fn)(IEngine*);
        return (*(Fn*)((u8*)vtable + 0x348))(this);
    }
    bool IsFlag7E8() {
        typedef bool (*Fn)(IEngine*);
        return (*(Fn*)((u8*)vtable + 0x7E8))(this);
    }
    GameState* GetStateD58() {
        typedef GameState* (*Fn)(IEngine*);
        return (*(Fn*)((u8*)vtable + 0xD58))(this);
    }
};

static inline bool HasPlayerEntry(GameState* st, PlayerEnt* player) {
    for (s32 i = 0; i < st->m_nCount; ++i) {
        u8* e = (u8*)st + i * 0x1D8;
        if (e[0x210] && *(u64*)(e + 0x318) == player->m_nKey)
            return true;
    }
    return false;
}

// ---------------------------------------------------------------------------
// 0x14095bb10 (218 B) sub_14095bb10
// ---------------------------------------------------------------------------
struct FnvEntry {
    u32 next;          // +0x00
    u32 pad04;
    u64 hash;          // +0x08
    u8  pad10[0x20];
}; // size 0x30

struct StrObj {
    u32         pad00;
    s32         type;  // +0x04
    u8          pad08[0x410];
    const char* name;  // +0x418
};

// ---------------------------------------------------------------------------
// 0x140985fc0 (171 B) sub_140985fc0
// ---------------------------------------------------------------------------
static const u32 OT_INTEGER       = 0x05000002u;
static const u32 OT_FLOAT         = 0x05000004u;
static const u32 SQOBJECT_NUMERIC = 0x04000000u;

struct SQObject {
    u32 _type;
    u32 _pad;
    union {
        s32   _int;
        float _float;
        void* _ptr;
    } _unVal;
}; // size 0x10

struct SQVM {
    u8        pad_00[0x54];
    s32       _stackbase;    // +0x54
    SQObject* _stackbasePtr; // +0x58
    void*     _sharedstate;  // +0x60
    u8        pad_68[0x10];
    s32       _top;          // +0x78
};

static __forceinline s32 ReadSQInt(const SQObject& o) {
    if (o._type == OT_FLOAT)
        return static_cast<s32>(o._unVal._float);
    return o._unVal._int;
}

static __forceinline float ReadSQFloat(const SQObject& o) {
    if (o._type == OT_INTEGER)
        return static_cast<float>(o._unVal._int);
    return o._unVal._float;
}

extern "C" {
    extern IEngine*    g_pEngine_14d415040;
    extern u32         g_FnvBuckets_14d4e0ae8[];
    extern FnvEntry*   g_FnvEntries_14d4e4ae8;
    extern u64         g_FnvCountA_14d4df248;
    extern u64         g_FnvCountB_14d4df250;
    extern const char  g_szFnPrefix_14149b290[];
    extern const char  g_szTooManyArgs_14149b240[];

    void HudOp_140986540(void* ctx, s32 a, float b, float zero, s32 d);
    void Error_1408ddb70(const char* fmt, const char* funcName);
}

// @decomp va=0x14096d500 symbol=sub_14096d500 status=cleaned name=Hud_IsPlayerActive subsys=hud_and_rui
bool sub_14096d500(void* a, PlayerEnt* player) {
    if (!a || !player)
        return false;
    if (g_pEngine_14d415040->IsFlag348())
        return false;
    if (g_pEngine_14d415040->IsFlag7E8())
        return false;
    GameState* st = g_pEngine_14d415040->GetStateD58();
    if (!st || !st->m_bActive)
        return false;
    if (st->m_nCount <= 1)
        return false;
    return HasPlayerEntry(st, player);
}

// @decomp va=0x14095bb10 symbol=sub_14095bb10 status=cleaned name=Rui_LookupHashEntry subsys=hud_and_rui
void sub_14095bb10(StrObj* obj) {
    if (obj->type != 2)
        return;

    const char* s = obj->name;
    u64 hash = 0xcbf29ce484222325ULL;
    for (u8 c = (u8)*s; c != 0; c = (u8)*++s) {
        if ((u8)(c - 'A') <= 25)
            c += 0x20;
        else if (c == '.')
            c = '_';
        hash = (hash * 0x100000001b3ULL) ^ c;
    }

    FnvEntry* entries = g_FnvEntries_14d4e4ae8;
    u32 idx = g_FnvBuckets_14d4e0ae8[hash & 0xfff];
    FnvEntry* e = &entries[idx];
    while (e->hash != hash) {
        if (e->next == 0)
            return;
        e = &entries[e->next];
    }

    u32 a = 0;
    while (a != g_FnvCountA_14d4df248)
        a++;
    u32 b = 0;
    while (b != g_FnvCountB_14d4df250)
        b++;
}

// @decomp va=0x140985fc0 symbol=sub_140985fc0 status=cleaned name=Hud_ScriptOp_140985fc0 subsys=hud_and_rui
s32 sub_140985fc0(void* ctx, SQVM* vm) {
    SQObject* base = vm->_stackbasePtr;
    s32 x;
    float dur;
    s32 interp = 0;

    if (base[1]._type & SQOBJECT_NUMERIC)
        x = ReadSQInt(base[1]);
    if (base[2]._type & SQOBJECT_NUMERIC)
        dur = ReadSQFloat(base[2]);

    if (vm->_top - vm->_stackbase >= 4 && (base[3]._type & SQOBJECT_NUMERIC))
        interp = ReadSQInt(base[3]);

    HudOp_140986540(ctx, x, dur, 0.0f, interp);
    return 0;
}

// @decomp va=0x14098ffc0 symbol=BuildRemoteFuncSignature status=cleaned name=BuildRemoteFuncSignature subsys=hud_and_rui
bool BuildRemoteFuncSignature(void* unused, char* outBuf, s32 unused3, const u8* argTypes, s32 numArgs, const char* funcName) {
    (void)unused;
    (void)unused3;
    struct __declspec(align(16)) S16 { u64 a, b; };
    *(S16*)outBuf = *(const S16*)g_szFnPrefix_14149b290;
    *(u16*)(outBuf + 16) = *(const u16*)(g_szFnPrefix_14149b290 + 16);
    s32 len = 17;
    s64 count = numArgs;
    if (count > 0) {
        s64 i = 0;
        char* p = outBuf + 17;
        do {
            if (len > 0x3ec) {
                Error_1408ddb70(g_szTooManyArgs_14149b240, funcName);
                return false;
            }
            if (i > 0) {
                len++;
                *p++ = ',';
            }
            u8 t = argTypes[i++];
            switch (t) {
            case 1:
                memcpy(p, "float", 6);
                len += 5;
                p += 5;
                i += 0xc;
                break;
            case 3:
                memcpy(p, "vector", 7);
                len += 6;
                p += 6;
                i += 0xc;
                break;
            case 5:
                memcpy(p, "int", 4);
                len += 3;
                p += 3;
                i += 8;
                break;
            case 6:
                memcpy(p, "bool", 5);
                len += 4;
                p += 4;
                break;
            case 0x28:
                memcpy(p, "entity", 7);
                len += 6;
                p += 6;
                break;
            }
        } while (i < count);
    }
    outBuf[len] = ')';
    outBuf[len + 1] = '\0';
    return true;
}

} // namespace AgS4eHudCore
