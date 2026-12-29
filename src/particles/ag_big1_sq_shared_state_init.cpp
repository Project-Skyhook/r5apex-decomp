// @decomp-ltcg
// Squirrel VM: initializes SQSharedState tables, metamethod names, default delegates, and thread strings.
#include "tier0/platform.h"

namespace SqInit
{
struct Allocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t size) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* ptr, size_t size) = 0;
};

struct RefCounted
{
    virtual ~RefCounted() {}
    virtual void Release() = 0;
    u32 m_uiRef;
    void* m_pWeakRef;
};

struct SQString : RefCounted
{
    void* m_sharedstate;
    SQString* m_next;
};

struct SQTable : RefCounted {};
struct SQArray : RefCounted {};
struct SQStringTable
{
    int pad[2];
    int m_numofstrings;
    int pad2;
    int m_unk_10;
    int m_context;
};

extern "C" Allocator* g_pAllocator_14D40B538;
extern "C" u64 g_ContextBytes_14D4F3900[];
extern "C" u64 g_ScriptBytes_14D4F38F8;
extern "C" void* g_SharedStates_14D4E6F00[];
extern "C" Allocator* GetAllocator_140462930();

struct SQSharedState;
extern "C" void SQStringTable_Init_140B349D0(SQStringTable*);
extern "C" SQString* SQString_Create_140B34C60(SQStringTable*, const char*, int);
extern "C" SQTable* SQTable_Alloc_140B1D370(SQSharedState*, int, int);
extern "C" SQArray* SQArray_Alloc_140B1D460(SQSharedState*, int);
extern "C" void SQTable_NewSlot_140B37490(SQTable*, const void*, const void*);
extern "C" void SQSharedState_InitExtra_140B2FBF0(SQSharedState*, void*);
extern "C" SQTable* SQSharedState_CreateDefaultDelegate_140B2F810(SQSharedState*, const void*);

static FORCEINLINE void* SqAlloc(size_t size)
{
    if (!g_pAllocator_14D40B538)
        g_pAllocator_14D40B538 = GetAllocator_140462930();
    return g_pAllocator_14D40B538->Alloc(size);
}

static FORCEINLINE void* SqRealloc(void* ptr, size_t size)
{
    if (!g_pAllocator_14D40B538)
        g_pAllocator_14D40B538 = GetAllocator_140462930();
    return g_pAllocator_14D40B538->Realloc(ptr, size);
}

struct SQObject
{
    u32 _type;
    u32 _pad;
    RefCounted* _unVal;
};

struct SQObjectPtr : SQObject
{
    FORCEINLINE SQObjectPtr() : SQObject{0x1000001, 0, nullptr} {}
    FORCEINLINE SQObjectPtr(int val) : SQObject{0x5000002, 0, nullptr}
    {
        *reinterpret_cast<int*>(&_unVal) = val;
    }
    FORCEINLINE SQObjectPtr(SQTable* t) : SQObject{0xa000020, 0, t}
    {
        _unVal->m_uiRef++;
    }
    FORCEINLINE SQObjectPtr(SQArray* a) : SQObject{0x8000040, 0, a}
    {
        _unVal->m_uiRef++;
    }
    FORCEINLINE SQObjectPtr(SQString* s) : SQObject{0x8000010, 0, s}
    {
        _unVal->m_uiRef++;
    }
    FORCEINLINE ~SQObjectPtr()
    {
        if ((_type & 0x8000000u) && --_unVal->m_uiRef == 0)
            _unVal->Release();
    }
    FORCEINLINE SQObjectPtr& operator=(const SQObjectPtr& o)
    {
        if (o._type & 0x8000000u)
            o._unVal->m_uiRef++;
        if (_type & 0x8000000u)
        {
            RefCounted* old = _unVal;
            *static_cast<SQObject*>(this) = o;
            if (--old->m_uiRef == 0)
                old->Release();
        }
        else
            *static_cast<SQObject*>(this) = o;
        return *this;
    }
};

struct SQObjectPtrVec
{
    int m_context;
    SQObjectPtr* _vals;
    u32 _size;
    u32 _allocated;

    FORCEINLINE void Init(int ctx)
    {
        m_context = ctx;
        _vals = nullptr;
        _size = 0;
        _allocated = 0;
    }

    FORCEINLINE void push_back(const SQObjectPtr& val)
    {
        if (_allocated <= _size)
        {
            u32 oldAlloc = _allocated;
            u32 newAlloc = (_size * 2) ? (_size * 2) : 4;
            u32 oldBytes = oldAlloc * 16;
            u32 newBytes = newAlloc * 16;
            g_ContextBytes_14D4F3900[m_context] += size_t(newBytes) - size_t(oldBytes);
            g_ScriptBytes_14D4F38F8 += size_t(newBytes) - size_t(oldBytes);
            _vals = static_cast<SQObjectPtr*>(SqRealloc(_vals, newBytes));
            _allocated = newAlloc;
        }
        SQObjectPtr* dst = &_vals[_size++];
        *static_cast<SQObject*>(dst) = val;
        if (dst->_type & 0x8000000u)
            dst->_unVal->m_uiRef++;
    }
};

extern "C" void SQVec_Resize_140B241F0(SQObjectPtrVec*, u32, const SQObject&);

struct SQSharedState
{
    char m_scratchpad[64][256];      // 0x0000
    int m_unk_4000;                  // 0x4000
    bool m_unk_4004;                 // 0x4004
    byte pad_4005[0x1b];             // 0x4005
    SQObjectPtrVec* m_metamethods;   // 0x4020
    SQObjectPtr m_metamethodsmap;    // 0x4028
    SQObjectPtrVec* m_systemstrings; // 0x4038
    SQObjectPtrVec* m_types;         // 0x4040
    SQStringTable* m_stringtable;    // 0x4048
    byte pad_4050[0x28];             // 0x4050
    SQObjectPtr m_refs_table;        // 0x4078
    SQObjectPtr m_constructoridx;    // 0x4088
    byte pad_4098[0x8];              // 0x4098
    SQObjectPtr m_consts;            // 0x40a0
    byte pad_40b0[0x28];             // 0x40b0
    SQObjectPtr m_registry;          // 0x40d8
    byte m_extra_40e8[0x70];         // 0x40e8
    SQObjectPtr m_table_4158;        // 0x4158
    byte pad_4168[0x18];             // 0x4168
    void* m_unk_4180;                // 0x4180
    byte pad_4188[0x38];             // 0x4188
    SQObjectPtr m_table_41c0;        // 0x41c0
    SQObjectPtr m_table_41d0;        // 0x41d0
    SQObjectPtr m_table_41e0;        // 0x41e0
    byte pad_41f0[0x88];             // 0x41f0
    SQObjectPtr m_table_4278;        // 0x4278
    void* m_unk_4288;                // 0x4288
    byte pad_4290[0x18];             // 0x4290
    SQObjectPtr m_delegates[13];     // 0x42a8
    byte pad_4378[0x60];             // 0x4378
    SQObjectPtr m_wait;              // 0x43d8
    SQObjectPtr m_spinoff_wait;      // 0x43e8
    SQObjectPtr m_spinoff_wait_solo; // 0x43f8
    SQObjectPtr m_spinoff;           // 0x4408
    SQObjectPtr m_spinoff_delayed;   // 0x4418
    void* m_vm;                      // 0x4428
    int m_context;                   // 0x4430
    byte pad_4434[0x0c];             // 0x4434
    void* m_unk_4440;                // 0x4440
    int m_unk_4448;                  // 0x4448

    FORCEINLINE void* AllocObj(size_t sz)
    {
        g_ContextBytes_14D4F3900[m_context] += sz;
        void* p = SqAlloc(sz);
        g_ScriptBytes_14D4F38F8 += sz;
        return p;
    }
};

static_assert(offsetof(SQStringTable, m_numofstrings) == 0x08, "m_numofstrings");
static_assert(offsetof(SQStringTable, m_unk_10) == 0x10, "m_unk_10");
static_assert(offsetof(SQStringTable, m_context) == 0x14, "m_context");
static_assert(sizeof(SQStringTable) == 0x18, "SQStringTable size");

extern "C" const byte g_Dlg_141724D90[];
extern "C" const byte g_Dlg_1417249D0[];
extern "C" const byte g_Dlg_141725260[];
extern "C" const byte g_Dlg_141724430[];
extern "C" const byte g_Dlg_141724340[];
extern "C" const byte g_Dlg_141725750[];
extern "C" const byte g_Dlg_141725170[];
extern "C" const byte g_Dlg_1417255E0[];
extern "C" const byte g_Dlg_141725420[];
extern "C" const byte g_Dlg_141724F00[];
extern "C" const byte g_Dlg_141725050[];
extern "C" const byte g_Dlg_141724570[];
extern "C" const byte g_Dlg_141725120[];

static FORCEINLINE SQString* MakeStr(SQSharedState* ss, const char* s)
{
    SQString* str = SQString_Create_140B34C60(ss->m_stringtable, s, -1);
    *reinterpret_cast<SQSharedState**>(reinterpret_cast<byte*>(str) + 0x28) = ss;
    return str;
}

static FORCEINLINE void PushTypeName(SQSharedState* ss, const char* s)
{
    ss->m_systemstrings->push_back(SQObjectPtr(MakeStr(ss, s)));
}

static FORCEINLINE void SetMetaMethod(SQSharedState* ss, const char* s, int idx)
{
    ss->m_metamethods->_vals[idx] = SQObjectPtr(MakeStr(ss, s));
    SQTable_NewSlot_140B37490(
        reinterpret_cast<SQTable*>(ss->m_metamethodsmap._unVal),
        &ss->m_metamethods->_vals[idx],
        &SQObjectPtr(idx));
}
}

using namespace SqInit;

// @decomp va=0x140b30070 symbol=SQSharedState_Init_140B30070 status=cleaned name=SQSharedState::Init subsys=particles
extern "C" void SQSharedState_Init_140B30070(SQSharedState* self, void* vm, int context)
{
    self->m_unk_4440 = nullptr;
    self->m_unk_4448 = 0;
    self->m_unk_4288 = nullptr;
    self->m_unk_4004 = false;
    self->m_unk_4000 = 0;
    for (int i = 0; i < 64; ++i)
        self->m_scratchpad[i][0] = 0;

    g_SharedStates_14D4E6F00[context] = self;
    self->m_vm = vm;

    SQStringTable* st = static_cast<SQStringTable*>(self->AllocObj(sizeof(SQStringTable)));
    self->m_stringtable = st;
    st->m_context = self->m_context;
    st->m_numofstrings = 1;
    SQStringTable_Init_140B349D0(st);
    st->m_unk_10 = 0;

    SQObjectPtrVec* mm = static_cast<SQObjectPtrVec*>(self->AllocObj(sizeof(SQObjectPtrVec)));
    self->m_metamethods = mm;
    mm->Init(self->m_context);
    {
        SQObject empty{0x1000001, 0, nullptr};
        SQVec_Resize_140B241F0(self->m_metamethods, 19, empty);
    }

    SQObjectPtrVec* syss = static_cast<SQObjectPtrVec*>(self->AllocObj(sizeof(SQObjectPtrVec)));
    self->m_systemstrings = syss;
    syss->Init(self->m_context);

    SQObjectPtrVec* types = static_cast<SQObjectPtrVec*>(self->AllocObj(sizeof(SQObjectPtrVec)));
    self->m_types = types;
    types->Init(self->m_context);

    self->m_metamethodsmap = SQTable_Alloc_140B1D370(self, 18, self->m_context);
    self->m_registry = SQTable_Alloc_140B1D370(self, 0, self->m_context);
    SQSharedState_InitExtra_140B2FBF0(self, self->m_extra_40e8);
    self->m_table_4158 = SQTable_Alloc_140B1D370(self, 0, self->m_context);
    self->m_unk_4180 = nullptr;
    self->m_table_41c0 = SQTable_Alloc_140B1D370(self, 0, self->m_context);
    self->m_table_41d0 = SQTable_Alloc_140B1D370(self, 0, self->m_context);
    self->m_table_41e0 = SQTable_Alloc_140B1D370(self, 0, self->m_context);

    PushTypeName(self, "null");
    PushTypeName(self, "table");
    PushTypeName(self, "array");
    PushTypeName(self, "closure");
    PushTypeName(self, "string");
    PushTypeName(self, "userdata");
    PushTypeName(self, "integer");
    PushTypeName(self, "float");
    PushTypeName(self, "userpointer");
    PushTypeName(self, "function");
    PushTypeName(self, "thread");
    PushTypeName(self, "class");
    PushTypeName(self, "instance");
    PushTypeName(self, "bool");

    SetMetaMethod(self, "_typeof", 8);
    SetMetaMethod(self, "_tostring", 15);
    self->m_constructoridx = MakeStr(self, "constructor");

    self->m_refs_table = SQTable_Alloc_140B1D370(self, 0, self->m_context);
    self->m_table_4278 = SQTable_Alloc_140B1D370(self, 0, self->m_context);
    self->m_consts = SQArray_Alloc_140B1D460(self, 0);

    self->m_delegates[0] = SQSharedState_CreateDefaultDelegate_140B2F810(self, g_Dlg_141724D90);
    self->m_delegates[1] = SQSharedState_CreateDefaultDelegate_140B2F810(self, g_Dlg_1417249D0);
    self->m_delegates[2] = SQSharedState_CreateDefaultDelegate_140B2F810(self, g_Dlg_141725260);
    self->m_delegates[3] = SQSharedState_CreateDefaultDelegate_140B2F810(self, g_Dlg_141724430);
    self->m_delegates[4] = SQSharedState_CreateDefaultDelegate_140B2F810(self, g_Dlg_141724340);
    self->m_delegates[5] = SQSharedState_CreateDefaultDelegate_140B2F810(self, g_Dlg_141725750);
    self->m_delegates[6] = SQSharedState_CreateDefaultDelegate_140B2F810(self, g_Dlg_141725170);
    self->m_delegates[7] = SQSharedState_CreateDefaultDelegate_140B2F810(self, g_Dlg_1417255E0);
    self->m_delegates[8] = SQSharedState_CreateDefaultDelegate_140B2F810(self, g_Dlg_141725420);
    self->m_delegates[9] = SQSharedState_CreateDefaultDelegate_140B2F810(self, g_Dlg_141724F00);
    self->m_delegates[10] = SQSharedState_CreateDefaultDelegate_140B2F810(self, g_Dlg_141725050);
    self->m_delegates[11] = SQSharedState_CreateDefaultDelegate_140B2F810(self, g_Dlg_141724570);
    self->m_delegates[12] = SQSharedState_CreateDefaultDelegate_140B2F810(self, g_Dlg_141725120);

    self->m_wait = MakeStr(self, "Wait");
    self->m_spinoff_wait = MakeStr(self, "SpinOffAndWaitFor");
    self->m_spinoff_wait_solo = MakeStr(self, "SpinOffAndWaitForSolo");
    self->m_spinoff = MakeStr(self, "SpinOff");
    self->m_spinoff_delayed = MakeStr(self, "SpinOffDelayed");
}
