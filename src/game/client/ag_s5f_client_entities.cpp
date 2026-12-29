// Source Engine client entities: movement helpers, UI/VGUI panel routines, script bindings, and resource management (200-399 B).
#include "vscript/script_numeric.h"
#include <emmintrin.h>
#include <intrin.h>
#include <string.h>
#include <xmmintrin.h>

namespace
{
struct Vec3
{
    float x, y, z;
};

struct GlobalVarsLike
{
    u8 pad_00[0x10];
    u32 m_curTimeBits;       // +0x10
};

struct MemAllocVtbl
{
    u8 pad_00[0x08];
    void* (*Alloc)(void* self, size_t sz);
};

struct MemAlloc
{
    MemAllocVtbl* vtbl;
};

struct SQObject
{
    u32 m_type;              // +0x00
    u32 m_pad;               // +0x04
    union
    {
        s32 m_int;
        float m_float;
        u64 m_u64;
        void* m_ptr;
    };
};

struct SQSharedState
{
    u8 pad_00[0x4428];
    void* m_pErrHandler4428; // +0x4428
    u8 pad_4430[0x08];
    s32 m_errState4438;      // +0x4438
};

struct SQVM
{
    u8 pad_00[0x58];
    SQObject* m_pStack58;    // +0x58
    SQSharedState* m_pSS60;  // +0x60
};

struct RngSysVtbl
{
    u8 pad_00[0x18];
    s32 (*RandomInt)(void* self, s32 minVal, s32 maxVal);
};

struct RngSys
{
    RngSysVtbl* vtbl;
};

// --- ScriptMover_MoveTo_1408903A0 ---
struct ScriptMoverVtbl
{
    u8 pad_00[0x40];
    const Vec3* (*GetAbsOrigin)(void* self);
};

struct ScriptMover
{
    ScriptMoverVtbl* vtbl;
    u8 pad_08[0x150];
    Vec3 m_origin158;        // +0x158
    u8 pad_164[0x12DC];
    u8 m_bClientCreated1440; // +0x1440
    u8 pad_1441[0x03];
    s32 m_moveMode1444;      // +0x1444
    u8 m_bUseLocalOrg1448;   // +0x1448
    u8 pad_1449[0x03];
    Vec3 m_startOrigin144C;  // +0x144C
    u8 pad_1458[0x0C];
    u32 m_startTick1464;     // +0x1464
    u8 pad_1468[0x0C];
    Vec3 m_target1_1474;     // +0x1474
    Vec3 m_target2_1480;     // +0x1480
    u8 pad_148C[0xA8];
    u8 m_bPhysics1534;       // +0x1534
};

// --- CPlayer_vfunc276_140860A50 ---
struct Player276Entry
{
    Vec3 m_v00;              // +0x00
    s32 m_id0C;              // +0x0C
    Vec3 m_v10;              // +0x10
    u32 m_val1C;             // +0x1C
    s32 m_id20;              // +0x20
};

struct TargetWithIdVtbl
{
    u8 pad_00[0x608];
    void* (*GetSub)(void* self);
};

struct TargetWithId
{
    TargetWithIdVtbl* vtbl;
    s32 m_id08;              // +0x08
};

struct CPlayer276
{
    u8 pad_00[0x2F50];
    void* m_pObj2F50;        // +0x2F50
    u8 pad_2F58[0xCA8];
    Player276Entry m_entries[16]; // +0x3C00 (stride 0x24)
    s32 m_count3E40;         // +0x3E40
};

// --- MatObj_BindAndDraw_140759770 ---
struct MatCtxVtbl
{
    u8 pad_00[0x1A8];
    void (*EndPass)(void* self, u32 a);
    u8 pad_1B0[0x08];
    void (*SetConstBuf)(void* self, u32 slot, const void* buf);
};

struct MatCtx
{
    MatCtxVtbl* vtbl;
};

struct MatSysVtbl
{
    u8 pad_00[0x90];
    void (*Update)(void* self, u32 a, const void* obj, const void* p3, const void* p4, const void* p5, float f1, float f2);
};

struct MatSys
{
    MatSysVtbl* vtbl;
};

struct MatObj
{
    u8 pad_00[0x10];
    u8 m_f10[0x10];          // +0x10
    u8 m_f20[0x10];          // +0x20
    u8 m_f30[0x10];          // +0x30
    u8 pad_40[0x40];
    u8 m_f80[0xC0];          // +0x80
    u8 m_f140[0x50];         // +0x140
    float m_val190;          // +0x190
    u8 pad_194[0x14];
    s32 m_int1A8;            // +0x1A8
};

// --- CTriggerSoundscape_Parse_1406C9F30 ---
struct SoundscapeEntVtbl
{
    u8 pad_00[0x2E8];
    void (*PreInit)(void* self, int a, int b);
};

struct SoundscapeEnt
{
    SoundscapeEntVtbl* vtbl;
    u8 pad_08[0xA90];
    void* m_pDataA98;        // +0xA98
};

struct SoundscapeDef
{
    u8 pad_00[0x10];
    void* m_pNext10;         // +0x10
};

// --- InitUIVM_1407A0760 ---
struct UIVM
{
    u8 pad_00[0x08];
    void* m_pSub08;          // +0x08
};

struct CVarInt
{
    u8 pad_00[0x6C];
    s32 m_nValue;            // +0x6C
};

// --- Panel751_SetActive_140751680 ---
struct Panel751Vtbl
{
    u8 pad_00[0x130];
    void (*SetEnabled)(void* self, bool b);
};

struct Panel751
{
    Panel751Vtbl* vtbl;
    u8 pad_08[0x2CC];
    u16 m_handle2D4;         // +0x2D4
    u8 pad_2D6[0x02];
    u64 m_q2D8;              // +0x2D8
    u8 pad_2E0[0x08];
    u8 m_timer2E8[0x08];     // +0x2E8
    s64 m_time2F0;           // +0x2F0
    u8 pad_2F8[0x08];
    s64 m_rem300;            // +0x300
    u8 pad_308[0x164];
    s32 m_state46C;          // +0x46C
};

struct HandleMgrVtbl
{
    u8 pad_00[0x48];
    void (*Release)(void* self, u16 h);
};

struct HandleMgr
{
    HandleMgrVtbl* vtbl;
};

// --- Pool8AD_Reset_1408ADCF0 ---
struct PoolHeader8AD
{
    u64 m_q00;               // +0x00
    u64 m_q08;               // +0x08
    u64 m_q10;               // +0x10
    u8 m_bInit18;            // +0x18
    u8 pad_19[0x03];
    u32 m_h1C;               // +0x1C
    u32 m_h20;               // +0x20
};

// --- Panel6F4_SetState_1406F4150 ---
struct InputSys6F4Vtbl
{
    u8 pad_00[0x4F0];
    bool (*IsActive)(void* self);
};

struct InputSys6F4
{
    InputSys6F4Vtbl* vtbl;
};

struct SubPanel6F4Vtbl
{
    u8 pad_00[0x780];
    void (*SetText)(void* self, const char* s);
};

struct SubPanel6F4
{
    SubPanel6F4Vtbl* vtbl;
    u8 pad_08[0x760];
    u32 m_frame768;          // +0x768
};

struct ChildObj6F4Vtbl
{
    u8 pad_00[0x78];
    void (*Reset)(void* self, int a);
};

struct ChildObj6F4
{
    ChildObj6F4Vtbl* vtbl;
    u8 pad_08[0x280];
    SubPanel6F4* m_pSub288;  // +0x288
};

struct BarObj6F4Vtbl
{
    u8 pad_00[0x850];
    void (*SetVisible)(void* self, bool b);
    u8 pad_858[0x20];
    void (*SetAlpha)(void* self, bool b, int a, float f);
};

struct BarObj6F4
{
    BarObj6F4Vtbl* vtbl;
};

struct Panel6F4Vtbl
{
    u8 pad_00[0x470];
    void (*SetFlag470)(void* self, bool b);
    void (*SetFlag478)(void* self, bool b);
};

struct Panel6F4
{
    Panel6F4Vtbl* vtbl;
    u8 pad_08[0x2E8];
    s32 m_mode2F0;           // +0x2F0
    u8 pad_2F4[0x2C];
    ChildObj6F4* m_pChild320;// +0x320
    BarObj6F4* m_pBar328;    // +0x328
};

struct GlobalVars6F4
{
    u8 pad_00[0x08];
    u32 m_tickCount08;       // +0x08
};

// --- CBoneFollower_vfunc48_1405FB6C0 ---
namespace BoneFollowerClient
{
struct Entity;
struct Entry { Entity* entity; u32 serial; u8 gap[0x20 - 0xc]; };
extern "C" Entry g_Entries_141F33F58[];

struct Handle
{
    u32 value;
    Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_141F33F58[value & 0xFFFF];
        return entry.serial == (value >> 16) ? entry.entity : nullptr;
    }
};

struct Vector { float x, y, z; };
struct Shape
{
    s32 type;
    u32 data, indices, geometry;
    Vector center;
    float radius;
};
struct CollisionData
{
    s32 vertices, planes, edges, count;
    Shape shapes[1];
};
struct Bone { u8 pad[0xb4]; s32 shape; };
struct Studio
{
    u8 pad[0xa4];
    s32 boneOffset;
    u8 gap[0x214 - 0xa8];
    s32 collisionOffset;
    Bone* Bones() { return reinterpret_cast<Bone*>(reinterpret_cast<char*>(this) + boneOffset); }
};
struct Header { void* methods; Studio* studio; };
struct Entity
{
    u8 pad[0x10];
    struct ModelRefVtbl { u8 pad[0x58]; void* (*GetModel)(void*); } *modelVtbl;
    u8 gap[0x10e0 - 0x18];
    Header* header;
};
struct FollowerVtbl { u8 pad[0x10]; void* (*GetUser)(void*); };
struct Follower
{
    FollowerVtbl* vtbl;
    u8 pad[0x43c - 0x08];
    Handle owner;
    u8 gap1[0x458 - 0x440];
    u8 collision[0xA04 - 0x458];
    s32 bone;
};
struct ShapeInfo
{
    char *data, *planes, *geometry, *indices, *vertices, *edges;
    s32 type, flags;
    Vector center;
    float radius;
};
struct Matrix { float transform[3][4]; };

extern "C" void LoadHeader_1407CA870(Entity*);
extern "C" Matrix* GetTransform_1407EF950(void*, Matrix*);
extern "C" void AddShape_1402DCBF0(void*, ShapeInfo*, Matrix*, void*, s32);
}

// --- Script_CallWithStr_140782830 ---
namespace ScriptCall782
{
using namespace ScriptNumeric;
struct Script { void* methods; VM* vm; };
extern "C" Script* g_pScript_14D4D9700;
extern "C" const Value* g_pTarget_1417226C8;
extern "C" const Value g_Key_142348B20;
extern "C" void PushString_141061B50(VM*, const char*, s32);
extern "C" void Call_141055F90(Script*, s32, bool);

static FORCEINLINE void Pop(VM* vm)
{
    u32 index = vm->top - 1;
    vm->top = index;
    Value& slot = vm->stack[index];
    RefCounted* empty;
    std::memset(&empty, 0, sizeof(empty));
    u32 previous;
    _addcarry_u32(0, slot.type & 0x08000000, 0, &previous);
    slot.tag = 0x01000001;
    if (previous)
    {
        RefCounted* old = slot.object;
        slot.object = empty;
        if (--old->refs == 0)
            old->Release();
    }
    else
        slot.object = empty;
}

static FORCEINLINE void PushValue(VM* vm, const Value* src)
{
    Value source = *src;
    u32 ref = source.type & 0x08000000;
    RefCounted* object = static_cast<volatile Value&>(source).object;
    if (ref)
        ++object->refs;
    u32 top = vm->top++;
    Value& dest = vm->stack[top];
    if (ref)
        ++object->refs;
    if (dest.type & 0x08000000)
    {
        RefCounted* old = dest.object;
        dest = source;
        if (--old->refs == 0)
            old->Release();
    }
    else
        dest = source;
    if (ref && --object->refs == 0)
        object->Release();
}

static FORCEINLINE void PushGlobal(VM* vm, const Value& src)
{
    u32 top = vm->top++;
    Value& dest = vm->stack[top];
    if (src.type & 0x08000000)
        ++src.object->refs;
    if (dest.type & 0x08000000)
    {
        RefCounted* old = dest.object;
        dest = src;
        if (--old->refs == 0)
            old->Release();
    }
    else
        dest = src;
}
}

// --- CHudTrain_MsgFunc_140747D90 ---
static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

struct MessageReader747
{
    u8 pad[8];
    bool overflow;
    u8 reserved[23];
    u32 word;
    s32 available;
    const u32* next;
    const u32* end;

    FORCEINLINE void Grab(bool immediate)
    {
        if (next == end)
        {
            available = 1;
            word = 0;
            ++next;
            if (immediate) overflow = true;
        }
        else if (next > end)
        {
            if (!overflow) overflow = true;
            word = 0;
        }
        else
            word = *next++;
    }

    FORCEINLINE u32 Read(s32 bits)
    {
        if (available >= bits)
        {
            u32 result = word & g_BitMasks_141314490[bits];
            available -= bits;
            if (available)
                word >>= bits;
            else
            {
                available = 32;
                Grab(false);
            }
            return result;
        }
        else
        {
            u32 result = word;
            bits -= available;
            Grab(true);
            if (overflow)
                return 0;
            result |= (word & g_BitMasks_141314490[bits]) << available;
            available = 32 - bits;
            word >>= bits;
            return result;
        }
    }
};

struct CHudTrain
{
    u8 pad_00[0x2CC];
    s32 m_iPos2CC;           // +0x2CC
};

// --- SectionedListPanel_ApplyScheme_1409264F0 ---
struct Color926 { u32 rgba; };
struct Scheme926Vtbl
{
    u8 pad_00[0x08];
    const char* (*GetResourceString)(void* self, const char* name);
    void* (*GetBorder)(void* self, const char* name);
    u32 (*GetFont)(void* self, const char* name, bool prop);
};
struct Scheme926 { Scheme926Vtbl* vtbl; };
struct SecEntry926
{
    u8* m_pPanel;
    u32 pad_08;
    s32 m_next;
};
struct ListPanel926Vtbl
{
    u8 pad_00[0xD8];
    bool (*IsProportional)(void* self);
    u8 pad_E0[0x130];
    void (*SetBgColor)(void* self, Color926 c);
    u8 pad_218[0x38];
    void (*SetBorder)(void* self, void* b);
    u8 pad_258[0x88];
    Color926* (*GetSchemeColor)(void* self, Color926* out, const char* name, Color926 def, Scheme926* scheme);
};
struct ListPanel926
{
    ListPanel926Vtbl* vtbl;
    u8 pad_08[0xDC];
    Color926 m_bgE4;
    u8 pad_E8[0x1D0];
    SecEntry926* m_pSections2B8;
    u8 pad_2C0[0x10];
    s32 m_head2D0;
    u8 pad_2D4[0xBC];
    float m_maxVel390;
    u8 pad_394[0x0C];
    float m_deadZone3A0;
    u8 pad_3A4;
    u8 m_flag3A5;
    u8 pad_3A6[0x0A];
    u32 m_font3B0;
};

// --- ReleaseResource_140745210 ---
struct ResObj745Vtbl
{
    u8 pad_00[0x78];
    void (*Unbind)(void* self, s32 idx);
    u8 pad_80[0x70];
    void (*Release)(void* self);
};
struct ResObj745 { ResObj745Vtbl* vtbl; };
struct ResSlot745
{
    ResObj745* m_pObj;
    u8 pad_08[0x8020];
};

// --- CCvarSlider_GetSettings_140922C70 ---
struct Label922Vtbl
{
    u8 pad_00[0x120];
    void (*GetText)(void* self, char* buf, s32 len);
};
struct Label922 { Label922Vtbl* vtbl; };
struct KeyValues922
{
    u8 pad_00[0x18];
    union
    {
        s32 m_iValue;
        float m_flValue;
    };
    u8 pad_1C[0x0C];
    u8 m_iDataType;
};
struct CvarSlider922
{
    u8 pad_00[0x2C8];
    Label922* m_pLeft2C8;
    Label922* m_pRight2D0;
    u8 pad_2D8[0x25];
    u8 m_bAllowOutOfRange2FD;
    u8 pad_2FE[0x12];
    char m_szCvar310[0x40];
    u8 m_bNoSettings350;
    u8 pad_351[0x03];
    float m_flMin354;
    float m_flMax358;
};

extern "C"
{
    void sub_1408ddb70(const char* fmt, ...);
    void sub_14088e9c0(void* self);
    extern GlobalVarsLike* g_pGlobals_14171f448;
    extern u8 g_Byte_1423312e8;
    extern u8 g_Byte_1423312f8;
    void sub_140a359d0(void* p, const Vec3* v1, const Vec3* v2, TargetWithId* t2, u32 val);
    extern MatSys* g_pMatSys_14d40b330;
    void sub_140753f60(MatObj* obj, u8* bufA, u8* bufB);

    extern s32 g_AllocScope_14d4138ec;
    extern MemAlloc* g_pMemAlloc_14d40b538;
    MemAlloc* sub_140462930();
    void* memset_14119ffd0(void* dst, int val, size_t n);
    SoundscapeEnt* sub_1406c8690(SoundscapeEnt* self);
    void sub_1407d57a0(SoundscapeEnt* self, SoundscapeDef* def);
    void sub_1406c8c30(SoundscapeEnt* self);

    extern UIVM* g_pUIVM_14d4151f0;
    extern u8 g_bStartingUI_168590b37;
    extern u32 g_UIState_16859acb0;
    extern CVarInt* g_pCVar_1422e10c8;
    double sub_140466c00();
    UIVM* sub_141052d30(double t, int mode, float ft);
    void sub_140464c60(const char* fmt, ...);
    void sub_1408b1980(UIVM* vm);
    void sub_141058ba0(UIVM* vm, void* tbl);
    extern u8 g_TblA_1423376f0[];
    extern u8 g_TblB_142337a70[];
    void sub_1408b0e00(void* sub, int mode);
    void sub_1407a01e0();
    void sub_1408d6640(UIVM* vm);
    void sub_14077fa50(UIVM* vm);
    void sub_1409a9420();
    void sub_140791b80();
    void sub_14082da70(UIVM* vm);
    void sub_140752bc0(UIVM* vm);
    void sub_14077fec0(UIVM* vm);
    void sub_140830850(UIVM* vm);
    void sub_140784ed0(UIVM* vm);
    void sub_140833ea0(UIVM* vm);
    void sub_140834a00(UIVM* vm);
    void sub_1407834b0(UIVM* vm, void* arg);
    extern u8 g_UIArg_14d46bbc8[];
    bool sub_1407a08b0();

    void sub_1401c8320(void* timer, s64 delta);
    void sub_140751760(Panel751* self);
    extern HandleMgr* g_pHandleMgr_14c119a68;
    extern void* g_NotifyPtr_1417200e8;
    extern void* g_NotifyCtx_14d4151f0;
    void sub_141055bf0(void* vm, void* fn, void* args, u32 nArgs, u64 a, u64 b);

    void sub_14045bf20(u32 a, u32 b, s64 c);
    extern u8 g_Pool_1647d8c00[];
    extern void (*g_Lock_141296960)(void* cs);
    extern void (*g_Unlock_141296968)(void* cs);

    extern InputSys6F4* g_pInputSys_14d415040;
    extern const char g_EmptyStr_141357d40[];
    extern float g_OneFloat_1415bc4b8;

    char* sub_140222110(char* buf, const char* fmt, s32 a, s32 b);
    void sub_1410651e0(SQVM* vm, const char* msg);
    extern RngSys* g_pRng_14d415020;
    void sub_141061c70(SQVM* vm, s32 val);
    void sub_141055b50(void* handler, SQVM* vm);

    extern const char g_Empty_141324120[];

    extern u8 g_HudMgr_1422cae10[];
    CHudTrain* FindHudElement_1406f1780(void* mgr, const char* name);

    void sub_1404c98c0(void* self, void* scheme);
    double atof_1411b2f0c(const char* s);

    extern ResSlot745 g_ResSlots_164734d20[];
    extern void* g_pMatSys_14d40b378;
    extern u32 g_ResCap_164734cec;
    extern u32 g_ResStride_164734ce8;
    extern u8* g_ResStorage_164734cf0;
    extern u32 g_ResFreeHead_164734ce0;
    extern u32 g_ResFreeTail_164734ce4;
    extern u32 g_ResUsed_164734cf8;

    void sub_1404cbd80(void* self, KeyValues922* kv);
    KeyValues922* sub_1404744e0(KeyValues922* kv, const char* name, bool create);
    void sub_140474fd0(KeyValues922* kv, const char* val);
}

static FORCEINLINE void CopyVec3(Vec3& dst, const Vec3& src)
{
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
}

static FORCEINLINE void SetTargetId(s32& dst, TargetWithId* t)
{
    dst = t ? t->m_id08 : -1;
}

static FORCEINLINE void ReadSQIntOut(const SQObject* obj, s32* out)
{
    if (obj->m_type & 0x04000000u)
    {
        if (obj->m_type == 0x05000004u)
            *out = static_cast<s32>(obj->m_float);
        else
            *out = obj->m_int;
    }
}

static FORCEINLINE __m128 FastSinCosVec_8A0(float x)
{
    const float kHalfPi = 1.5707963705062866f;
    __m128 vx = _mm_set1_ps(x);
    vx = _mm_add_ps(vx, _mm_set_ss(kHalfPi));

    __m128 v2oPi = _mm_set1_ps(0.6366197466850281f);
    __m128i j = _mm_cvtps_epi32(_mm_mul_ps(v2oPi, vx));
    __m128 fj = _mm_cvtepi32_ps(j);

    __m128i one = _mm_set1_epi32(1);
    __m128i two = _mm_set1_epi32(2);
    __m128i odd = _mm_cmpeq_epi32(_mm_and_si128(j, one), _mm_setzero_si128());
    __m128i sign = _mm_slli_epi32(_mm_and_si128(j, two), 30);

    vx = _mm_sub_ps(vx, _mm_mul_ps(_mm_set1_ps(1.57080078125f), fj));
    vx = _mm_sub_ps(vx, _mm_mul_ps(_mm_set1_ps(-4.453584551811218e-06f), fj));
    vx = _mm_sub_ps(vx, _mm_mul_ps(_mm_set1_ps(-8.705515197604541e-10f), fj));

    __m128 x2 = _mm_mul_ps(vx, vx);
    __m128 c = _mm_set1_ps(2.468598904670216e-05f);
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(-0.0013888815883547068f));
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(0.0416666604578495f));
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(-0.5f));
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(1.0f));

    __m128 s = _mm_set1_ps(-0.0001958646171260625f);
    s = _mm_add_ps(_mm_mul_ps(s, x2), _mm_set1_ps(0.008332686498761177f));
    s = _mm_add_ps(_mm_mul_ps(s, x2), _mm_set1_ps(-0.16666662693023682f));
    s = _mm_add_ps(_mm_mul_ps(s, _mm_mul_ps(x2, vx)), vx);

    __m128 fmask = _mm_castsi128_ps(odd);
    __m128 res = _mm_or_ps(_mm_andnot_ps(fmask, c), _mm_and_ps(s, fmask));
    return _mm_xor_ps(res, _mm_castsi128_ps(sign));
}

static FORCEINLINE void SetFloat922(KeyValues922* kv, const char* name, float val)
{
    KeyValues922* sub = sub_1404744e0(kv, name, true);
    if (sub)
    {
        sub->m_flValue = val;
        sub->m_iDataType = 3;
    }
}

static FORCEINLINE void SetBool922(KeyValues922* kv, const char* name, bool val)
{
    KeyValues922* sub = sub_1404744e0(kv, name, true);
    if (sub)
    {
        sub->m_iValue = val ? 1 : 0;
        sub->m_iDataType = 2;
    }
}

} // namespace

// @decomp va=0x1408903a0 symbol=ScriptMover_MoveTo_1408903A0 status=cleaned name=ScriptMover_Client::MoveTo_1408903A0 subsys=client_entities
extern "C" DECOMP_NOINLINE void ScriptMover_MoveTo_1408903A0(ScriptMover* self, const Vec3* target1, const Vec3* target2)
{
    if (self->m_bPhysics1534)
    {
        sub_1408ddb70("This function is not valid with physics-movement scriptmovers.\n");
        return;
    }

    if (!self->m_bClientCreated1440)
    {
        sub_1408ddb70("Client script can only call this on client-created script movers.\n");
        return;
    }

    self->m_moveMode1444 = 3;
    if (self->m_bUseLocalOrg1448)
    {
        CopyVec3(self->m_startOrigin144C, self->m_origin158);
    }
    else
    {
        CopyVec3(self->m_startOrigin144C, *self->vtbl->GetAbsOrigin(self));
    }

    CopyVec3(self->m_target1_1474, *target1);
    CopyVec3(self->m_target2_1480, *target2);
    self->m_startTick1464 = g_pGlobals_14171f448->m_curTimeBits;
    sub_14088e9c0(self);
}

// @decomp va=0x140860a50 symbol=CPlayer_vfunc276_140860A50 status=cleaned name=C_Player::vfunc_276 subsys=client_entities
extern "C" DECOMP_NOINLINE void CPlayer_vfunc276_140860A50(
    CPlayer276* self, const Vec3* v1, const Vec3* v2, TargetWithId* t1, TargetWithId* t2, u32 val)
{
    if (self->m_pObj2F50)
    {
        if (g_Byte_1423312e8 && !g_Byte_1423312f8)
            return;

        if (self->m_count3E40 < 16)
        {
            CopyVec3(self->m_entries[self->m_count3E40].m_v00, *v1);
            SetTargetId(self->m_entries[self->m_count3E40].m_id0C, t1);
            CopyVec3(self->m_entries[self->m_count3E40].m_v10, *v2);
            SetTargetId(self->m_entries[self->m_count3E40].m_id20, t2);
            self->m_entries[self->m_count3E40].m_val1C = val;
            ++self->m_count3E40;
        }
    }
    else
    {
        void* sub = t1->vtbl->GetSub(t1);
        if (sub)
            sub_140a359d0(sub, v1, v2, t2, val);
    }
}

// @decomp va=0x140759770 symbol=MatObj_BindAndDraw_140759770 status=cleaned name=sub_140759770 subsys=client_entities
extern "C" DECOMP_NOINLINE void MatObj_BindAndDraw_140759770(MatObj* self, MatCtx* ctx, bool bUpdate)
{
    if (bUpdate)
    {
        g_pMatSys_14d40b330->vtbl->Update(
            g_pMatSys_14d40b330, 0, self, self->m_f20, self->m_f30, self->m_f10,
            self->m_val190, static_cast<float>(self->m_int1A8));
    }

    u8 bufA[0x40];
    u8 bufB[0x40];
    sub_140753f60(self, bufA, bufB);
    ctx->vtbl->SetConstBuf(ctx, 2, self->m_f80);
    ctx->vtbl->SetConstBuf(ctx, 1, bufA);
    ctx->vtbl->SetConstBuf(ctx, 5, self->m_f140);
    ctx->vtbl->SetConstBuf(ctx, 4, bufB);
    ctx->vtbl->EndPass(ctx, 0);
}

// @decomp va=0x1406c9f30 symbol=CTriggerSoundscape_Parse_1406C9F30 status=cleaned name=sub_1406C9F30 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CTriggerSoundscape_Parse_1406C9F30(SoundscapeDef* def)
{
    ++g_AllocScope_14d4138ec;
    MemAlloc* alloc = g_pMemAlloc_14d40b538;
    if (!alloc)
    {
        alloc = sub_140462930();
        g_pMemAlloc_14d40b538 = alloc;
    }
    SoundscapeEnt* ent = static_cast<SoundscapeEnt*>(alloc->vtbl->Alloc(alloc, 0xB80));
    memset_14119ffd0(ent, 0, 0xB80);
    if (ent)
    {
        ent = sub_1406c8690(ent);
    }
    --g_AllocScope_14d4138ec;

    if (ent)
    {
        ent->vtbl->PreInit(ent, 0, 0);
        u8 buf[0x140];
        memset_14119ffd0(buf, 0, sizeof(buf));
        ent->m_pDataA98 = buf;
        sub_1407d57a0(ent, def);
        sub_1406c8c30(ent);
    }
    else
    {
        sub_1408ddb70("C_TriggerSoundscape_ParseEntityClientside(): NEW_AND_DONT_NOTIFY_SCRIPT failed.\n");
    }
    return def->m_pNext10;
}

// @decomp va=0x1407a0760 symbol=InitUIVM_1407A0760 status=cleaned name=sub_1407A0760 subsys=client_entities
extern "C" DECOMP_NOINLINE bool InitUIVM_1407A0760()
{
    g_bStartingUI_168590b37 = 1;
    UIVM* vm = g_pUIVM_14d4151f0;
    if (!vm)
    {
        double t = sub_140466c00();
        vm = sub_141052d30(t, 2, static_cast<float>(t));
        g_pUIVM_14d4151f0 = vm;
        if (!vm)
        {
            sub_140464c60("Couldn't start UI VM.\n");
            return false;
        }
    }

    sub_1408b1980(vm);
    sub_141058ba0(vm, g_TblA_1423376f0);
    sub_141058ba0(g_pUIVM_14d4151f0, g_TblB_142337a70);
    sub_1408b0e00(g_pUIVM_14d4151f0->m_pSub08, 2);
    sub_1407a01e0();
    sub_1408d6640(g_pUIVM_14d4151f0);
    sub_14077fa50(g_pUIVM_14d4151f0);
    sub_1409a9420();
    sub_140791b80();
    sub_14082da70(g_pUIVM_14d4151f0);
    sub_140752bc0(g_pUIVM_14d4151f0);
    sub_14077fec0(g_pUIVM_14d4151f0);
    sub_140830850(g_pUIVM_14d4151f0);
    sub_140784ed0(g_pUIVM_14d4151f0);
    sub_140833ea0(g_pUIVM_14d4151f0);
    sub_140834a00(g_pUIVM_14d4151f0);
    sub_1407834b0(g_pUIVM_14d4151f0, g_UIArg_14d46bbc8);
    g_UIState_16859acb0 = 0;
    g_bStartingUI_168590b37 = 0;
    if (g_pCVar_1422e10c8->m_nValue != 0)
        return true;
    return sub_1407a08b0();
}

// @decomp va=0x140751680 symbol=Panel751_SetActive_140751680 status=cleaned name=sub_140751680 subsys=client_entities
extern "C" DECOMP_NOINLINE void Panel751_SetActive_140751680(Panel751* self, bool bActive)
{
    self->vtbl->SetEnabled(self, false);
    if (!bActive)
    {
        self->m_state46C = 1;
    }
    else
    {
        volatile s32& st = self->m_state46C;
        st = 0;
        s64 t = self->m_time2F0;
        self->m_rem300 = 0;
        if (t < 0)
        {
            sub_1401c8320(self->m_timer2E8, -t);
            if (self->m_time2F0 < 0)
                self->m_rem300 = self->m_time2F0;
        }
        sub_140751760(self);
        if (self->m_handle2D4 != 0xFFFF)
        {
            g_pHandleMgr_14c119a68->vtbl->Release(g_pHandleMgr_14c119a68, self->m_handle2D4);
            self->m_handle2D4 = 0xFFFF;
            self->m_q2D8 = 0;
        }
    }

    if (g_NotifyPtr_1417200e8)
    {
        sub_141055bf0(g_NotifyCtx_14d4151f0, g_NotifyPtr_1417200e8, nullptr, 0, 0, 0);
    }
}

// @decomp va=0x1408adcf0 symbol=Pool8AD_Reset_1408ADCF0 status=cleaned name=sub_1408ADCF0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Pool8AD_Reset_1408ADCF0()
{
    PoolHeader8AD* hdr = reinterpret_cast<PoolHeader8AD*>(g_Pool_1647d8c00);
    if (hdr->m_bInit18)
    {
        sub_14045bf20(hdr->m_h20, 0, -1);
        sub_14045bf20(hdr->m_h1C, 0, -1);
        hdr->m_q00 = hdr->m_q08;
        hdr->m_bInit18 = 0;
    }

    for (u64 i = 0; i != 0x2000; ++i)
    {
        u8* entry = g_Pool_1647d8c00 + i * 0x240;
        if (*reinterpret_cast<s32*>(g_Pool_1647d8c00 + i * 0x240 + 0x10044) != 0)
        {
            g_Lock_141296960(entry + 0x10080);
            if (*reinterpret_cast<s32*>(g_Pool_1647d8c00 + i * 0x240 + 0x10044) != 0)
            {
                *reinterpret_cast<s32*>(g_Pool_1647d8c00 + i * 0x240 + 0x10044) = 3;
            }
            g_Unlock_141296968(entry + 0x10080);
        }
    }

    hdr->m_q10 = 0;
    hdr->m_q00 = 0;
    hdr->m_q08 = 0;
}

// @decomp va=0x1406f4150 symbol=Panel6F4_SetState_1406F4150 status=cleaned name=sub_1406F4150 subsys=client_entities
extern "C" DECOMP_NOINLINE void Panel6F4_SetState_1406F4150(Panel6F4* self, s32 mode, bool bReset)
{
    if (g_pInputSys_14d415040->vtbl->IsActive(g_pInputSys_14d415040))
        return;
    if (self->m_mode2F0 == 2)
        return;

    self->m_mode2F0 = mode;
    self->m_pChild320->m_pSub288->vtbl->SetText(self->m_pChild320->m_pSub288, g_EmptyStr_141357d40);
    self->m_pBar328->vtbl->SetVisible(self->m_pBar328, true);
    self->m_pBar328->vtbl->SetAlpha(self->m_pBar328, true, 0, g_OneFloat_1415bc4b8);
    self->vtbl->SetFlag478(self, true);
    self->vtbl->SetFlag470(self, mode == 2);
    if (bReset)
    {
        self->m_pChild320->vtbl->Reset(self->m_pChild320, 0);
    }
    self->m_pChild320->m_pSub288->m_frame768 = reinterpret_cast<GlobalVars6F4*>(g_pGlobals_14171f448)->m_tickCount08;
}

// @decomp va=0x1408f17f0 symbol=Script_RandomIntRange_1408F17F0 status=cleaned name=sub_1408F17F0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Script_RandomIntRange_1408F17F0(SQVM* vm)
{
    SQObject* stack = vm->m_pStack58;
    s32 minVal;
    s32 maxVal;
    ReadSQIntOut(&stack[1], &minVal);
    ReadSQIntOut(&stack[2], &maxVal);
    s32 ret;
    if (maxVal <= minVal)
    {
        char buf[0x120];
        char* msg = sub_140222110(buf, "RandomIntRange: min value (%i) must be less than max value (%i)", minVal, maxVal);
        sub_1410651e0(vm, msg + 9);
        ret = -1;
    }
    else
    {
        s32 r = g_pRng_14d415020->vtbl->RandomInt(g_pRng_14d415020, minVal, maxVal - 1);
        sub_141061c70(vm, r);
        ret = 1;
    }
    if (vm->m_pSS60->m_errState4438 != 0)
    {
        sub_141055b50(vm->m_pSS60->m_pErrHandler4428, vm);
        return -1;
    }
    return ret;
}

// @decomp va=0x1408f18d0 symbol=Script_RandomIntRangeInclusive_1408F18D0 status=cleaned name=sub_1408F18D0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Script_RandomIntRangeInclusive_1408F18D0(SQVM* vm)
{
    SQObject* stack = vm->m_pStack58;
    s32 minVal;
    s32 maxVal;
    ReadSQIntOut(&stack[1], &minVal);
    ReadSQIntOut(&stack[2], &maxVal);
    s32 ret;
    if (maxVal < minVal)
    {
        char buf[0x120];
        char* msg = sub_140222110(buf, "RandomIntRangeInclusive: min value (%i) must be less than or equal to max value (%i)", minVal, maxVal);
        sub_1410651e0(vm, msg + 9);
        ret = -1;
    }
    else
    {
        s32 r = g_pRng_14d415020->vtbl->RandomInt(g_pRng_14d415020, minVal, maxVal);
        sub_141061c70(vm, r);
        ret = 1;
    }
    if (vm->m_pSS60->m_errState4438 != 0)
    {
        sub_141055b50(vm->m_pSS60->m_pErrHandler4428, vm);
        return -1;
    }
    return ret;
}

// @decomp va=0x140875de0 symbol=Client_GetSlotBuffer_140875DE0 status=cleaned name=sub_140875DE0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Client_GetSlotBuffer_140875DE0(u8* self, s32 slot)
{
    if (static_cast<u32>(slot) <= 12)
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
        void* p = self + off;
        if (p)
            return p;
    }
    sub_1408ddb70("Given index %d not in range [0,%d).\n", slot, 13);
    return const_cast<char*>(g_Empty_141324120);
}

// @decomp va=0x1405fb6c0 symbol=CBoneFollower_vfunc48_1405FB6C0 status=cleaned name=C_BoneFollower::vfunc_48 subsys=client_entities
extern "C" DECOMP_NOINLINE void CBoneFollower_vfunc48_1405FB6C0(BoneFollowerClient::Follower* self, void* output)
{
    using namespace BoneFollowerClient;
    Entity* entity = self->owner.Get();
    if (!entity->header && entity->modelVtbl->GetModel(&entity->modelVtbl))
        LoadHeader_1407CA870(entity);
    Header* header = entity->header;
    Studio* studio = header->studio;
    if (!studio->collisionOffset)
        return;
    s32 index = studio->Bones()[self->bone].shape;
    if (index < 0)
        return;
    char* base = reinterpret_cast<char*>(studio) + studio->collisionOffset;
    CollisionData* collision = reinterpret_cast<CollisionData*>(base);
    Shape& shape = collision->shapes[index];
    ShapeInfo info;
    info.data = base + shape.data;
    info.planes = base + collision->planes;
    info.geometry = base + shape.geometry;
    info.indices = base + shape.indices;
    info.vertices = base + collision->vertices;
    info.edges = base + collision->edges;
    info.type = shape.type;
    info.flags = 0;
    info.center = shape.center;
    info.radius = shape.radius;
    Matrix matrix;
    Matrix* matPtr = GetTransform_1407EF950(self->collision, &matrix);
    void* user = self->vtbl->GetUser(self);
    AddShape_1402DCBF0(output, &info, matPtr, user, 0);
}

// @decomp va=0x140782830 symbol=Script_CallWithStr_140782830 status=cleaned name=sub_140782830 subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_CallWithStr_140782830(const char* str)
{
    using namespace ScriptCall782;
    VM* vm = g_pScript_14D4D9700->vm;
    PushValue(vm, g_pTarget_1417226C8);
    PushGlobal(vm, g_Key_142348B20);
    PushString_141061B50(vm, str, -1);
    Call_141055F90(g_pScript_14D4D9700, 2, false);
    Pop(vm);
}

// @decomp va=0x140747d90 symbol=CHudTrain_MsgFunc_140747D90 status=cleaned name=sub_140747D90 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHudTrain_MsgFunc_140747D90(MessageReader747* reader)
{
    CHudTrain* hud = FindHudElement_1406f1780(g_HudMgr_1422cae10, "CHudTrain");
    if (hud)
        hud->m_iPos2CC = static_cast<u8>(reader->Read(8));
}

// @decomp va=0x1408a07e0 symbol=FadeInOutEase_1408A07E0 status=cleaned name=sub_1408A07E0 subsys=client_entities
extern "C" DECOMP_NOINLINE float FadeInOutEase_1408A07E0(float t, float fadeOut, float hold, float fadeIn)
{
    const float one = 1.0f;
    float edge = one - fadeOut;
    if (t > edge)
    {
        float x = (one - (t - edge) / fadeOut) * 3.1415927410125732f;
        return (one - _mm_cvtss_f32(FastSinCosVec_8A0(x))) * 0.5f;
    }
    edge = one - (fadeOut + hold);
    if (t > edge)
        return one;
    edge = one - (fadeOut + hold + fadeIn);
    if (t > edge)
    {
        float x = ((t - edge) / fadeIn) * 3.1415927410125732f;
        return (one - _mm_cvtss_f32(FastSinCosVec_8A0(x))) * 0.5f;
    }
    return 0.0f;
}

// @decomp va=0x1409264f0 symbol=SectionedListPanel_ApplyScheme_1409264F0 status=cleaned name=sub_1409264F0 subsys=client_entities
extern "C" DECOMP_NOINLINE void SectionedListPanel_ApplyScheme_1409264F0(ListPanel926* self, Scheme926* scheme)
{
    sub_1404c98c0(self, scheme);
    Color926 c;
    self->vtbl->SetBgColor(self, *self->vtbl->GetSchemeColor(self, &c, "SectionedListPanel.BgColor", self->m_bgE4, scheme));
    self->vtbl->SetBorder(self, scheme->vtbl->GetBorder(scheme, "ButtonDepressedBorder"));
    for (s32 i = self->m_head2D0; i != -1; i = self->m_pSections2B8[i].m_next)
        self->m_pSections2B8[i].m_pPanel[0x38A] = self->m_flag3A5;
    self->m_deadZone3A0 = static_cast<float>(atof_1411b2f0c(scheme->vtbl->GetResourceString(scheme, "SectionedListPanel.JoystickDeadZone")));
    self->m_maxVel390 = static_cast<float>(atof_1411b2f0c(scheme->vtbl->GetResourceString(scheme, "SectionedListPanel.MaxScrollVel")));
    self->m_font3B0 = scheme->vtbl->GetFont(scheme, "Default", self->vtbl->IsProportional(self));
}

// @decomp va=0x140745210 symbol=ReleaseResource_140745210 status=cleaned name=sub_140745210 subsys=client_entities
extern "C" DECOMP_NOINLINE void ReleaseResource_140745210(u32 handle)
{
    ResSlot745* slot = &g_ResSlots_164734d20[handle & 0xF];
    if (slot->m_pObj && g_pMatSys_14d40b378)
    {
        slot->m_pObj->vtbl->Unbind(slot->m_pObj, -1);
        slot->m_pObj->vtbl->Release(slot->m_pObj);
        slot->m_pObj = nullptr;
    }
    const u32 capacity = g_ResCap_164734cec;
    unsigned long highest;
    const u32 width = _BitScanReverse(&highest, capacity - 1) ? highest + 1 : 0;
    const u32 range = 1u << (width + 1);
    const u32 mask = range - 1;
    const u32 index = handle & mask;
    u32* slotPtr = reinterpret_cast<u32*>(g_ResStorage_164734cf0 + g_ResStride_164734ce8 * index);
    *slotPtr = (handle & ~mask) + range + capacity;
    u32* tail = g_ResFreeHead_164734ce0 == capacity
        ? &g_ResFreeHead_164734ce0
        : reinterpret_cast<u32*>(g_ResStorage_164734cf0 + g_ResStride_164734ce8 * g_ResFreeTail_164734ce4);
    *tail = (*tail & ~mask) | index;
    --g_ResUsed_164734cf8;
    g_ResFreeTail_164734ce4 = index;
}

// @decomp va=0x140922c70 symbol=CCvarSlider_GetSettings_140922C70 status=cleaned name=sub_140922C70 subsys=client_entities
extern "C" DECOMP_NOINLINE void CCvarSlider_GetSettings_140922C70(CvarSlider922* self, KeyValues922* outResourceData)
{
    sub_1404cbd80(self, outResourceData);
    char buf[256];
    if (self->m_pLeft2C8)
    {
        self->m_pLeft2C8->vtbl->GetText(self->m_pLeft2C8, buf, sizeof(buf));
        KeyValues922* sub = sub_1404744e0(outResourceData, "leftText", true);
        if (sub)
            sub_140474fd0(sub, buf);
    }
    if (self->m_pRight2D0)
    {
        self->m_pRight2D0->vtbl->GetText(self->m_pRight2D0, buf, sizeof(buf));
        KeyValues922* sub = sub_1404744e0(outResourceData, "rightText", true);
        if (sub)
            sub_140474fd0(sub, buf);
    }
    if (!self->m_bNoSettings350)
    {
        SetFloat922(outResourceData, "minvalue", self->m_flMin354);
        SetFloat922(outResourceData, "maxvalue", self->m_flMax358);
        KeyValues922* cvarKv = sub_1404744e0(outResourceData, "cvar_name", true);
        if (cvarKv)
            sub_140474fd0(cvarKv, self->m_szCvar310);
        SetBool922(outResourceData, "allowoutofrange", self->m_bAllowOutOfRange2FD != 0);
    }
}
