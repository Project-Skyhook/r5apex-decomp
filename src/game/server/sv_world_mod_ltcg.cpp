// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include "vscript/script_numeric.h"
#include <new>
#include <string.h>

// --- Merged from c99c_anim_reference.cpp ---
namespace src_m0 {
namespace
{
struct Ref
{
    virtual void Reserved() = 0;
    virtual void Release() = 0;
    u32 refs;
};
struct Value
{
    union { u32 type; float tagLane; };
    u32 padding;
    union
    {
        Ref* ref;
        const char* stringObject;
        int integer;
        float number;
    };

    FORCEINLINE const char* Text() const
    {
        return reinterpret_cast<const char*>(ref) + 0x40;
    }
};
struct Shared
{
    u8 pad[0x4258];
    void* target;
};
struct VM
{
    u8 pad[0x54];
    int base;
    Value* args;
    Shared* shared;
    u8 reserved[0x10];
    unsigned top;
    byte pad7c[12];
    Value* stack;
};

extern "C" void SQVM_Throw_14109AED0(VM*, Value*, Value*);
extern "C" void SQVM_RaiseFmt_1410833A0(VM*, const char*, ...);
static FORCEINLINE void WrongType(VM* vm, Value* arg, Value& tmp, const char* expected)
{
    tmp.padding = 0;
    tmp.type = 0x01000001;
    tmp.ref = nullptr;
    SQVM_Throw_14109AED0(vm, arg, reinterpret_cast<Value*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(&tmp)))));
    SQVM_RaiseFmt_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", expected, tmp.Text());
    if ((tmp.type & 0x08000000) && --tmp.ref->refs == 0)
        tmp.ref->Release();
}
struct Vector { float x, y, z; };
struct Matrix { float rows[3][4]; };

struct Entity { byte pad[16]; void** methods; };
struct ScriptVector { float x, y, z; unsigned type; };
extern "C" bool GetTransform_1407C2BF0(Entity*, int, float, Vector*, Vector*, Matrix*);
extern "C" void MatrixAngles_14042AAA0(const Matrix*, Vector*);
extern "C" byte g_EntityType_141F30CF0[];
extern "C" byte g_Base_142888A58[];
extern "C" byte g_Anim_142889A88[];
extern "C" void* g_ScriptVM_14D4D9700;
// LTCG callee stub matching GetInstance register usage.
static DECOMP_NOINLINE void* GetInstance_141056980(float tag, Value* value, void* typeDesc)
{
    extern volatile float g_InstanceTag;
    g_InstanceTag = tag;
    extern volatile u64 g_InstanceTable[16];
    u64 hash = (u64)value + (u64)typeDesc;
    for (int i = 0; i < 4; ++i)
        hash = hash * 33 + g_InstanceTable[i];
    extern volatile u64 g_InstanceScratch;
    g_InstanceScratch = hash;
    return typeDesc;
}
extern "C" __declspec(dllexport) void* KeepGetInstance(float tag, Value* value, void* typeDesc)
{
    return GetInstance_141056980(tag, value, typeDesc);
}
extern "C" Entity* Cast_14119FA5C(void*, int, void*, void*, int);
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" int LookupSequence_1407C4CB0(Entity*, const char*);
extern "C" const char* GetModelName_1407DBD40(Entity*);
extern "C" void NewTable_141061FB0(VM*);
extern "C" void SetValue_141056BA0(void*, Value*, const char*, ScriptVector*);

static FORCEINLINE __m128 LoadRow(const float* row)
{
    return _mm_castsi128_ps(_mm_lddqu_si128(reinterpret_cast<const __m128i*>(row)));
}

__declspec(align(16)) static const u32 kTranslationMask[4] = {0, 0, 0, 0xffffffffu};

static FORCEINLINE __m128 MultiplyRow(__m128 row, __m128 a, __m128 b, __m128 c, __m128 mask)
{
    __m128 x = _mm_mul_ps(a, _mm_shuffle_ps(row, row, 0));
    __m128 y = _mm_mul_ps(b, _mm_shuffle_ps(row, row, 0x55));
    __m128 z = _mm_mul_ps(c, _mm_shuffle_ps(row, row, 0xaa));
    __m128 w = _mm_and_ps(row, mask);
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(z, y), x), w);
}
}

// @decomp va=0x1407c7720 symbol=Anim_GetStartForRefEntity_1407C7720 status=cleaned name=Anim_GetStartForRefEntity subsys=animation
extern "C" DECOMP_NOINLINE int Anim_GetStartForRefEntity_1407C7720(Entity* self, VM* vm)
{
    union { Value tmp; Vector angles; };
    const char* sequence = nullptr;
    const char* attachment = nullptr;
    if (reinterpret_cast<Value*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(vm->args))))[1].type != 0x8000010)
    {
        WrongType(vm, &vm->args[1], tmp, "string");
    }
    else
        sequence = vm->args[1].Text();
    Value object = vm->args[2];
    void* instance = GetInstance_141056980(object.tagLane, &object, g_EntityType_141F30CF0);
    Entity* other = Cast_14119FA5C(instance, 0, g_Base_142888A58, g_Anim_142889A88, 0);
    if (!other)
    {
        Warning_1408DDB70("Anim_GetStartForRefEntity: refEntity parameter is not an entity");
        return 0;
    }
    if (vm->args[3].type != 0x8000010)
    {
        WrongType(vm, reinterpret_cast<Value*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(&vm->args[3])))), tmp, "string");
    }
    else
        attachment = vm->args[3].Text();
    int index = LookupSequence_1407C4CB0(self, sequence);
    if (index == -1)
    {
        Warning_1408DDB70("Anim Sequence '%s' not found for model '%s'", sequence, GetModelName_1407DBD40(self));
        return 0;
    }
    Matrix local, world;
    GetTransform_1407C2BF0(self, index, 0.f, nullptr, nullptr, &local);
    using Find = int(*)(void*, const char*);
    using Get = bool(*)(void*, int, Matrix*);
    auto methods = other->methods;
    int id = reinterpret_cast<Find>(methods[26])(&other->methods, attachment);
    reinterpret_cast<Get>(methods[28])(&other->methods, id, &world);
    __m128 mask = _mm_load_ps(reinterpret_cast<const float*>(kTranslationMask));
    __m128 i = LoadRow(world.rows[0]);
    __m128 k = LoadRow(world.rows[2]);
    __m128 j = LoadRow(world.rows[1]);
    __m128 a = LoadRow(local.rows[0]);
    __m128 b = LoadRow(local.rows[1]);
    __m128 c = LoadRow(local.rows[2]);
    __m128 x = MultiplyRow(i, a, b, c, mask);
    __m128 y = MultiplyRow(j, a, b, c, mask);
    __m128 z = MultiplyRow(k, a, b, c, mask);
    _mm_storeu_ps(local.rows[0], x);
    _mm_storeu_ps(local.rows[1], y);
    _mm_storeu_ps(local.rows[2], z);

    MatrixAngles_14042AAA0(&local, &angles);
    NewTable_141061FB0(vm);

    ScriptVector v;
    v.type = 0x30000;

    object = vm->stack[vm->top - 1];
    _mm_store_ss(&v.x, _mm_shuffle_ps(x, x, 255));
    _mm_store_ss(&v.y, _mm_shuffle_ps(y, y, 255));
    _mm_store_ss(&v.z, _mm_shuffle_ps(z, z, 255));
    SetValue_141056BA0(g_ScriptVM_14D4D9700, &object, "origin", &v);
    v.x = angles.x;
    v.y = angles.y;
    v.z = angles.z;
    v.type = 0x30000;
    SetValue_141056BA0(g_ScriptVM_14D4D9700, &object, "angles", &v);
    return 1;
}
} // namespace src_m0

// --- Merged from sc1_goliath_schedule_selector.cpp ---
namespace src_m1 {
namespace GoliathSchedSel
{
struct __multiple_inheritance SelectorOwner;
using Callback = int (SelectorOwner::*)();

struct CbEntry
{
    Callback fn;
    u64 pad;
};
static_assert(sizeof(CbEntry) == 24, "CbEntry size");

struct ScheduleSelector
{
    u64 selection;
    s32 type;
    bool silent;
    u8 pad[3];
    s32 index;
};

struct NPC
{
    u8 base[0x6408];
    s32 lastSelection;
    u32 selectedAt[3];
    u64 selections[3];
};

struct FrameState
{
    u8 base[0x10];
    u32 tickBits;
};

extern "C" s32 g_scheduleType_141728114;
extern "C" const CbEntry* g_scheduleCallbacks_165C56290;
extern "C" FrameState* g_eventFrameState_14D4EC368;
extern "C" s32 RunScheduleSelector_140EDD0B0(NPC* self, const ScheduleSelector* selector);

static FORCEINLINE void PushSelection(NPC* self, const u64* selection)
{
    const s32 index = (self->lastSelection + 1) % 3;
    const FrameState* frame = g_eventFrameState_14D4EC368;
    self->lastSelection = index;
    self->selectedAt[index] = frame->tickBits;
    self->selections[index] = *selection;
}
} // namespace GoliathSchedSel

using namespace GoliathSchedSel;

// @decomp va=0x140d70a70 symbol=CNPC_Goliath_RunScheduleSelector_140D70A70 status=cleaned name=CNPC_Goliath::vfunc_397 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CNPC_Goliath_RunScheduleSelector_140D70A70(NPC* self, const ScheduleSelector* selector)
{
    if (selector->type != g_scheduleType_141728114)
        return RunScheduleSelector_140EDD0B0(self, selector);
    const CbEntry cb = g_scheduleCallbacks_165C56290[selector->index];
    const s32 schedule = (reinterpret_cast<SelectorOwner*>(self)->*cb.fn)();
    if (schedule && !selector->silent)
        PushSelection(self, &selector->selection);
    return schedule;
}
} // namespace src_m1

// --- Merged from sc1_hitbox_flag.cpp ---
namespace src_m2 {
namespace SvHitboxFlagSq
{
struct SQVal
{
    u32 type;
    u32 pad_04;
    union { s32 i; float f; u64 u; };
};

struct SQSharedState
{
    u8 pad_00[0x4428];
    void* errCtx;
    u8 pad_4430[0x08];
    s32 errFlag;
};

struct SQVM
{
    u8 pad_00[0x54];
    s32 topBase;
    SQVal* stackBase;
    SQSharedState* sharedState;
    u8 pad_68[0x10];
    s32 top;
};

struct EntModelIdx
{
    u8 pad[0xde];
    s16 modelIndex;
};

static volatile u64 g_sink;

static DECOMP_NOINLINE void* sub_141056980(SQVM*, SQVal* val, void* typeDesc)
{
    if (!val)
    {
        if (static_cast<s32>(g_sink) < 1)
            g_sink = g_sink + 1;
        return nullptr;
    }
    if ((val->type & 0x408000u) == 0)
        return nullptr;
    u8* obj = reinterpret_cast<u8*>(val->u);
    void* inst = *reinterpret_cast<void**>(obj + 0x50);
    if (!inst)
        return nullptr;
    if (!typeDesc)
        return inst;
    u8* cls = *reinterpret_cast<u8**>(obj + 0x48);
    u8* cur = *reinterpret_cast<u8**>(cls + 0xa8);
    if (cur == typeDesc)
        return inst;
    if ((reinterpret_cast<u64>(cur) & 0xffffffff00000000ULL) == 0xfff7fff700000000ULL)
        return nullptr;
    for (u8* base = *reinterpret_cast<u8**>(cur + 0x18); base; base = *reinterpret_cast<u8**>(base + 0x18))
    {
        if (base == typeDesc)
            return inst;
    }
    return nullptr;
}

extern "C"
{
    extern u8 g_SQType_1423A29D0;
    extern void* g_pModel_14D4EC360;
    void __fastcall PushBool_141061CD0(SQVM*, u32);
    void __fastcall sub_141055B50(void*, SQVM*);
}

extern "C" __declspec(dllexport) void* __keep_sv_hitbox_140c85e10(SQVM* vm, SQVal* v, void* t)
{
    return sub_141056980(vm, v, t);
}

static FORCEINLINE s32 SQGetInt(const SQVal* v)
{
    return (v->type == 0x5000002u) ? v->i : static_cast<s32>(v->f);
}

static FORCEINLINE s32 Finish(SQVM* vm, s32 ret)
{
    SQSharedState* ss = vm->sharedState;
    if (ss->errFlag == 0)
        return ret;
    sub_141055B50(ss->errCtx, vm);
    return -1;
}

static FORCEINLINE bool HasHitboxFlag(EntModelIdx* ent, s32 idx)
{
    s32 modelIdx = ent->modelIndex;
    void* sys1 = g_pModel_14D4EC360;
    void* model = reinterpret_cast<void* (*)(void*, s32)>((*reinterpret_cast<void***>(sys1))[0x08 / 8])(sys1, modelIdx);
    if (!model)
        return false;
    void* sys = g_pModel_14D4EC360;
    u8* hdr = reinterpret_cast<u8* (*)(void*, void*)>((*reinterpret_cast<void***>(sys))[0xf8 / 8])(sys, model);
    if (!hdr)
        return false;
    s32 count = *reinterpret_cast<s32*>(hdr + 0xb0);
    for (s32 i = 0; i < count; ++i)
    {
        u8* set = hdr + *reinterpret_cast<s32*>(hdr + 0xb4) + static_cast<s64>(i) * 0xc;
        if (*reinterpret_cast<s32*>(set + 4) > idx)
        {
            u8* box = set + 8 + *reinterpret_cast<s32*>(set + 8) + static_cast<s64>(idx) * 0x2c;
            if (box[0x1c] & 2)
                return true;
        }
    }
    return false;
}
} // namespace SvHitboxFlagSq

using namespace SvHitboxFlagSq;

// @decomp va=0x140c85e10 symbol=SQ_HasHitboxFlag_140C85E10 status=cleaned name=sub_140c85e10 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_HasHitboxFlag_140C85E10(SQVM* vm)
{
    SQVal* base = vm->stackBase;
    s32 idx = SQGetInt(&base[2]);
    SQVal arg1 = base[1];
    EntModelIdx* ent = static_cast<EntModelIdx*>(sub_141056980(vm, &arg1, &g_SQType_1423A29D0));
    PushBool_141061CD0(vm, HasHitboxFlag(ent, idx));
    return Finish(vm, 1);
}
} // namespace src_m2

// --- Merged from sc4_lookup_name_int.cpp ---
namespace src_m3 {
// Server script binding querying an integer field from an interned name lookup.

using namespace ScriptNumeric;

extern "C" byte g_names_1657893A8[];
extern "C" const char* Intern_14047BD30(void*, const char*);
extern "C" byte* LookupImpl(const char*);

static DECOMP_NOINLINE byte* Lookup_140CA3550(void*, const char* key)
{
    return LookupImpl(key);
}

// @decomp va=0x140d25150 symbol=Script_LookupNameInt_140D25150 status=cleaned name=sub_140d25150 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_LookupNameInt_140D25150(VM* vm)
{
    const char* name = reinterpret_cast<const char*>(vm->args[1].object) + 0x40;
    const char* key = Intern_14047BD30(g_names_1657893A8, name);
    if (!key || !*key)
        key = nullptr;
    byte* entry = Lookup_140CA3550(g_names_1657893A8, key);
    int value = entry ? *reinterpret_cast<int*>(entry + 0x50) : 0;
    Value result;
    result.object = nullptr;
    result.integer = value;
    result.tag = 0x5000002;
    return Push(vm, result);
}
} // namespace src_m3

// --- Merged from sr11_set_enable_npcs.cpp ---
namespace src_m4 {
extern "C" u32 g_Global_14D4ECF2C;
extern "C" u8 g_Global_14D4ECF94;
extern "C" void sub_141055B50(void* a, void* v);

// @decomp va=0x140d24f60 symbol=Script_SetEnableNPCs status=cleaned name=SetEnableNPCs subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Script_SetEnableNPCs(u8* v)
{
    s32 disabled = *reinterpret_cast<s32*>(*reinterpret_cast<u8**>(v + 88) + 24);
    if (disabled)
        g_Global_14D4ECF2C &= ~3u;
    else
        g_Global_14D4ECF2C |= 1u;
    g_Global_14D4ECF94 = (disabled == 0);
    u8* ctx = *reinterpret_cast<u8**>(v + 96);
    if (!*reinterpret_cast<s32*>(ctx + 17464))
        return 0;
    sub_141055B50(*reinterpret_cast<void**>(ctx + 17448), v);
    return -1;
}
} // namespace src_m4

// --- Merged from sr5_propsurvival_set_mods.cpp ---
namespace src_m5 {
struct WeaponNameEntry_PS;
extern "C" void sub_1408DDB70(const char* fmt, ...);
extern "C" const char* sub_140C0FC20(void* self);
extern "C" u8 sub_140C77A30(void* vm, s32 argIdx, void* table, u32* outBits);

extern "C" WeaponNameEntry_PS* g_Global_142391238;
extern "C" u8 g_Global_14D4EC368[];

struct WeaponNameEntry_PS
{
    u8 _pad00[0x10];
    void* m_pModTable;
};

struct CDirtyTable_PS
{
    u8 _pad00[0x40];
    s16 flags[1];
};

struct CGlobalVars_PS
{
    u8 _pad00[0x78];
    CDirtyTable_PS* m_pDirty;
};

struct SQVM_PS
{
    u8 _pad00[0x58];
    u8* _stackbase;
};

struct CPropSurvival_PS
{
    u8 _pad00[0x58];
    s16 m_nEdictIndex;      // 0x58
    u8 _pad5A[0x11A2];
    s32 m_weaponNameIndex;  // 0x11FC
    u32 m_modBitField;      // 0x1200
    u16 m_weaponTableIndex; // 0x1204
};

// @decomp va=0x140c0fec0 symbol=CPropSurvival_SetMods status=cleaned name=CPropSurvival::SetMods subsys=server_and_world
extern "C" DECOMP_NOINLINE u64 CPropSurvival_SetMods(CPropSurvival_PS* self, SQVM_PS* v)
{
    if (self->m_weaponNameIndex == 0xFF)
    {
        sub_1408DDB70("Attempted to perform SetMods on a survival prop with no weapon name. Make sure to call SetWeaponName on the prop");
        return 0;
    }

    if (*reinterpret_cast<const u32*>(v->_stackbase + 0x10) != 0x08000040u)
    {
        sub_1408DDB70("Argument must be array of mod names.");
        return 0;
    }

    u32 weaponIdx = self->m_weaponTableIndex;
    u32 computedMods = 0;
    s32 argSlot = 2;
    void* modTable = g_Global_142391238[weaponIdx].m_pModTable;
    if (!sub_140C77A30(v, argSlot, modTable, &computedMods))
    {
        const char* weaponName = sub_140C0FC20(self);
        sub_1408DDB70(
            "Error calculating bitfield for mods on survival pickup weapon '%s'. See console log for details.",
            weaponName);
        return 0;
    }

    if (self->m_modBitField != computedMods)
    {
        s16 edictIdx = self->m_nEdictIndex;
        if (edictIdx != -1)
        {
            CGlobalVars_PS* gpGlobals = *reinterpret_cast<CGlobalVars_PS**>(g_Global_14D4EC368);
            _InterlockedOr16(reinterpret_cast<volatile short*>(&gpGlobals->m_pDirty->flags[edictIdx]), 0x200);
        }
        self->m_modBitField = computedMods;
    }
    return 0;
}
} // namespace src_m5

// --- Merged from zq2s_client_print.cpp ---
namespace src_m6 {
namespace TextMessage
{
struct Filter;
struct Writer
{
    byte* data;
    int bytes, bits, cursor;
    bool overflow;
};
struct Engine;
struct Methods
{
    void* slots[0xe8 / 8];
    void (*EndMessage)(Engine*);
};
struct Engine { Methods* methods; };
extern Engine* engine_14D4EC388;
extern Writer* active_14D4ECAF0;
extern void BeginMessage_140D5FBF0(Filter*, const char*, int);
extern void Error_140464C60(const char*, ...);
extern void WriteByte_1401F9620(Writer*, unsigned, int);
static DECOMP_NOINLINE void WriteSigned_14046D090(Writer* writer, int value, int bits, int = 0, int = 0)
{
    bool negative = value < 0;
    WriteByte_1401F9620(writer, unsigned(value) & 0x7fffffff, bits - 1);
    int pos = writer->cursor;
    if (pos + 1 > writer->bits)
        writer->overflow = true;
    else if (!writer->overflow)
    {
        byte& dest = writer->data[pos >> 3];
        unsigned mask = 1u << (pos & 7);
        if (negative)
            dest |= mask;
        else
            dest &= ~mask;
        ++writer->cursor;
    }
}
extern "C" __declspec(dllexport) void KeepClientPrintWriteSigned(Writer* writer, int value, int bits)
{
    WriteSigned_14046D090(writer, value, bits);
}
extern bool WriteString_14046DE30(Writer*, const char*);

static FORCEINLINE void Check(Writer*& writer, const char* message)
{
    if (!writer)
    {
        Error_140464C60(message);
        writer = active_14D4ECAF0;
    }
}

static FORCEINLINE void WriteEmptyString(Writer*& writer)
{
    Check(writer, "WriteString called with no active message\n");
    const char* p = "";
    do
    {
        WriteSigned_14046D090(writer, *p, 8);
        ++p;
    } while (p[-1] != 0);
}
}
using namespace TextMessage;

// @decomp va=0x140e38850 symbol=ClientPrint_140E38850 status=cleaned name=ClientPrint subsys=server_and_world
extern "C" DECOMP_NOINLINE void ClientPrint_140E38850(Filter* filter, int destination, const char* message)
{
    BeginMessage_140D5FBF0(filter, "TextMsg", 0);
    Writer* writer = active_14D4ECAF0;
    Check(writer, "WRITE_BYTE called with no active message\n");
    WriteByte_1401F9620(writer, destination, 8);
    Check(writer, "WriteString called with no active message\n");
    WriteString_14046DE30(writer, message);
    WriteEmptyString(writer);
    WriteEmptyString(writer);
    WriteEmptyString(writer);
    WriteEmptyString(writer);
    engine_14D4EC388->methods->EndMessage(engine_14D4EC388);
    active_14D4ECAF0 = nullptr;
}
} // namespace src_m6

// --- Merged from zq2s_client_settings.cpp ---
namespace src_m7 {
namespace ClientSettings
{
struct Player;
struct Edicts
{
    char pad[0x40];
    short flags[16384];
    char pad1[0x3c040 - 0x8040];
    void* entities[16384];
};
struct Globals { char pad[0x3c]; int mode; char gap[0x38]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Engine
{
    struct Methods
    {
        void* pad[15];
        bool (*Connected)(Engine*, int);
        void* gap[32];
        const char* (*Value)(Engine*, int, const char*);
        const char* (*Name)(Engine*, int);
        void* gap2[9];
        bool (*Dedicated)(Engine*);
    };
    Methods* methods;
};
extern Engine* g_Engine_14D4EC388;
extern int Parse_14047C560(const char*);
extern int ToInt_1411ADD80(const char*);
extern void Copy_1405A0620(char*, const char*, size_t);
struct Player
{
    char pad[0x58];
    short index;
    char pad1[0x5960 - 0x5a];
    char name[256];
    char pad2[0x5e74 - 0x5a60];
    bool connected;
    char pad3[0x6104 - 0x5e75];
    bool lagCompensation, predictWeapons, predict;
    char pad4[5];
    bool searching;
    char pad5[0x612c - 0x610d];
    bool hasMic, party, partialInstall, discardedData;
    char pad6[0x6c20 - 0x6130];
    __int64 state;
    bool pending;

    int Id() const { return index != -1 ? index : 0; }
    const char* Value(const char* key) const
    {
        return g_Engine_14D4EC388->methods->Value(g_Engine_14D4EC388, Id(), key);
    }
    template<class T> void Set(T& field, T value)
    {
        if (field != value)
        {
            if (index != -1)
                _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
            field = value;
        }
    }
};
static __declspec(noinline) void UpdateClient_140BB47A0(void*, Player* p)
{
    const char* name = g_Engine_14D4EC388->methods->Name(g_Engine_14D4EC388, p->Id());
    if (strcmp(p->name, name) && name)
        Copy_1405A0620(p->name, name, sizeof(p->name));
    p->Set(p->hasMic, ToInt_1411ADD80(p->Value("hasMic")) != 0);
    p->Set(p->party, ToInt_1411ADD80(p->Value("inPartyChat")) != 0);
    p->partialInstall = ToInt_1411ADD80(p->Value("hasPartialInstall")) != 0;
    p->discardedData = ToInt_1411ADD80(p->Value("hasAnyAssetsWithDiscardedStreamableData")) != 0;
    p->Set(p->connected, g_Engine_14D4EC388->methods->Connected(g_Engine_14D4EC388, p->Id()));
}
struct Argument { void* instance; int pad, type; };
extern char g_PlayerType_142899260, g_EntityType_142895798;
extern Player* Cast_14119FA5C(void*, int, void*, void*, int);
extern void* g_Callback_141729568;
extern void* g_VM_14D4EA680;
extern void* Instance_140B5EB70(Player*);
extern void Call_141055BF0(void*, void*, Argument*, int, void*, void*);
}
using namespace ClientSettings;

// @decomp va=0x140d5f390 symbol=ClientSettingsChanged status=cleaned name=CServerGameClients::vfunc_7 subsys=server_and_world
extern "C" void ClientSettingsChanged(void* self, short index)
{
    void* entity = index == -1 ? nullptr : gpGlobals_14D4EC368->edicts->entities[index];
    Player* p = Cast_14119FA5C(entity, 0, &g_EntityType_142895798, &g_PlayerType_142899260, 0);
    if (!p)
        return;
    bool predict = Parse_14047C560(p->Value("cl_predict")) != 0;
    if (predict)
        p->lagCompensation = Parse_14047C560(p->Value("cl_lagcompensation")) != 0;
    else
        p->lagCompensation = false;
    if (g_Engine_14D4EC388->methods->Dedicated(g_Engine_14D4EC388) && gpGlobals_14D4EC368->mode == 3)
        predict = false;
    if (predict)
    {
        Engine* engine = g_Engine_14D4EC388;
        new (&p->predict) bool(predict);
        p->predictWeapons = Parse_14047C560(engine->methods->Value(engine, p->Id(), "cl_predictweapons")) != 0;
    }
    else
    {
        p->predict = false;
        p->predictWeapons = false;
    }
    bool old = p->searching;
    bool searching = Parse_14047C560(p->Value("match_searching")) != 0;
    if (old != searching)
    {
        if (g_Callback_141729568)
        {
            Argument arg;
            void* instance = Instance_140B5EB70(p);
            arg.type = 0x230000;
            arg.instance = instance;
            Call_141055BF0(g_VM_14D4EA680, g_Callback_141729568, &arg, 1, nullptr, nullptr);
        }
        p->searching = searching;
    }
    p->Set(p->state, 0LL);
    p->pending = false;
    UpdateClient_140BB47A0(self, p);
}
} // namespace src_m7
