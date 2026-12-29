// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include <cstring>
#include <string.h>

// --- Merged from vphysics_ops.cpp ---
namespace ag_u0 {
// Source Engine: Client audio volume synchronization and input deadzone scale lookup.

struct PhysConVar
{
    u8 pad00[0x68];
    float fValue; // +0x68
    s32 iValue;   // +0x6c
};

// ---- 0x1405beb30: Phys_SyncAudioVolumes ----
struct GlobalVarsState
{
    u8 pad00[0x3c];
    s32 state; // +0x3c
};

struct VoiceIfaceVtbl
{
    u8 pad00[0x9a0];
    bool (*IsMuted)(void*);
};

struct VoiceIface
{
    VoiceIfaceVtbl* vtbl;
};

struct AudioSysVtbl
{
    u8 pad00[0xf0];
    void (*SetVoiceVolume)(void*, s32);
};

struct AudioSys
{
    AudioSysVtbl* vtbl;
};

extern VoiceIface* g_pVoiceIface;    // 0x14d415040
extern PhysConVar* g_cvVoiceToggle;  // 0x141f25098
extern PhysConVar* g_cvVoiceAlways;  // 0x141f2fd48
extern PhysConVar* g_cvVoiceMute;    // 0x141f23ba8
extern PhysConVar* g_cvVoiceVol;     // 0x1422b6ce8
extern AudioSys* g_pAudioSys;        // 0x14d4dcf90
extern PhysConVar* g_cvLobbyMusic;   // 0x141f260f8
extern GlobalVarsState* g_pGlobals;  // 0x14171f448
extern PhysConVar* g_cvGameMusicA;   // 0x141f26f58
extern PhysConVar* g_cvGameMusicB;   // 0x141f29708
extern PhysConVar* g_cvDialogueA;    // 0x141f26818
extern PhysConVar* g_cvDialogueB;    // 0x141f268b8
extern PhysConVar* g_cvSfxA;         // 0x1422b6a88
extern PhysConVar* g_cvSfxB;         // 0x141f10c48

extern "C" void Audio_SetFloatParam(const char* name, float val); // 0x14095b8d0

// @decomp va=0x1405beb30 symbol=Phys_SyncAudioVolumes status=cleaned name=sub_1405beb30 subsys=physics
extern "C" DECOMP_NOINLINE void Phys_SyncAudioVolumes()
{
    bool muted = g_pVoiceIface->vtbl->IsMuted(g_pVoiceIface);
    bool toggle = (g_cvVoiceToggle->iValue != 0);
    bool active = (((toggle ^ muted) | (g_cvVoiceAlways->iValue != 0)) & (g_cvVoiceMute->iValue == 0));
    float voiceVol = (active ? g_cvVoiceVol->fValue : 0.0f) * 100.0f;
    if (g_pAudioSys)
        g_pAudioSys->vtbl->SetVoiceVolume(g_pAudioSys, (s32)voiceVol);
    Audio_SetFloatParam("VoiceCommVolume", voiceVol);
    Audio_SetFloatParam("LobbyMusicVolume", g_cvLobbyMusic->fValue * 100.0f);

    bool inGame;
    PhysConVar* musicVar;
    if (g_pGlobals && g_pGlobals->state == 3)
    {
        musicVar = g_cvGameMusicA;
        inGame = true;
    }
    else
    {
        musicVar = g_cvGameMusicB;
        inGame = false;
    }
    Audio_SetFloatParam("GameMusicVolume", musicVar->fValue * 100.0f);
    Audio_SetFloatParam("DialogueVolume", (inGame ? g_cvDialogueA->fValue : g_cvDialogueB->fValue) * 100.0f);
    Audio_SetFloatParam("SfxVolume", (inGame ? g_cvSfxA->fValue : g_cvSfxB->fValue) * 100.0f);
}

// ---- 0x1405acfa0: Phys_GetScaleFactor ----
struct InputModeObjVtbl
{
    u8 pad00[0x78];
    s32 (*GetMode)(void*);
};

struct InputModeObj
{
    InputModeObjVtbl* vtbl;
};

extern PhysConVar* g_cvDeadzoneToggle; // 0x141f28cd8
extern PhysConVar* g_cvDeadzoneCustom; // 0x141f2e5d8
extern PhysConVar* g_cvDeadzoneLook;   // 0x141f28b98
extern PhysConVar* g_cvDeadzoneMove;   // 0x141f214a8
extern InputModeObj* g_pInputMode;     // 0x14d413e30

// @decomp va=0x1405acfa0 symbol=Phys_GetScaleFactor status=cleaned name=sub_1405acfa0 subsys=physics
extern "C" DECOMP_NOINLINE float Phys_GetScaleFactor(s32 mode)
{
    s32 preset;
    if (mode == 0)
    {
        if (g_cvDeadzoneToggle->iValue != 0)
            return g_cvDeadzoneCustom->fValue;
        preset = g_cvDeadzoneLook->iValue;
    }
    else
    {
        preset = g_cvDeadzoneMove->iValue;
    }

    s32 dev = g_pInputMode->vtbl->GetMode(g_pInputMode);
    if (dev == 3)
    {
        switch (preset)
        {
        case 0: return !mode ? 0.0f : 0.05f;
        case 2: return !mode ? 0.2f : 0.24f;
        default: return !mode ? 0.075f : 0.15f;
        }
    }
    else if (dev == 1)
    {
        switch (preset)
        {
        case 0: return !mode ? 0.0f : 0.1f;
        case 2: return !mode ? 0.25f : 0.26f;
        default: return !mode ? 0.23f : 0.24f;
        }
    }
    else
    {
        switch (preset)
        {
        case 0: return !mode ? 0.0f : 0.05f;
        case 2: return !mode ? 0.2f : 0.24f;
        default: return !mode ? 0.075f : 0.15f;
        }
    }
}
} // namespace ag_u0

// --- Merged from vphysics_ops_10.cpp ---
namespace ag_u1 {
// Physics/client section lookup helper.


typedef unsigned char u8;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

struct SectionMgr_w3e_ph {
    void** vtbl;
};

extern "C" {
    extern SectionMgr_w3e_ph g_SectionMgr_w3e_ph;
}

static __forceinline s32 StrCaseCmp_w3e_ph(const char* left, const char* right) {
    const u8* a = reinterpret_cast<const u8*>(left);
    const u8* b = reinterpret_cast<const u8*>(right);
    for (;;) {
        s32 x = *a++;
        s32 y = *b++;
        if (x == y) {
            if (!x) return 0;
        } else {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
        x = *a++;
        y = *b++;
        if (x == y) {
            if (!x) return 0;
        } else {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

// @decomp va=0x1405bae30 size=328 status=cleaned symbol=CHLClient_FindSection_w3e
extern "C" DECOMP_NOINLINE s32 CHLClient_FindSection_w3e(void*, s32 start, s32 cat, const char* name, s32 extra) {
    for (s32 i = start; i < reinterpret_cast<s32(*)(SectionMgr_w3e_ph*)>(g_SectionMgr_w3e_ph.vtbl[0x1b8 / 8])(&g_SectionMgr_w3e_ph); ++i) {
        const char* s = reinterpret_cast<const char*(*)(SectionMgr_w3e_ph*, s32, s32, s32)>(g_SectionMgr_w3e_ph.vtbl[0x1a8 / 8])(&g_SectionMgr_w3e_ph, cat, i, extra);
        if (*s == '+' || *s == '-') {
            ++s;
        }
        if (!StrCaseCmp_w3e_ph(s, name)) {
            return i;
        }
    }
    return -1;
}
} // namespace ag_u1

// --- Merged from vphysics_ops_11.cpp ---
namespace ag_u2 {
// CColorCorrectionMgr removal and script release helpers.


typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

namespace ColorCorrW3H {

struct CommandBuffer {
    void* reserved;
    u8* data;
    u32 writeOffset;
};

using Playback = void (*)(CommandBuffer*);

extern "C" {
CommandBuffer* __fastcall Reserve_1403DE660_w3hcc(Playback, u32 bytes, u32 alignmentMask);
void __fastcall Commit_1403DF1B0_w3hcc(u32 bytes);
void __fastcall Play_140223EB0_w3hcc(CommandBuffer*);
void __fastcall Exec_1403AAA40_w3hcc();
void __fastcall RemoveCCError_w3hcc(const char* fmt, ...);
void __fastcall RemoveCCPrep_w3hcc(void* self, u64 handle, u8 flag);
extern void* g_pMatSys_w3hcc;
}

template<class Command>
static __forceinline Command* Reserve(Playback playback) {
    u32 size;
    _addcarry_u32(0, sizeof(Command), 0, &size);
    CommandBuffer* buffer = Reserve_1403DE660_w3hcc(playback, size, size - (sizeof(Command) - alignof(Command) + 1));
    u64 address;
    _addcarry_u64(0, buffer->writeOffset, reinterpret_cast<u64>(buffer->data), &address);
    return reinterpret_cast<Command*>(address);
}

static __forceinline void ClearSlot(void* command, size_t offset) {
    std::memset(static_cast<u8*>(command) + offset, 0, sizeof(u64));
}

struct CmdRemoveCC {
    void (*execute)();
    u32 handle;
};

struct CMatRenderContextPtr {
    void* p;
    CMatRenderContextPtr() {
        void** vt = *reinterpret_cast<void***>(g_pMatSys_w3hcc);
        p = reinterpret_cast<void* (__fastcall*)(void*)>(vt[0x3f0 / 8])(g_pMatSys_w3hcc);
    }
    ~CMatRenderContextPtr() {
        if (p) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void (__fastcall*)(void*)>(vt[0x8 / 8])(p);
        }
    }
};

struct ColorCorrSlot {
    u8 pad00[8];
    u64 handle;
    u8 pad10[5];
    u8 active;
    u8 pad16[2];
};

static __forceinline void RemoveColorCorrectionImpl(void* self, u64 handle) {
    if (!handle) {
        RemoveCCError_w3hcc("RemoveColorCorrection called on INVALID_CLIENT_CCHANDLE");
        return;
    }
    RemoveCCPrep_w3hcc(self, handle, 1);
    CMatRenderContextPtr ctx;
    if (static_cast<u32>(static_cast<u32>(handle) + 0x6000000u) <= 0xffffffu) {
        CmdRemoveCC* cmd = Reserve<CmdRemoveCC>(Play_140223EB0_w3hcc);
        ClearSlot(cmd, offsetof(CmdRemoveCC, handle));
        cmd->execute = Exec_1403AAA40_w3hcc;
        cmd->handle = static_cast<u32>(handle);
        Commit_1403DF1B0_w3hcc(sizeof(CmdRemoveCC));
    } else {
        void** vt = *reinterpret_cast<void***>(ctx.p);
        reinterpret_cast<void (__fastcall*)(void*, u32)>(vt[0x540 / 8])(ctx.p, static_cast<u32>(handle));
    }
}

} // namespace ColorCorrW3H

using namespace ColorCorrW3H;

// @decomp va=0x1405ab110 size=174 status=cleaned symbol=CColorCorrectionMgr_Remove_w3h
extern "C" DECOMP_NOINLINE void CColorCorrectionMgr_Remove_w3h(void* self, u64 handle) {
    RemoveColorCorrectionImpl(self, handle);
}
} // namespace ag_u2

// --- Merged from vphysics_ops_12.cpp ---
namespace ag_u3 {
// CColorCorrectionMgr script release helper.


typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

namespace ColorCorrW3I {

struct CommandBuffer {
    void* reserved;
    u8* data;
    u32 writeOffset;
};

using Playback = void (*)(CommandBuffer*);

extern "C" {
CommandBuffer* __fastcall Reserve_1403DE660_w3icc(Playback, u32 bytes, u32 alignmentMask);
void __fastcall Commit_1403DF1B0_w3icc(u32 bytes);
void __fastcall Play_140223EB0_w3icc(CommandBuffer*);
void __fastcall Exec_1403AAA40_w3icc();
void __fastcall RemoveCCError_w3icc(const char* fmt, ...);
void __fastcall RemoveCCPrep_w3icc(void* self, u64 handle, u8 flag);
extern void* g_pMatSys_w3icc;
}

template<class Command>
static __forceinline Command* Reserve(Playback playback) {
    u32 size;
    _addcarry_u32(0, sizeof(Command), 0, &size);
    CommandBuffer* buffer = Reserve_1403DE660_w3icc(playback, size, size - (sizeof(Command) - alignof(Command) + 1));
    u64 address;
    _addcarry_u64(0, buffer->writeOffset, reinterpret_cast<u64>(buffer->data), &address);
    return reinterpret_cast<Command*>(address);
}

static __forceinline void ClearSlot(void* command, size_t offset) {
    std::memset(static_cast<u8*>(command) + offset, 0, sizeof(u64));
}

struct CmdRemoveCC {
    void (*execute)();
    u32 handle;
};

struct CMatRenderContextPtr {
    void* p;
    CMatRenderContextPtr() {
        void** vt = *reinterpret_cast<void***>(g_pMatSys_w3icc);
        p = reinterpret_cast<void* (__fastcall*)(void*)>(vt[0x3f0 / 8])(g_pMatSys_w3icc);
    }
    ~CMatRenderContextPtr() {
        if (p) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void (__fastcall*)(void*)>(vt[0x8 / 8])(p);
        }
    }
};

struct ColorCorrSlot {
    u8 pad00[8];
    u64 handle;
};

struct ColorCorrMgr {
    ColorCorrSlot slots[33];
    s32 monitorIndices[3];
};

} // namespace ColorCorrW3I

using namespace ColorCorrW3I;

// @decomp va=0x1405ac010 size=283 status=cleaned symbol=CColorCorrectionMgr_ScriptRelease_w3i
extern "C" DECOMP_NOINLINE void CColorCorrectionMgr_ScriptRelease_w3i(ColorCorrMgr* self, s32 index) {
    ColorCorrSlot* slot = &self->slots[index];
    u8* active = reinterpret_cast<u8*>(slot) + 0x15;
    if (!*active) {
        return;
    }
    for (s32 i = 0; i < 3; ++i) {
        if (index == self->monitorIndices[i]) {
            RemoveCCError_w3icc(
                "CColorCorrectionMgr::ScriptRelease: Cannot release index %i. It is in use by monitor %i.\n",
                index,
                i);
            return;
        }
    }
    u64 handle = slot->handle;
    if (!handle) {
        RemoveCCError_w3icc("RemoveColorCorrection called on INVALID_CLIENT_CCHANDLE");
    } else {
        RemoveCCPrep_w3icc(self, handle, 1);
        CMatRenderContextPtr ctx;
        if (static_cast<u32>(static_cast<u32>(handle) + 0x6000000u) <= 0xffffffu) {
            CmdRemoveCC* cmd = Reserve<CmdRemoveCC>(Play_140223EB0_w3icc);
            ClearSlot(cmd, offsetof(CmdRemoveCC, handle));
            cmd->execute = Exec_1403AAA40_w3icc;
            cmd->handle = static_cast<u32>(handle);
            Commit_1403DF1B0_w3icc(sizeof(CmdRemoveCC));
        } else {
            void** vt = *reinterpret_cast<void***>(ctx.p);
            reinterpret_cast<void (__fastcall*)(void*, u32)>(vt[0x540 / 8])(ctx.p, static_cast<u32>(handle));
            goto release_nonnull;
        }
        if (ctx.p) {
        release_nonnull:
            void** vt = *reinterpret_cast<void***>(ctx.p);
            reinterpret_cast<void (__fastcall*)(void*)>(vt[0x8 / 8])(ctx.p);
            ctx.p = nullptr;
        }
    }
    slot->handle = 0;
    *active = 0;
}
} // namespace ag_u3

// --- Merged from vphysics_ops_13.cpp ---
namespace ag_u4 {
// vphysics / qhull: comparison and temporary-set stack helpers.

namespace QHullW3J {

struct setelem_t {
    union {
        void* p;
        s32 i;
    };
};

struct setT {
    s32 maxsize;
    u32 pad04;
    setelem_t e[1];
};

extern "C" {
void __cdecl QHull_PrintFunc_14058A1C0_w3jqh(const char* fmt, ...);
void __fastcall qh_errexit_140588280_w3jqh(s32 exitcode, void* facet, void* ridge);
s32 __fastcall qh_setsize_1405845C0_w3jqh(setT* set);
void __fastcall qh_setfree_140584010_w3jqh(setT** setp);
void __fastcall qh_setfree_err_140584840_w3jqh(setT* set);
setT* __fastcall qh_settemppop_140584780_w3jqh();

extern setT* g_qh_TEMPset_w3jqh;
extern s32 g_qh_IStracing_w3jqh;
}

} // namespace QHullW3J

using namespace QHullW3J;

// @decomp va=0x1405b93f0 size=16 status=cleaned symbol=Phys_LessField80_w3j
extern "C" DECOMP_NOINLINE bool Phys_LessField80_w3j(u8* a, u8* b) {
    return *reinterpret_cast<s32*>(a + 0x80) < *reinterpret_cast<s32*>(b + 0x80);
}

// @decomp va=0x1405846e0 size=160 status=cleaned symbol=qh_settempfree_w3j
extern "C" DECOMP_NOINLINE void qh_settempfree_w3j(setT** setp) {
    if (!*setp) {
        return;
    }
    setT* top = qh_settemppop_140584780_w3jqh();
    if (top != *setp) {
        qh_setfree_err_140584840_w3jqh(top);
        s32 topsiz = qh_setsize_1405845C0_w3jqh(top);
        s32 depth = qh_setsize_1405845C0_w3jqh(g_qh_TEMPset_w3jqh);
        s32 setsiz = qh_setsize_1405845C0_w3jqh(*setp);
        QHull_PrintFunc_14058A1C0_w3jqh(
            "qhull internal error (qh_settempfree): set %p (size %d) was not last temporary allocated (depth %d, set %p, size %d)\n",
            *setp, setsiz, depth + 1, top, topsiz);
        qh_errexit_140588280_w3jqh(5, nullptr, nullptr);
    }
    qh_setfree_140584010_w3jqh(setp);
}

// @decomp va=0x140584780 size=179 status=cleaned symbol=qh_settemppop_w3j
extern "C" DECOMP_NOINLINE setT* qh_settemppop_w3j() {
    setT* set = g_qh_TEMPset_w3jqh;
    setT* popped;
    if (set && set->e[0].p) {
        s32 maxsize = set->maxsize;
        s32 siz = set->e[maxsize].i;
        if (siz) {
            popped = static_cast<setT*>(set->e[siz - 2].p);
            set->e[siz - 2].p = nullptr;
            --set->e[maxsize].i;
        } else {
            popped = static_cast<setT*>(set->e[maxsize - 1].p);
            set->e[maxsize - 1].p = nullptr;
            set->e[maxsize].i = maxsize;
        }
        if (popped) {
            goto ok;
        }
    } else {
        popped = nullptr;
    }
    QHull_PrintFunc_14058A1C0_w3jqh(
        "qhull internal error (qh_settemppop): pop from empty temporary stack\n");
    qh_errexit_140588280_w3jqh(5, nullptr, nullptr);
ok:
    if (g_qh_IStracing_w3jqh >= 5) {
        s32 siz = qh_setsize_1405845C0_w3jqh(popped);
        s32 depth = qh_setsize_1405845C0_w3jqh(g_qh_TEMPset_w3jqh);
        QHull_PrintFunc_14058A1C0_w3jqh(
            "qh_settemppop: depth %d temp set %p of %d elements\n", depth + 1, popped, siz);
    }
    return popped;
}
} // namespace ag_u4

// --- Merged from vphysics_ops_14.cpp ---
namespace ag_u5 {
// client: CHLClient event listener dispatch helper.

namespace ChlW3K {

struct EventData {
    u8 bytes[0x40];
};

struct ListenerList {
    u8 pad00[0x10];
    void (__fastcall **callbacks)(EventData);  // 0x10
    u8 pad18[0x10];
    s32 count;                                  // 0x28
};

struct SlotEntry {
    u8 pad00[0x18];
    ListenerList* list;                         // 0x18
};

extern "C" {
extern SlotEntry* g_slots_142323388_w3kch;
extern s32 g_slotCount_1423233A4_w3kch;
}

} // namespace ChlW3K

using namespace ChlW3K;

// @decomp va=0x1405be110 size=185 status=cleaned symbol=CHLClient_vfunc59_w3k
extern "C" DECOMP_NOINLINE bool CHLClient_vfunc59_w3k(void* self, s32 idx, const EventData* data) {
    if (idx < 0 || idx >= g_slotCount_1423233A4_w3kch) {
        return false;
    }
    ListenerList* list = g_slots_142323388_w3kch[idx].list;
    if (!list) {
        return false;
    }
    s32 n = list->count;
    for (s32 i = 0; i < n; ++i) {
        list->callbacks[i](*data);
    }
    return true;
}
} // namespace ag_u5

// --- Merged from vphysics_ops_15.cpp ---
namespace ag_u6 {
// vphysics / ivp: compact surface scaling and option buffer formatting.

namespace IVPW3K {

struct IVP_Compact_Triangle {
    u32 flags;
    u16 v0;
    u16 pad6;
    u32 v1;
    u32 v2;
};

struct IVP_Compact_Ledge {
    s32 c_point_offset;
    s32 pad4;
    s32 pad8;
    s16 n_triangles;
    s16 padE;
    IVP_Compact_Triangle triangles[1];
};

struct IVP_Compact_Ledgetree_Node {
    s32 offset_right_node;
    s32 offset_compact_ledge;
    float center[3];
    float radius;
};

extern "C" {
u64 __cdecl strlen(const char* s);
#pragma intrinsic(strlen)
void __fastcall IVP_ScalePoint_140588c50_w3kivp(void* pt, float factor, void* hash);
extern char g_qh_options_14d410f5c_w3kivp[512];
extern s32 g_qh_option_len_14d41115c_w3kivp;
int __cdecl sprintf_1401dbd00_w3kivp(char* buf, const char* fmt, ...);
char* __fastcall strncat_1411c1a80_w3kivp(char* dst, const char* src, u64 count);
}

} // namespace IVPW3K

using namespace IVPW3K;

// @decomp va=0x140588ce0 size=328 status=cleaned symbol=IVP_ScaleLedgetree_w3k
extern "C" DECOMP_NOINLINE void IVP_ScaleLedgetree_w3k(IVP_Compact_Ledgetree_Node* node, float factor, void* hash) {
    if (node->offset_right_node != 0) {
        IVP_ScaleLedgetree_w3k(
            reinterpret_cast<IVP_Compact_Ledgetree_Node*>(
                reinterpret_cast<char*>(node) + 0x1c),
            factor, hash);
        IVP_ScaleLedgetree_w3k(
            reinterpret_cast<IVP_Compact_Ledgetree_Node*>(
                reinterpret_cast<char*>(node) + node->offset_right_node),
            factor, hash);
    }

    if (node->offset_compact_ledge != 0) {
        IVP_Compact_Ledge* ledge = reinterpret_cast<IVP_Compact_Ledge*>(
            reinterpret_cast<char*>(node) + node->offset_compact_ledge);
        if (ledge) {
            char* pts = reinterpret_cast<char*>(ledge) + ledge->c_point_offset;
            for (s32 i = 0; i < ledge->n_triangles; i++) {
                IVP_Compact_Triangle* tri = &ledge->triangles[i];
                u16 idx0 = tri->v0;
                u32 idx1 = tri->v1;
                u32 idx2 = tri->v2;
                IVP_ScalePoint_140588c50_w3kivp(pts + (static_cast<u64>(idx0) << 4), factor, hash);
                IVP_ScalePoint_140588c50_w3kivp(pts + (static_cast<u64>(static_cast<u16>(idx1)) << 4), factor, hash);
                IVP_ScalePoint_140588c50_w3kivp(pts + (static_cast<u64>(static_cast<u16>(idx2)) << 4), factor, hash);
            }
        }
    }

    node->center[0] *= factor;
    node->center[1] *= factor;
    node->center[2] *= factor;
    node->radius *= factor;
}

// @decomp va=0x140567220 size=332 status=cleaned symbol=qh_option_w3k
extern "C" DECOMP_NOINLINE void qh_option_w3k(const char* option, s32* i, double* r) {
    char buf[200];
    sprintf_1401dbd00_w3kivp(buf, "  %s", option);
    if (i) {
        sprintf_1401dbd00_w3kivp(buf + (buf[0] ? static_cast<s32>(strlen(buf)) : 0), " %d", *i);
    }
    if (r) {
        sprintf_1401dbd00_w3kivp(buf + (buf[0] ? static_cast<s32>(strlen(buf)) : 0), " %2.2g", *r);
    }
    s32 len = buf[0] ? static_cast<s32>(strlen(buf)) : 0;
    g_qh_option_len_14d41115c_w3kivp += len;
    s32 maxlen = 0x1ff - len;
    if (maxlen < 0) maxlen = 0;
    if (g_qh_option_len_14d41115c_w3kivp >= 80 && maxlen > 0) {
        g_qh_option_len_14d41115c_w3kivp = len;
        strncat_1411c1a80_w3kivp(g_qh_options_14d410f5c_w3kivp, "\n", static_cast<u64>(maxlen));
        maxlen--;
    }
    strncat_1411c1a80_w3kivp(g_qh_options_14d410f5c_w3kivp, buf, static_cast<u64>(maxlen));
}
} // namespace ag_u6

// --- Merged from vphysics_ops_16.cpp ---
namespace ag_u7 {
// vphysics / ivp: IVP_Hash index calculation and element insertion.

namespace IVPHashW3K {

struct IMemAlloc {
    void** vtbl;
};

struct IVP_HashEntry {
    IVP_HashEntry* next;  // 0x00
    void* elem;           // 0x08
    u8 key[1];            // 0x10
};

struct IVP_Hash {
    s32 size_key;         // 0x00
    s32 size_hash;        // 0x04
    void* not_found;      // 0x08
    IVP_HashEntry** elems;// 0x10
};

extern "C" {
IMemAlloc* __fastcall CreateGlobalMemAlloc_140462930_w3kivp2();
extern u32 g_crc32_table_141315020_w3kivp2[256];
extern IMemAlloc* g_pMemAlloc_14d40b538_w3kivp2;
}

} // namespace IVPHashW3K

using namespace IVPHashW3K;

// @decomp va=0x140589870 size=96 status=cleaned symbol=IVP_Hash_calc_index_w3k
extern "C" DECOMP_NOINLINE u32 IVP_Hash_calc_index_w3k(IVP_Hash* self, const u8* key) {
    u32 c = 0xFFFFFFFFu;
    for (s32 i = self->size_key - 1; i >= 0; --i) {
        u32 b = *key++;
        c = g_crc32_table_141315020_w3kivp2[(b ^ c) & 0xFF] ^ (c >> 8);
    }
    return c % static_cast<u32>(self->size_hash);
}

// @decomp va=0x140589aa0 size=160 status=cleaned symbol=IVP_Hash_add_elem_w3k
extern "C" DECOMP_NOINLINE void IVP_Hash_add_elem_w3k(IVP_Hash* self, const u8* key, void* elem) {
    s32 idx = static_cast<s32>(IVP_Hash_calc_index_w3k(self, key));
    u32 allocSize = static_cast<u32>(self->size_key + 0x18);
    IMemAlloc* a = g_pMemAlloc_14d40b538_w3kivp2;
    if (!a) {
        a = CreateGlobalMemAlloc_140462930_w3kivp2();
        g_pMemAlloc_14d40b538_w3kivp2 = a;
    }
    IVP_HashEntry* entry = static_cast<IVP_HashEntry*>(
        reinterpret_cast<void*(__fastcall*)(IMemAlloc*, u64)>(a->vtbl[1])(a, allocSize));
    memcpy(entry->key, key, static_cast<size_t>(self->size_key));
    entry->next = self->elems[idx];
    self->elems[idx] = entry;
    entry->elem = elem;
}
} // namespace ag_u7

// --- Merged from vphysics_ops_17.cpp ---
namespace ag_u8 {
// vphysics / qhull: set validation, reset, vertex creation, and facet cleanup helpers.

namespace QHullW3K {

struct setelem_t {
    union {
        void* p;
        s32 i;
    };
};

struct setT {
    s32 maxsize;
    u32 pad04;
    setelem_t e[1];
};

struct vertexT {
    void* next;       // 0x00
    void* previous;   // 0x08
    double* point;    // 0x10
    setT* neighbors;  // 0x18
    u32 pad20;        // 0x20
    u32 id : 24;      // 0x24
    u32 flags : 8;
};

extern "C" {
void __cdecl QHull_PrintFunc_14058A1C0_w3kqh(const char* fmt, ...);
void __cdecl qh_fprintf_1401DBCB0_w3kqh(void* fp, const char* fmt, ...);
void __fastcall qh_errexit_140588280_w3kqh(s32 exitcode, void* facet, void* ridge);
__declspec(noreturn) void __fastcall qh_errexit_nr_140588280_w3kqh(s32 exitcode, void* facet, void* ridge);
void __fastcall qh_setprint_140584480_w3kqh(void* fp, const char* string, setT* set);
void* __fastcall qh_memalloc_140572950_w3kqh(s32 size);
s32 __fastcall qh_pointid_14057D980_w3kqh(double* point);
s32 __fastcall qh_setsize_1405845C0_w3kqh(setT* set);
setT* __fastcall qh_settemppop_140584780_w3kqh();
void __fastcall qh_setfree_err_140584840_w3kqh(setT* set);
void __fastcall qh_memfree_140572B40_w3kqh(void* object, s32 insize);
setT* __fastcall qh_findbestlower_or_facet_140568ED0_w3kqh(void* a, void* b, s32 c);
void __fastcall qh_qsort_1411AC6DC_w3kqh(void* base, void* cmp);
void __fastcall qh_process_vertex_140571120_w3kqh(void* ctx, vertexT* vertex);

extern void* g_qh_ferr_14d4116d0_w3kqh;
extern void* g_qh_fout_14d4114a8_w3kqh;
extern s32 g_qh_IStracing_14d410b54_w3kqh;
extern s32 g_qh_num_vertices_14d411540_w3kqh;
extern s32 g_qh_vertex_id_14d411500_w3kqh;
extern vertexT* g_qh_newvertex_list_14d411508_w3kqh;
extern s32 g_qh_num_mem_14d411cb0_w3kqh;
extern setT* g_qh_TEMPset_14d4116c8_w3kqh;
extern s32 g_qh_mem_SHORTsize_14d411690_w3kqh;
extern s32* g_qh_mem_indextable_14d4116a8_w3kqh;
extern void** g_qh_mem_freelists_14d411698_w3kqh;
extern s32 g_qh_mem_freeshort_14d4116ec_w3kqh;
}

} // namespace QHullW3K

using namespace QHullW3K;

// @decomp va=0x1405848f0 size=115 status=cleaned symbol=qh_setzero_w3k
extern "C" DECOMP_NOINLINE void qh_setzero_w3k(setT* set, s32 index, s32 size) {
    s32 maxsize;
    if (size <= 0 || size > (maxsize = set->maxsize)) {
        QHull_PrintFunc_14058A1C0_w3kqh(
            "qhull internal error (qh_setzero): index %d or size %d out of bounds for set:\n",
            0, size);
        qh_setprint_140584480_w3kqh(g_qh_ferr_14d4116d0_w3kqh, "", set);
        qh_errexit_140588280_w3kqh(5, nullptr, nullptr);
        maxsize = set->maxsize;
    }
    set->e[maxsize].i = size + 1;
    memset(&set->e[0], 0, static_cast<size_t>(size + 1) * sizeof(setelem_t));
}

// @decomp va=0x140583c80 size=144 status=cleaned symbol=qh_setcheck_w3k
extern "C" DECOMP_NOINLINE void qh_setcheck_w3k(setT* set, const char* tname, s32 id) {
    if (!set) {
        return;
    }
    s32 maxsize = set->maxsize;
    s32 actual = set->e[maxsize].i;
    s32 size = actual ? actual - 1 : maxsize;
    if (size > maxsize || !maxsize) {
        QHull_PrintFunc_14058A1C0_w3kqh(
            "qhull internal error (qh_setcheck): actual size %d of %s%d is greater than max size %d\n",
            size, tname, id, maxsize);
    } else if (set->e[size].p) {
        QHull_PrintFunc_14058A1C0_w3kqh(
            "qhull internal error (qh_setcheck): %s%d (size %d max %d) is not null terminated.\n",
            tname, id, maxsize, size - 1);
    } else {
        return;
    }
    qh_setprint_140584480_w3kqh(g_qh_ferr_14d4116d0_w3kqh, "ERRONEOUS", set);
    qh_errexit_nr_140588280_w3kqh(5, nullptr, nullptr);
}

// @decomp va=0x1405831a0 size=224 status=cleaned symbol=qh_newvertex_w3k
extern "C" DECOMP_NOINLINE vertexT* qh_newvertex_w3k(double* point) {
    g_qh_num_mem_14d411cb0_w3kqh++;
    vertexT* vertex = static_cast<vertexT*>(qh_memalloc_140572950_w3kqh(sizeof(vertexT)));
    memset(vertex, 0, sizeof(vertexT));
    if (g_qh_num_vertices_14d411540_w3kqh == 0xffffff) {
        QHull_PrintFunc_14058A1C0_w3kqh(
            "qhull input error: more than %d vertices.  Id field overflows and two vertices\nmay have the same identifier.  Vertices not sorted correctly.\n",
            0xffffff);
        qh_errexit_nr_140588280_w3kqh(1, nullptr, nullptr);
    }
    if (g_qh_num_vertices_14d411540_w3kqh == g_qh_vertex_id_14d411500_w3kqh) {
        g_qh_newvertex_list_14d411508_w3kqh = vertex;
    }
    vertex->id = g_qh_num_vertices_14d411540_w3kqh++;
    vertex->point = point;
    if (g_qh_IStracing_14d410b54_w3kqh >= 4) {
        qh_fprintf_1401DBCB0_w3kqh(
            g_qh_fout_14d4114a8_w3kqh,
            "qh_newvertex: vertex p%d (v%d) created\n",
            qh_pointid_14057D980_w3kqh(point),
            vertex->id);
    }
    return vertex;
}

// @decomp va=0x140571270 size=301 status=cleaned symbol=qh_collectzero_or_print_w3k
extern "C" DECOMP_NOINLINE void qh_collectzero_or_print_w3k(void* ctx, void* cmp, void* a, void* b, s32 c) {
    setT* tmp = qh_findbestlower_or_facet_140568ED0_w3kqh(a, b, c);
    qh_qsort_1411AC6DC_w3kqh(cmp, ctx);
    if (!tmp) {
        return;
    }
    vertexT* v;
    for (setelem_t* vp = &tmp->e[0]; (v = static_cast<vertexT*>((vp++)->p)) != nullptr; ) {
        qh_process_vertex_140571120_w3kqh(ctx, v);
    }
    setT* top = qh_settemppop_140584780_w3kqh();
    if (top != tmp) {
        qh_setfree_err_140584840_w3kqh(top);
        QHull_PrintFunc_14058A1C0_w3kqh(
            "qhull internal error (qh_settempfree): set %p (size %d) was not last temporary allocated (depth %d, set %p, size %d)\n",
            tmp,
            qh_setsize_1405845C0_w3kqh(tmp),
            qh_setsize_1405845C0_w3kqh(g_qh_TEMPset_14d4116c8_w3kqh) + 1,
            top,
            qh_setsize_1405845C0_w3kqh(top));
        qh_errexit_140588280_w3kqh(5, nullptr, nullptr);
    }
    s32 insize = tmp->maxsize * 8 + 0x10;
    if (insize <= g_qh_mem_SHORTsize_14d411690_w3kqh) {
        g_qh_mem_freeshort_14d4116ec_w3kqh++;
        void** freelistp = &g_qh_mem_freelists_14d411698_w3kqh[g_qh_mem_indextable_14d4116a8_w3kqh[insize]];
        *reinterpret_cast<void**>(tmp) = *freelistp;
        *freelistp = tmp;
    } else {
        qh_memfree_140572B40_w3kqh(tmp, insize);
    }
}
} // namespace ag_u8

// --- Merged from vphysics_ops_18.cpp ---
namespace ag_u9 {
// vphysics / qhull & ivp: setfree, pointid, mergevertex_del, and VHash rehash.

namespace QHull2W3K {

struct setelem_t {
    union {
        void* p;
        s32 i;
    };
};

struct setT {
    s32 maxsize;
    u32 pad04;
    setelem_t e[1];
};

struct vertexT {
    vertexT* next;
    vertexT* prev;
    u8 pad10[0x14];
    u32 flags;
};

struct facetT {
    u8 pad00[0x40];
    setT* vertices;
    u8 pad48[0x24];
    s32 id;
};

struct IVP_VHashElem {
    u32 hash_index;
    u32 pad04;
    void* elem;
};

struct IVP_VHash {
    void* vtbl;
    s32 size_mm;
    s32 nelems;
    IVP_VHashElem* elems;
};

struct IMemAlloc {
    void (__fastcall **vtbl)(IMemAlloc*);
};

extern "C" {
void __cdecl qh_fprintf_1401DBCB0_w3kqh2(void* fp, const char* fmt, ...);
void __fastcall qh_memfree_140572B40_w3kqh2(void* object, s32 insize);
s32 __fastcall qh_setindex_140584080_w3kqh2(setT* set, void* elem);
void* __fastcall qh_setdel_140583F90_w3kqh2(setT* set, void* elem);
void __fastcall qh_setlarger_1405840D0_w3kqh2(setT** setp);
void __fastcall IVP_VHash_add_elem_14058A570_w3kqh2(IVP_VHash* self, void* elem, u32 hash);
IMemAlloc* __fastcall CreateGlobalMemAlloc_140462930_w3kqh2();

extern void* g_qh_fout_14d4114a8_w3kqh2;
extern s32 g_qh_IStracing_14d410b54_w3kqh2;
extern s32 g_qh_num_mergevertex_14d411aa0_w3kqh2;
extern setT* g_qh_del_vertices_14d4115f8_w3kqh2;
extern setT* g_qh_other_points_14d4115f0_w3kqh2;
extern s32 g_qh_num_points_14d410d38_w3kqh2;
extern s32 g_qh_hull_dim_14d410d30_w3kqh2;
extern double* g_qh_first_point_14d410d40_w3kqh2;
extern double* g_qh_interior_point_14d4114b0_w3kqh2;
extern s32 g_qh_mem_SHORTsize_14d411690_w3kqh2;
extern s32* g_qh_mem_indextable_14d4116a8_w3kqh2;
extern void** g_qh_mem_freelists_14d411698_w3kqh2;
extern s32 g_qh_mem_freeshort_14d4116ec_w3kqh2;
extern IMemAlloc* g_pMemAlloc_14d40b538_w3kqh2;
}

} // namespace QHull2W3K

using namespace QHull2W3K;

// @decomp va=0x140584010 size=112 status=cleaned symbol=qh_setfree_w3k
extern "C" DECOMP_NOINLINE void qh_setfree_w3k(setT** setp) {
    setT* set = *setp;
    if (set) {
        s32 size = set->maxsize * static_cast<s32>(sizeof(setelem_t)) + 0x10;
        if (size <= g_qh_mem_SHORTsize_14d411690_w3kqh2) {
            g_qh_mem_freeshort_14d4116ec_w3kqh2++;
            void** freelistp = &g_qh_mem_freelists_14d411698_w3kqh2[g_qh_mem_indextable_14d4116a8_w3kqh2[size]];
            *reinterpret_cast<void**>(*setp) = *freelistp;
            *freelistp = *setp;
        } else {
            qh_memfree_140572B40_w3kqh2(set, size);
        }
        *setp = nullptr;
    }
}

// @decomp va=0x14057d980 size=135 status=cleaned symbol=qh_pointid_w3k
extern "C" DECOMP_NOINLINE s32 qh_pointid_w3k(double* point) {
    if (!point) {
        return -3;
    }
    if (point == g_qh_interior_point_14d4114b0_w3kqh2) {
        return -2;
    }
    if (point >= g_qh_first_point_14d410d40_w3kqh2 &&
        point < g_qh_first_point_14d410d40_w3kqh2 + g_qh_num_points_14d410d38_w3kqh2 * g_qh_hull_dim_14d410d30_w3kqh2) {
        return static_cast<s32>(point - g_qh_first_point_14d410d40_w3kqh2) / g_qh_hull_dim_14d410d30_w3kqh2;
    }
    s32 id = qh_setindex_140584080_w3kqh2(g_qh_other_points_14d4115f0_w3kqh2, point);
    if (id != -1) {
        return id + g_qh_num_points_14d410d38_w3kqh2;
    }
    return -1;
}

// @decomp va=0x140579460 size=180 status=cleaned symbol=qh_mergevertex_del_w3k
extern "C" DECOMP_NOINLINE void qh_mergevertex_del_w3k(vertexT* vertex, facetT* facet1, facetT* facet2) {
    g_qh_num_mergevertex_14d411aa0_w3kqh2++;
    if (g_qh_IStracing_14d410b54_w3kqh2 >= 2) {
        qh_fprintf_1401DBCB0_w3kqh2(
            g_qh_fout_14d4114a8_w3kqh2,
            "qh_mergevertex_del: deleted v%d when merging f%d into f%d\n",
            vertex->flags & 0xFFFFFF, facet1->id, facet2->id);
    }
    qh_setdel_140583F90_w3kqh2(facet2->vertices, vertex);
    vertex->flags |= 0x8000000;
    s32* sizep;
    if (!g_qh_del_vertices_14d4115f8_w3kqh2 ||
        *(sizep = &g_qh_del_vertices_14d4115f8_w3kqh2->e[g_qh_del_vertices_14d4115f8_w3kqh2->maxsize].i) == 0) {
        qh_setlarger_1405840D0_w3kqh2(&g_qh_del_vertices_14d4115f8_w3kqh2);
        sizep = &g_qh_del_vertices_14d4115f8_w3kqh2->e[g_qh_del_vertices_14d4115f8_w3kqh2->maxsize].i;
    }
    setT* set = g_qh_del_vertices_14d4115f8_w3kqh2;
    s32 size = *sizep;
    set->e[size - 1].p = vertex;
    (*sizep)++;
    set->e[size].p = nullptr;
}

// @decomp va=0x14058a470 size=245 status=cleaned symbol=IVP_VHash_rehash_w3k
extern "C" DECOMP_NOINLINE void IVP_VHash_rehash_w3k(IVP_VHash* self, s32 new_size) {
    s32 old_size_mm = self->size_mm;
    IVP_VHashElem* old_elems = self->elems;
    self->size_mm = new_size - 1;
    s32 byte_size = new_size * static_cast<s32>(sizeof(IVP_VHashElem));
    IMemAlloc* a = g_pMemAlloc_14d40b538_w3kqh2;
    if (!a) {
        a = CreateGlobalMemAlloc_140462930_w3kqh2();
        g_pMemAlloc_14d40b538_w3kqh2 = a;
    }
    IVP_VHashElem* new_elems = static_cast<IVP_VHashElem*>(
        reinterpret_cast<void*(__fastcall*)(IMemAlloc*, s64)>(a->vtbl[1])(a, byte_size));
    memset(new_elems, 0, static_cast<size_t>(byte_size));
    self->elems = new_elems;
    s32 saved_nelems = self->nelems;
    IVP_VHashElem* cur = old_elems;
    for (s32 i = old_size_mm; i >= 0; --i) {
        if (cur->elem) {
            IVP_VHash_add_elem_14058A570_w3kqh2(self, cur->elem, cur->hash_index);
        }
        cur++;
    }
    self->nelems = (self->nelems & ~0xFFFFFF) | (saved_nelems & 0xFFFFFF);
    if (!(self->nelems & 0xFF000000) && old_elems) {
        IMemAlloc* fa = g_pMemAlloc_14d40b538_w3kqh2;
        if (!fa) {
            fa = CreateGlobalMemAlloc_140462930_w3kqh2();
            g_pMemAlloc_14d40b538_w3kqh2 = fa;
        }
        reinterpret_cast<void(__fastcall*)(IMemAlloc*, void*)>(fa->vtbl[5])(fa, old_elems);
    }
    reinterpret_cast<u8*>(&self->nelems)[3] = 0;
}
} // namespace ag_u9

// --- Merged from vphysics_ops_19.cpp ---
namespace ag_u10 {
// vphysics / qhull: vertex and vertex-set printing helpers.

namespace QHull3W3K {

struct setelem_t {
    union {
        void* p;
        s32 i;
    };
};

struct setT {
    s32 maxsize;
    u32 pad04;
    setelem_t e[1];
};

struct vertexT {
    u8 pad00[0x10];
    double* point;    // 0x10
    setT* neighbors;  // 0x18
    u8 pad20[0x04];
    u32 id : 24;      // 0x24
    u32 flags : 8;
};

struct facetT {
    u8 pad00[0x6C];
    s32 id;           // 0x6C
};

extern "C" {
void __cdecl qh_fprintf_1401DBCB0_w3kqh3(void* fp, const char* fmt, ...);
s32 __fastcall qh_pointid_14057D980_w3kqh3(double* point);
void __fastcall qh_qsort_1411AC6DC_w3kqh3(void* cmp, void* fp);

extern s32 g_qh_hull_dim_14d410d30_w3kqh3;
extern s32 g_qh_num_points_14d410d38_w3kqh3;
extern double* g_qh_first_point_14d410d40_w3kqh3;
extern double* g_qh_interior_point_14d4114b0_w3kqh3;
extern setT* g_qh_other_points_14d4115f0_w3kqh3;
}

} // namespace QHull3W3K

using namespace QHull3W3K;

// @decomp va=0x1405713a0 size=330 status=cleaned symbol=qh_printvertices_w3k
extern "C" DECOMP_NOINLINE void qh_printvertices_w3k(void* fp, void* cmp, setT* vertices) {
    if (!fp) {
        return;
    }
    qh_qsort_1411AC6DC_w3kqh3(cmp, fp);
    if (vertices) {
        setelem_t* vp = &vertices->e[0];
        vertexT* v;
        while ((v = static_cast<vertexT*>((vp++)->p)) != nullptr) {
            double* point = v->point;
            s32 id;
            if (!point) {
                id = -3;
            } else if (point == g_qh_interior_point_14d4114b0_w3kqh3) {
                id = -2;
            } else if (point >= g_qh_first_point_14d410d40_w3kqh3 &&
                       point < g_qh_first_point_14d410d40_w3kqh3 +
                               g_qh_num_points_14d410d38_w3kqh3 * g_qh_hull_dim_14d410d30_w3kqh3) {
                id = static_cast<s32>(point - g_qh_first_point_14d410d40_w3kqh3) / g_qh_hull_dim_14d410d30_w3kqh3;
            } else {
                setT* other = g_qh_other_points_14d4115f0_w3kqh3;
                s32 rawSize = other->e[other->maxsize].i;
                s32 count = rawSize ? rawSize - 1 : other->maxsize;
                s32 idx = -1;
                if (count <= other->maxsize) {
                    setelem_t* elemp = &other->e[0];
                    for (s32 i = 0; i < count; ++i) {
                        if ((elemp++)->p == point) {
                            idx = i;
                            break;
                        }
                    }
                }
                id = (idx != -1) ? (idx + g_qh_num_points_14d410d38_w3kqh3) : -1;
            }
            qh_fprintf_1401DBCB0_w3kqh3(fp, " p%d (v%d)", id, v->id);
        }
    }
    qh_fprintf_1401DBCB0_w3kqh3(fp, "\n");
}

// @decomp va=0x140571120 size=336 status=cleaned symbol=qh_printvertex_w3k
extern "C" DECOMP_NOINLINE void qh_printvertex_w3k(void* fp, vertexT* vertex) {
    if (!fp) {
        return;
    }
    if (!vertex) {
        qh_fprintf_1401DBCB0_w3kqh3(fp, "  NULLvertex\n");
        return;
    }
    qh_fprintf_1401DBCB0_w3kqh3(fp, "- p%d (v%d):", qh_pointid_14057D980_w3kqh3(vertex->point), vertex->id);
    if (vertex->point) {
        double* p = vertex->point;
        s32 k = g_qh_hull_dim_14d410d30_w3kqh3;
        while (k--) {
            double val = *p++;
            qh_fprintf_1401DBCB0_w3kqh3(fp, " %5.2g", val);
        }
    }
    if (vertex->flags & 0x08) {
        qh_fprintf_1401DBCB0_w3kqh3(fp, " deleted");
    }
    if (vertex->flags & 0x04) {
        qh_fprintf_1401DBCB0_w3kqh3(fp, " ridgedeleted");
    }
    qh_fprintf_1401DBCB0_w3kqh3(fp, "\n");
    if (vertex->neighbors) {
        qh_fprintf_1401DBCB0_w3kqh3(fp, "  neighbors:");
        if (vertex->neighbors) {
            setelem_t* fpElem = &vertex->neighbors->e[0];
            facetT* f;
            while ((f = static_cast<facetT*>((fpElem++)->p)) != nullptr) {
                qh_fprintf_1401DBCB0_w3kqh3(fp, " f%d", f->id);
            }
        }
        qh_fprintf_1401DBCB0_w3kqh3(fp, "\n");
    }
}
} // namespace ag_u10

// --- Merged from vphysics_ops_2.cpp ---
namespace ag_u11 {
// Source Engine: process pipe reader stream transfer.

extern "C" {
    void* g_pMemAlloc;              // 0x14d40b538
    void* MemAlloc_Init_p_s4i();    // 0x140462930
}

struct IMemAllocVtbl_p_s4i
{
    u8 pad00[0x28];
    void (*Free)(void*, void*); // +0x28
};
struct IMemAllocObj_p_s4i { IMemAllocVtbl_p_s4i* vtbl; };

struct PipeInnerVtbl_s4i
{
    u8 pad00[0x10];
    bool (*IsEOF)(void*); // +0x10
};
struct PipeInner_s4i { PipeInnerVtbl_s4i* vtbl; };

struct PipeVtbl_s4i
{
    s64 (*GetAvailable)(void*);             // +0x00
    u8 pad08[0x08];
    void (*ReadChunk)(void*, void*, s64);   // +0x10
};

struct CProcessPipeReadObj_s4i
{
    PipeVtbl_s4i* vtbl;     // +0x00
    PipeInner_s4i* inner;   // +0x08
};

struct PipeChunkBuf_s4i
{
    void* mem;      // +0x00
    s64 alloc;      // +0x08
    s64 grow;       // +0x10
    s64 extra;      // +0x18
};

extern "C" {
    void PipeOut_Ensure_s4i(PipeChunkBuf_s4i* dst, s64 need);                   // 0x1401c8320
    void PipeOut_Append_s4i(PipeChunkBuf_s4i* dst, PipeChunkBuf_s4i* src);      // 0x14047fb90
    void Pipe_WaitData_s4i(CProcessPipeReadObj_s4i* self);                      // 0x14059ebe0
}

// @decomp va=0x14059e8e0 symbol=CProcessPipeRead_Read status=cleaned name=CProcessPipeRead::Read subsys=physics
extern "C" DECOMP_NOINLINE void CProcessPipeRead_Read(CProcessPipeReadObj_s4i* self, PipeChunkBuf_s4i* dst, s64 count)
{
    dst->extra = 0;
    s64 alloc = dst->alloc;
    if (alloc < 0)
    {
        PipeOut_Ensure_s4i(dst, -alloc);
        if (dst->alloc < 0)
            dst->extra = dst->alloc;
    }

    while (count > 0)
    {
        s64 avail = self->vtbl->GetAvailable(self);
        if (avail == 0)
        {
            if (self->inner->vtbl->IsEOF(self->inner))
                break;
            Pipe_WaitData_s4i(self);
        }
        else
        {
            s64 n = (count < avail) ? count : avail;
            PipeChunkBuf_s4i tmp;
            tmp.mem = nullptr;
            tmp.alloc = 0;
            tmp.grow = 0;
            tmp.extra = 0;
            self->vtbl->ReadChunk(self, &tmp, n);
            PipeOut_Append_s4i(dst, &tmp);
            count -= n;
            tmp.extra = 0;
            if (tmp.grow >= 0 && tmp.mem)
            {
                IMemAllocObj_p_s4i* ma = (IMemAllocObj_p_s4i*)g_pMemAlloc;
                if (!ma)
                {
                    ma = (IMemAllocObj_p_s4i*)MemAlloc_Init_p_s4i();
                    g_pMemAlloc = ma;
                }
                ma->vtbl->Free(ma, tmp.mem);
            }
        }
    }
}
} // namespace ag_u11

// --- Merged from vphysics_ops_20.cpp ---
namespace ag_u12 {
// vphysics / qhull: qh_vertexneighbors.

namespace QHullVNW3K {

struct setelem_t {
    union {
        void* p;
        s32 i;
    };
};

struct setT {
    s32 maxsize;
    u32 pad04;
    setelem_t e[1];
};

struct vertexT {
    u8 pad00[0x18];
    setT* neighbors;  // 0x18
    s32 visitid;      // 0x20
};

struct facetT {
    u8 pad00[0x38];
    facetT* next;     // 0x38
    setT* vertices;   // 0x40
    u8 pad48[0x28];
    u32 flags70;      // 0x70
};

extern "C" {
void __cdecl qh_fprintf_1401DBCB0_w3kvn(void* fp, const char* fmt, ...);
setT* __fastcall qh_setnew_1405841B0_w3kvn(s32 size);
void __fastcall qh_setlarger_1405840D0_w3kvn(setT** setp);

extern s32 g_qh_VERTEXneighbors_14d411164_w3kvn;
extern s32 g_qh_IStracing_14d410b54_w3kvn;
extern void* g_qh_fout_14d4114a8_w3kvn;
extern s32 g_qh_visit_id_14d4115cc_w3kvn;
extern facetT* g_qh_facet_list_14d4114c8_w3kvn;
extern s32 g_qh_hull_dim_14d410d30_w3kvn;
}

} // namespace QHullVNW3K

using namespace QHullVNW3K;

// @decomp va=0x140583970 size=318 status=cleaned symbol=qh_vertexneighbors_w3k
extern "C" DECOMP_NOINLINE void qh_vertexneighbors_w3k() {
    if (g_qh_VERTEXneighbors_14d411164_w3kvn) {
        return;
    }
    if (g_qh_IStracing_14d410b54_w3kvn >= 1) {
        qh_fprintf_1401DBCB0_w3kvn(
            g_qh_fout_14d4114a8_w3kvn,
            "qh_vertexneighbors: determining neighboring facets for each vertex\n");
    }
    g_qh_visit_id_14d4115cc_w3kvn++;
    for (facetT* facet = g_qh_facet_list_14d4114c8_w3kvn; facet && facet->next; facet = facet->next) {
        if (!(facet->flags70 & 0x400)) {
            if (facet->vertices) {
                setelem_t* vp = &facet->vertices->e[0];
                vertexT* v;
                while ((v = static_cast<vertexT*>((vp++)->p)) != nullptr) {
                    if (v->visitid != g_qh_visit_id_14d4115cc_w3kvn) {
                        v->visitid = g_qh_visit_id_14d4115cc_w3kvn;
                        v->neighbors = qh_setnew_1405841B0_w3kvn(g_qh_hull_dim_14d410d30_w3kvn);
                    }
                    s32* sizep;
                    if (!v->neighbors ||
                        *(sizep = &v->neighbors->e[v->neighbors->maxsize].i) == 0) {
                        qh_setlarger_1405840D0_w3kvn(&v->neighbors);
                        sizep = &v->neighbors->e[v->neighbors->maxsize].i;
                    }
                    setT* set = v->neighbors;
                    s32 size = *sizep;
                    set->e[size - 1].p = facet;
                    (*sizep)++;
                    set->e[size].p = nullptr;
                }
            }
        }
    }
    g_qh_VERTEXneighbors_14d411164_w3kvn = 1;
}
} // namespace ag_u12

// --- Merged from vphysics_ops_21.cpp ---
namespace ag_u13 {
// vphysics / qhull: qset.c element removal helper.

namespace Qhull583W3K {

struct setelem_t {
    union {
        void* p;
        s32 i;
    };
};

struct setT {
    s32 maxsize;
    u32 pad04;
    setelem_t e[1];
};

} // namespace Qhull583W3K

using namespace Qhull583W3K;

// @decomp va=0x140583ea0 size=76 status=cleaned symbol=qh_setdellast_w3k
extern "C" DECOMP_NOINLINE void* qh_setdellast_w3k(setT* set) {
    if (!set || !set->e[0].p) {
        return nullptr;
    }
    s32 maxsize = set->maxsize;
    s32 setsize = set->e[maxsize].i;
    void* lastelem;
    if (setsize) {
        lastelem = set->e[setsize - 2].p;
        set->e[setsize - 2].p = nullptr;
        set->e[maxsize].i--;
    } else {
        lastelem = set->e[maxsize - 1].p;
        set->e[maxsize - 1].p = nullptr;
        set->e[maxsize].i = maxsize;
    }
    return lastelem;
}
} // namespace ag_u13

// --- Merged from vphysics_ops_22.cpp ---
namespace ag_u14 {
// vphysics / qhull: qh_setcompact (with noreturn qh_errexit).

namespace Qhull583NrW3K {

struct setelem_t {
    union {
        void* p;
        s32 i;
    };
};

struct setT {
    s32 maxsize;
    u32 pad04;
    setelem_t e[1];
};

extern "C" {
extern void* g_qh_ferr_14d4116d0_w3k583n;
void __cdecl qh_fprintf_err_14058a1c0_w3k583n(const char* fmt, ...);
void __fastcall qh_setprint_140584480_w3k583n(void* fp, const char* str, setT* set);
__declspec(noreturn) void __fastcall qh_errexit_140588280_w3k583n(s32 exitcode, void* facet, void* ridge);
}

} // namespace Qhull583NrW3K

using namespace Qhull583NrW3K;

// @decomp va=0x140583d10 size=175 status=cleaned symbol=qh_setcompact_w3k
extern "C" DECOMP_NOINLINE void qh_setcompact_w3k(setT* set) {
    if (!set) {
        return;
    }
    setelem_t* start = &set->e[0];
    setelem_t* elemp = start;
    setelem_t* destp = start;
    s32 maxsize = set->maxsize;
    s32 raw = set->e[maxsize].i;
    setelem_t* endp = start + (raw ? raw - 1 : maxsize);
    while (true) {
        void* p = elemp->p;
        setelem_t* next = destp + 1;
        elemp++;
        destp->p = p;
        if (!p && elemp > endp) {
            break;
        }
        destp = p ? next : destp;
    }
    s32 newsize = static_cast<s32>(destp - start);
    if (newsize < 0 || newsize > set->maxsize) {
        qh_fprintf_err_14058a1c0_w3k583n(
            "qhull internal error (qh_settruncate): size %d out of bounds for set:\n", newsize);
        qh_setprint_140584480_w3k583n(g_qh_ferr_14d4116d0_w3k583n, "", set);
        qh_errexit_140588280_w3k583n(5, nullptr, nullptr);
    }
    set->e[set->maxsize].i = newsize + 1;
    set->e[newsize].p = nullptr;
}
} // namespace ag_u14

// --- Merged from vphysics_ops_23.cpp ---
namespace ag_u15 {
// vphysics: animated texture proxy init and IVP hash table lookup.

namespace PhysIvpW3L {

struct IMaterial {
    void** vtbl;
    FORCEINLINE s32 FindVarIndex(const char* name, s32 flags, s32 unk) {
        return reinterpret_cast<s32(__fastcall*)(IMaterial*, const char*, s32, s32)>(vtbl[0x318 / 8])(this, name, flags, unk);
    }
};

struct CAnimatedTextureProxy {
    void** vtbl;        // 0x00
    IMaterial* m_pMat;  // 0x08
    s16 m_nVar;         // 0x10
    s16 m_nFrameVar;    // 0x12
    float m_flRate;     // 0x14
    u8 m_bWrap;         // 0x18
};

struct IVP_Hash_Elem {
    IVP_Hash_Elem* next;  // 0x00
    void* elem;           // 0x08
    u8 key[1];            // 0x10
};

struct IVP_Hash {
    s32 size_key;           // 0x00
    u32 pad04;
    void* not_found_value;  // 0x08
    IVP_Hash_Elem** elems;  // 0x10
};

extern "C" {
const char* __fastcall KV_GetString_140474AE0_w3l(void* kv, const char* key, const char* def);
float __fastcall KV_GetFloat_140474A20_w3l(void* kv, const char* key, float def);
s32 __fastcall KV_GetInt_1404748F0_w3l(void* kv, const char* key, s32 def);
s32 __fastcall IVP_Hash_calc_index_140589870_w3li(IVP_Hash* self, const void* key);
}

} // namespace PhysIvpW3L

using namespace PhysIvpW3L;

// @decomp va=0x1405b47f0 size=235 status=cleaned symbol=CAnimatedTextureProxy_Init_w3l
extern "C" DECOMP_NOINLINE bool CAnimatedTextureProxy_Init_w3l(CAnimatedTextureProxy* self, IMaterial* pMaterial, void* pKeyValues) {
    const char* texVarName = KV_GetString_140474AE0_w3l(pKeyValues, "animatedTextureVar", "");
    if (!texVarName) {
        return false;
    }
    self->m_nVar = static_cast<s16>(pMaterial->FindVarIndex(texVarName, 8, 0));
    if (self->m_nVar == -1) {
        return false;
    }
    const char* frameVarName = KV_GetString_140474AE0_w3l(pKeyValues, "animatedTextureFrameNumVar", "");
    if (!frameVarName) {
        return false;
    }
    self->m_nFrameVar = static_cast<s16>(pMaterial->FindVarIndex(frameVarName, 0, 0));
    if (self->m_nFrameVar == -1) {
        return false;
    }
    self->m_pMat = pMaterial;
    self->m_flRate = KV_GetFloat_140474A20_w3l(pKeyValues, "animatedTextureFrameRate", 15.0f);
    self->m_bWrap = KV_GetInt_1404748F0_w3l(pKeyValues, "animationNoWrap", 0) == 0;
    return true;
}

// @decomp va=0x140589a20 size=127 status=cleaned symbol=IVP_Hash_find_elem_w3l
extern "C" DECOMP_NOINLINE void* IVP_Hash_find_elem_w3l(IVP_Hash* self, const void* key) {
    s32 idx = IVP_Hash_calc_index_140589870_w3li(self, key);
    IVP_Hash_Elem* e = self->elems[idx];
    while (e) {
        if (memcmp(e->key, key, self->size_key) == 0) {
            break;
        }
        e = e->next;
    }
    if (e) {
        return e->elem;
    }
    return self->not_found_value;
}
} // namespace ag_u15

// --- Merged from vphysics_ops_24.cpp ---
namespace ag_u16 {
// Source Engine: Surface cursor bounds check helper.

struct Surface_w6cps { void (**vtable)(); };

struct MatSurface_w6cps
{
    u8 pad00[0x10280];
    u8 hasCustomSize;
    u8 pad10281[3];
    s32 customW;
    s32 customH;
};

extern "C" {
    extern Surface_w6cps* g_pInput_14d40b380;
    extern Surface_w6cps* g_pScreen_14d40b320;
}

// @decomp va=0x140548ec0 symbol=CMatSystemSurface_vfunc124_548ec0 status=cleaned name=CMatSystemSurface::vfunc_124 subsys=physics
extern "C" DECOMP_NOINLINE bool CMatSystemSurface_vfunc124_548ec0(MatSurface_w6cps* self)
{
    s32 x, y;
    typedef void (*GetFn)(Surface_w6cps*, s32*, s32*);
    reinterpret_cast<GetFn>(g_pInput_14d40b380->vtable[0x120 / 8])(g_pInput_14d40b380, &x, &y);
    s32 w, h;
    if (self->hasCustomSize)
    {
        w = self->customW;
        h = self->customH;
    }
    else
    {
        // Slot order matches original frame layout; swap restores (w, h) to match (arg2, arg3).
        reinterpret_cast<GetFn>(g_pScreen_14d40b320->vtable[0x1c8 / 8])(g_pScreen_14d40b320, &h, &w);
        s32 t = w;
        w = h;
        h = t;
    }
    return x >= 0 && x <= w && y >= 0 && y <= h;
}
} // namespace ag_u16

// --- Merged from vphysics_ops_25.cpp ---
namespace ag_u17 {
// Source Engine: Physics entity target position lookup.

struct PhysTargetVtbl
{
    u8 pad00[0x110];
    bool (__fastcall* HasOverride)(void* self, s32 idx); // +0x110
};

struct PhysTargetGlobal
{
    PhysTargetVtbl* vtbl;
};

struct PhysPosEnt
{
    u8 pad00[0x2240];
    u8* pFlags;     // +0x2240
    u8 pad2248[0xc02];
    u8 bUseCached;  // +0x2e4a
    u8 pad2e4b[0x9d];
    f32 pos[3];     // +0x2ee8
};

struct Vec3Copy_5ad580
{
    f32 x, y, z;
};

extern u32 g_PhysFlagOff;             // 0x1423880e0
extern PhysTargetGlobal g_PhysTarget; // 0x1422d0710
extern "C" void __fastcall Ent_GetDefaultPos(PhysPosEnt* ent, f32* out); // 0x140869640

// @decomp va=0x1405ad580 symbol=Phys_GetEntityTargetPos status=cleaned name=Phys_GetEntityTargetPos subsys=physics
extern "C" DECOMP_NOINLINE f32* Phys_GetEntityTargetPos(f32* out, PhysPosEnt* ent)
{
    s32 val = *(s32*)(ent->pFlags + g_PhysFlagOff);
    if ((val == 1 || val == 3) && g_PhysTarget.vtbl->HasOverride(&g_PhysTarget, -1) && ent->bUseCached)
    {
        *(Vec3Copy_5ad580*)out = *(Vec3Copy_5ad580*)ent->pos;
        return out;
    }
    Ent_GetDefaultPos(ent, out);
    return out;
}
} // namespace ag_u17

// --- Merged from vphysics_ops_3.cpp ---
namespace ag_u18 {
// Source Engine: Physics compact BVH/ledge tree builder.

// =============================================================================
// 0x1405534b0: CompactTree_BuildNode (230 B)
// =============================================================================
struct CompactNode_5534b0
{
    s32 rightOffset;  // 0x00
    s32 parentOffset; // 0x04
    s32 f08;          // 0x08
    s32 f0c;          // 0x0c
    s32 f10;          // 0x10
    s32 f14;          // 0x14
    u8 b18;           // 0x18
    u8 b19;           // 0x19
    u8 b1a;           // 0x1a
    u8 b1b;           // 0x1b
};
static_assert(sizeof(CompactNode_5534b0) == 0x1c, "CompactNode_5534b0");

struct SrcNode_5534b0
{
    u8 pad0[0x10];
    s32 f10;                    // 0x10
    s32 f14;                    // 0x14
    s32 f18;                    // 0x18
    s32 pad1c;
    s32 f20;                    // 0x20
    u8 b24;                     // 0x24
    u8 b25;                     // 0x25
    u8 b26;                     // 0x26
    u8 pad27;
    CompactNode_5534b0* parent; // 0x28
    SrcNode_5534b0* left;       // 0x30
    SrcNode_5534b0* right;      // 0x38
};

struct CompactBuilder_5534b0
{
    u8 pad0[0xa8];
    CompactNode_5534b0* cursor; // 0xa8
};

// Recursively serializes a physics tree node into a contiguous relative-offset buffer.
// @decomp va=0x1405534b0 symbol=CompactTree_BuildNode status=cleaned name=sub_1405534b0 subsys=physics
extern "C" DECOMP_NOINLINE CompactNode_5534b0* CompactTree_BuildNode(
    CompactBuilder_5534b0* builder, SrcNode_5534b0* src)
{
    CompactNode_5534b0* dst = builder->cursor++;
    dst->f08 = src->f10;
    dst->f0c = src->f14;
    dst->f10 = src->f18;
    dst->f14 = src->f20;
    dst->b18 = src->b24;
    dst->b19 = src->b25;
    dst->b1a = src->b26;
    dst->b1b = 0;

    CompactNode_5534b0* parent = src->parent;
    if (src->left)
    {
        if (parent)
        {
            dst->parentOffset = (s32)((u8*)parent - (u8*)dst);
            src->parent->parentOffset = (s32)((u8*)dst - (u8*)src->parent);
            src->parent->f08 = (src->parent->f08 & ~3) | 1;
        }
        else
        {
            dst->parentOffset = 0;
        }
        CompactTree_BuildNode(builder, src->left);
        CompactNode_5534b0* right = CompactTree_BuildNode(builder, src->right);
        dst->rightOffset = (s32)((u8*)right - (u8*)dst);
        return dst;
    }
    parent->f08 &= ~3;
    dst->parentOffset = (s32)((u8*)src->parent - (u8*)dst);
    dst->rightOffset = 0;
    return dst;
}
} // namespace ag_u18

// --- Merged from vphysics_ops_4.cpp ---
namespace ag_u19 {
// Source Engine: Physics subsystem case-insensitive hash map lookup.

// =============================================================================
// 0x140597a00: Case-insensitive string hash map lookup (130 B)
// =============================================================================
struct HashVal_597a00
{
    struct Vtbl
    {
        void* pad[0x30 / 8];
        const char* (*GetName)(HashVal_597a00*); // +0x30
    }* vtbl;
};

struct HashNode_597a00
{
    u32 hash;              // +0x00
    u32 pad04;
    HashVal_597a00* val;   // +0x08
    u64 pad10;
    HashNode_597a00* next; // +0x18
};

struct HashMap_597a00
{
    HashNode_597a00** buckets; // +0x00
};

extern "C" {
    u32 HashString_472550(const char* name);             // 0x140472550
    s32 V_stricmp_466d30(const char* a, const char* b);  // 0x140466d30
}

// Finds an entry in the 256-bucket hash map by case-insensitive key name.
// @decomp va=0x140597a00 symbol=PhysHashMap_Find status=cleaned name=sub_140597a00 subsys=physics
extern "C" DECOMP_NOINLINE HashVal_597a00* PhysHashMap_Find(const HashMap_597a00* map, const char* key)
{
    u32 hash = HashString_472550(key);
    HashNode_597a00* node = map->buckets[hash & 0xff];
    while (node)
    {
        if (node->hash == hash && V_stricmp_466d30(key, node->val->vtbl->GetName(node->val)) == 0)
            break;
        node = node->next;
    }
    if (!node || node == (HashNode_597a00*)-1)
        return nullptr;
    return node->val;
}
} // namespace ag_u19
