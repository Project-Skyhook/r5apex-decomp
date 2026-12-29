// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>
#include <algorithm>
#include <cstring>
#include "decomp_types.h"
#include "vscript/script_numeric.h"
#include <new>

// --- Merged from zqpt_setkey.cpp ---
namespace src_m0 {
// Sets a particle key-value property, warning on model/texture keys that require dedicated setters.

namespace
{
struct Vector { float x, y, z; };
struct Value
{
    union
    {
        const char* text;
        float scalar;
        int integer;
        bool boolean;
    };
    float third;
    short flags, type;
};
struct Entity
{
    struct Methods
    {
        void* prefix[0xd8 / 8];
        bool (*SetKeyValue)(Entity*, const char*, const char*);
    }* methods;
    byte pad08[0x50];
    short index;
};
struct Globals
{
    byte pad[0x78];
    byte* data;
};
extern "C" Globals* g_Globals_14D4EC368;
extern "C" int Strcmp_1411C3A50(const char*, const char*);
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" const char* TypeName_140716240(int);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
}

// @decomp va=0x140b5c010 symbol=SetKeyValue_140B5C010 status=cleaned name=SetKeyValue subsys=particles
extern "C" DECOMP_NOINLINE bool SetKeyValue_140B5C010(Entity* self, const char* key, const Value& value)
{
    if (strcmp(key, "model") == 0)
    {
        Warning_1408DDB70("Use \"SetValueForModelKey( model )\" instead of \"kv.model = model\"\n");
        return false;
    }
    if (strcmp(key, "texture") == 0)
    {
        Warning_1408DDB70("Use \"SetValueForTextureKey( texture )\" instead of \"kv.texture = texture\"\n");
        return false;
    }
    if (Strcmp_1411C3A50(key, "effect_name") == 0)
    {
        Warning_1408DDB70("Use \"SetValueForEffectNameKey( effect_name )\" instead of \"kv.effect_name = effect_name\"\n");
        return false;
    }
    char buffer[256];

    switch (value.type)
    {
    case 1:
        Format_14047CBE0(buffer, sizeof(buffer), "%f", value.scalar);
        break;
    case 3:
    {
        Vector v = *reinterpret_cast<const Vector*>(&value);
        Format_14047CBE0(buffer, sizeof(buffer), "%f %f %f", v.x, v.y, v.z);
        break;
    }
    case 5:
        Format_14047CBE0(buffer, sizeof(buffer), "%d", value.integer);
        break;
    case 6:
        Format_14047CBE0(buffer, sizeof(buffer), value.boolean ? "1" : "0");
        break;
    case 34:
        return self->methods->SetKeyValue(self, key, value.text);
    default:
        Warning_1408DDB70("Tried to set field kv.%s to unsupported value type \"%s\"", key, TypeName_140716240(value.type));
        return false;
    }
    if (self->index != -1)
        _InterlockedOr16(reinterpret_cast<volatile short*>(g_Globals_14D4EC368->data + 0x40) + self->index, 0x200);
    return self->methods->SetKeyValue(self, key, buffer);
}
} // namespace src_m0

// --- Merged from zqpt_sortbytes.cpp ---
namespace src_m1 {
// Particles: sorts raw particle byte records using a bounded introsort.

namespace ParticleByteSort
{
struct Less
{
    bool operator()(u8 a, u8 b) const { return a < b; }
};
extern "C" void ByteInsertionSort(u8*, u8*);

// @decomp va=0x140f41260 symbol=SortParticleBytes_140F41260 status=cleaned name=SortParticleBytes subsys=particles
extern "C" DECOMP_NOINLINE void SortParticleBytes_140F41260(u8* begin, u8* end, ptrdiff_t budget, Less less)
{
    ptrdiff_t size;
    while ((size = end - begin) > 32 && budget > 0)
    {
        auto equal = std::_Partition_by_median_guess_unchecked(begin, end, less);
        budget = (budget >> 1) + (budget >> 2);
        if (equal.first - begin < end - equal.second)
        {
            SortParticleBytes_140F41260(begin, equal.first, budget, less);
            begin = equal.second;
        }
        else
        {
            SortParticleBytes_140F41260(equal.second, end, budget, less);
            end = equal.first;
        }
    }
    if (size > 32)
    {
        std::_Make_heap_unchecked(begin, end, less);
        std::_Sort_heap_unchecked(begin, end, less);
    }
    else if (size >= 2)
        ByteInsertionSort(begin, end);
}
}
} // namespace src_m1

// --- Merged from zqpt_sortcompare.cpp ---
namespace src_m2 {
// Compares two Squirrel objects using either default ordering or a user-supplied comparator closure.

namespace
{
struct SharedState;
struct RefCounted
{
    virtual void Destroy() = 0;
    virtual void Release() = 0;
    u32 refs;
    byte reserved[0x1c];
    SharedState* owner;
};

struct Object
{
    u32 type;
    u32 flags;
    union
    {
        RefCounted* ref;
        int integer;
        float number;
        u64 raw;
    };
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr& operator=(const ObjectPtr& obj)
    {
        if (obj.type & 0x08000000u)
            ++obj.ref->refs;
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            static_cast<Object&>(*this) = obj;
            if (--old->refs == 0)
                old->Release();
        }
        else
            static_cast<Object&>(*this) = obj;
        return *this;
    }

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct VM
{
    byte pad[0x54];
    u32 bottom;
    ObjectPtr* base;
    SharedState* shared;
    byte pad68[0x10];
    u32 top;
    byte pad7C[12];
    ObjectPtr* stack;

    byte pad90[0x50];
    ObjectPtr root;
    ObjectPtr lastError;

    FORCEINLINE void Push(const ObjectPtr& obj)
    {
        u32 i = top++;
        stack[i] = obj;
    }
};
extern "C" void Raise_1410833A0(VM*, const char*, ...);
extern "C" byte Compare_14109AAE0(VM*, const ObjectPtr&, const ObjectPtr&, int*);
extern "C" int Call_141065280(VM*, int, int, int);
extern "C" void Miles_SetStackSize_1410641B0(VM*, int);
}

// The array slot in the comparator ABI is unused. Only the two elements are read.
// @decomp va=0x140b20340 symbol=SortCompare_140B20340 status=cleaned name=SortCompare subsys=particles
extern "C" DECOMP_NOINLINE bool SortCompare_140B20340(VM* vm, void*, const ObjectPtr& a,
    const ObjectPtr& b, int index, int* result)
{
    if (index < 0)
        return Compare_14109AAE0(vm, a, b, result) != 0;
    int count = vm->top - vm->bottom;
    vm->Push(vm->base[index - 1]);
    vm->Push(vm->root);
    vm->Push(a);
    vm->Push(b);
    if (Call_141065280(vm, 3, 1, 0) < 0)
    {
        if (vm->lastError.type != 0x8000010)
            Raise_1410833A0(vm, "compare func failed");
        return false;
    }
    ObjectPtr& value = vm->stack[vm->top - 1];
    if (value.type & 0x4000000)
        *result = value.type == 0x5000004 ? int(value.number) : value.integer;
    Miles_SetStackSize_1410641B0(vm, count);
    return true;
}
} // namespace src_m2

// --- Merged from zqpt_sqbool.cpp ---
namespace src_m3 {
struct SQRefObj
{
    virtual void v0() = 0;
    virtual void Release() = 0; // +0x08
    u32 m_nRefCount;            // +0x08
};

struct SQObjVal
{
    union { u64 m_Tag; u32 m_Type; };
    union
    {
        s64 m_Raw;
        s32 m_Integer;
        f32 m_Float;
        SQRefObj* m_pRef;
    };
};

static FORCEINLINE void SQDecRef(SQRefObj* pObj)
{
    _addcarry_u32(0, pObj->m_nRefCount, 0xffffffffu, &pObj->m_nRefCount);
    if (!pObj->m_nRefCount)
        pObj->Release();
}

// @decomp va=0x140b2b8d0 symbol=SQObjectPtr_AssignBool_140b2b8d0 status=cleaned name=SQObjectPtr::AssignBool subsys=particles
extern "C" DECOMP_NOINLINE SQObjVal* SQObjectPtr_AssignBool_140b2b8d0(SQObjVal* pObj, s32 nVal)
{
    SQRefObj* pEmpty;
    memset(&pEmpty, 0, sizeof(pEmpty));
    u32 nPrev;
    _addcarry_u32(0, pObj->m_Type & 0x08000000, 0, &nPrev);
    pObj->m_Tag = 0x01000008;
    if (nPrev)
    {
        SQRefObj* pOld = pObj->m_pRef;
        pObj->m_pRef = pEmpty;
        pObj->m_Integer = nVal;
        SQDecRef(pOld);
    }
    else
    {
        pObj->m_pRef = pEmpty;
        pObj->m_Integer = nVal;
    }
    return pObj;
}
} // namespace src_m3

// --- Merged from zqpt_strings.cpp ---
namespace src_m4 {
extern "C" void CUtlString_SetDirect(void*, const char*, s64);

static __forceinline void SetString(void* dst, const char* value)
{
    if (value) CUtlString_SetDirect(dst, value, strlen(value) + 1);
    else CUtlString_SetDirect(dst, nullptr, 0);
}

// @decomp va=0x140bcbe10 symbol=SetStringPair_bcbe10 status=cleaned name=sub_140bcbe10 subsys=particles
extern "C" DECOMP_NOINLINE void SetStringPair_bcbe10(u8* self, const char* first, const char* second)
{
    SetString(self + 0x6a28, first);
    SetString(self + 0x6a48, second);
}

// @decomp va=0x140bcbe90 symbol=SetStringPair_bcbe90 status=cleaned name=sub_140bcbe90 subsys=particles
extern "C" DECOMP_NOINLINE void SetStringPair_bcbe90(u8* self, const char* first, const char* second)
{
    SetString(self + 0x6a68, first);
    SetString(self + 0x6a88, second);
}

// @decomp va=0x140bed380 symbol=SetStringPair_bed380 status=cleaned name=sub_140bed380 subsys=particles
extern "C" DECOMP_NOINLINE void SetStringPair_bed380(u8* self, const char* first, const char* second)
{
    SetString(self + 0x6aa8, first);
    SetString(self + 0x6ac8, second);
}
} // namespace src_m4

// --- Merged from zqpt_submit_string.cpp ---
namespace src_m5 {
// Particles: client and server implementations for submit string.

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
    u32 type, padding;
    Ref* ref;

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
    u8 pad[0x58];
    Value* args;
    Shared* shared;
};

extern "C" void SQVM_Throw_14109AED0(VM*, Value*, Value*);
extern "C" void SQVM_RaiseFmt_1410833A0(VM*, const char*, ...);
extern "C" void SubmitString_140B29370(void*, const char*);
extern "C" void SubmitString_140B296E0(void*, const char*);

static FORCEINLINE const char* StringArgument(VM* vm)
{
    const char* result = "";
    Value* arg = &vm->args[1];
    if (u32(arg->type) != 0x08000010)
    {
        Value tmp;
        tmp.type = 0x01000001;
        tmp.padding = 0;
        tmp.ref = nullptr;
        SQVM_Throw_14109AED0(vm, arg, &tmp);
        SQVM_RaiseFmt_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", tmp.Text());
        if ((tmp.type & 0x08000000) && --tmp.ref->refs == 0)
            tmp.ref->Release();
    }
    else
        result = arg->Text();
    return result;
}
}

// @decomp va=0x140b24440 symbol=SubmitString_140B24440 status=cleaned name=SubmitString subsys=particles
extern "C" DECOMP_NOINLINE int SubmitString_140B24440(VM* vm)
{
    void* target = vm->shared->target;
    SubmitString_140B29370(target, StringArgument(vm));
    return 0;
}

// @decomp va=0x140b24500 symbol=SubmitString_140B24500 status=cleaned name=SubmitString subsys=particles
extern "C" DECOMP_NOINLINE int SubmitString_140B24500(VM* vm)
{
    void* target = vm->shared->target;
    SubmitString_140B296E0(target, StringArgument(vm));
    return 0;
}
} // namespace src_m5

// --- Merged from zqpt_submodels.cpp ---
namespace src_m6 {
// Particles: clears and resets submodel entries on a viewmodel/entity.
namespace
{
extern "C" void FreeSized_14117FCF0(void*, size_t);
extern "C" void* MemSet_14119FFD0(void*, int, size_t);
extern "C" size_t FormatCount_256(char*, const char*, ...);
extern "C" void AddSub1_140B512A0(void*, const char*, int);
extern "C" void AddSub2_140B506B0(void*, void*, int);

struct SubModels
{
    u8 _pad00[0x58];
    s16 m_nEdictIdx;        // +0x58
    u8 _pad5a[0xfa6];
    void* m_pSub1000[8];    // +0x1000
    s32 m_nCount1040;       // +0x1040
    u8 _pad1044[0x04];
    void* m_pFree1048[16];  // +0x1048
    s32 m_nFreeCount10C8;   // +0x10c8
    u8 _pad10CC[0x04];
    u8* m_pSub10D0[8];      // +0x10d0
    s32 m_nCount1110;       // +0x1110
    u8 _pad1114[0x04];
    void* m_pFree1118[16];  // +0x1118
    s32 m_nFreeCount1198;   // +0x1198
};
}

// @decomp va=0x140b51730 symbol=ResetSubModels_140B51730 status=cleaned name=ResetSubModels subsys=particles
extern "C" DECOMP_NOINLINE void ResetSubModels_140B51730(SubModels* pVM, bool bClearFirst)
{
    if (bClearFirst)
    {
        for (s32 i = pVM->m_nFreeCount1198 - 1; i >= 0; --i)
        {
            FreeSized_14117FCF0(pVM->m_pFree1118[i], 0x31c);
            pVM->m_pFree1118[i] = pVM->m_pFree1118[--pVM->m_nFreeCount1198];
            pVM->m_pFree1118[pVM->m_nFreeCount1198] = nullptr;
        }
    }
    for (s32 i = 0; i < pVM->m_nCount1110; ++i)
    {
        u8* pItem = pVM->m_pSub10D0[i];
        char szBuf[0x100];
        MemSet_14119FFD0(szBuf, 0, sizeof(szBuf));
        FormatCount_256(szBuf, "%s %s %s", pItem + 0x140, pItem, pItem + 0x40);
        AddSub1_140B512A0(pVM, szBuf, 0);
    }
    for (s32 i = pVM->m_nFreeCount10C8 - 1; i >= 0; --i)
    {
        FreeSized_14117FCF0(pVM->m_pFree1048[i], 0x31c);
        pVM->m_pFree1048[i] = pVM->m_pFree1048[--pVM->m_nFreeCount10C8];
        pVM->m_pFree1048[pVM->m_nFreeCount10C8] = nullptr;
    }
    for (s32 i = 0; i < pVM->m_nCount1040; ++i)
    {
        AddSub2_140B506B0(pVM, pVM->m_pSub1000[i], 0);
    }
}
} // namespace src_m6

// --- Merged from zqpt_sweep.cpp ---
namespace src_m7 {
namespace
{
struct GeometrySpace;

struct GeometryLink
{
    u8 prefix[0x14];
    s32 sweepIndex;
    u8 pad_18[8];
    GeometryLink* next;
    GeometryLink** previousLink;
    GeometrySpace* space;
};

struct GeometrySpace
{
    u8 prefix[0x2e90];
    s32 count;
    GeometryLink* first;
    u8 pad_2ea0[4];
    s32 cachedIndex;
    GeometryLink* cachedGeometry;
};
}

extern "C" void InvalidateGeometrySpace_140A816D0(GeometrySpace* space);

static FORCEINLINE void UnlinkGeometry(GeometrySpace* space, GeometryLink* geom)
{
    if (geom->next)
        geom->next->previousLink = geom->previousLink;
    *geom->previousLink = geom->next;

    --space->count;
    geom->next = nullptr;
    geom->previousLink = nullptr;
    geom->space = nullptr;
    space->cachedGeometry = nullptr;
}

extern "C" void SweepSpace_RemoveIdx_140F6AF20(u8* space, s32* index);

// @decomp va=0x140f6c4f0 symbol=RemoveSweepGeometry_140F6C4F0 status=cleaned name=sub_140f6c4f0 subsys=particles
extern "C" DECOMP_NOINLINE void RemoveSweepGeometry_140F6C4F0(GeometrySpace* space, GeometryLink* geom)
{
    if (geom->sweepIndex != -1)
        SweepSpace_RemoveIdx_140F6AF20(reinterpret_cast<u8*>(space), &geom->sweepIndex);

    UnlinkGeometry(space, geom);
    InvalidateGeometrySpace_140A816D0(space);
}
} // namespace src_m7

// --- Merged from zqpt_switch.cpp ---
namespace src_m8 {
// Animation: switch from the current offhand to the selected weapon.
namespace
{
struct Entry { u8* entity; u32 serial; u8 pad[36]; };
extern "C" Entry g_Entries_14241F1A8[];
extern "C" void Select_140B53910(u8*,int,u8*);
extern "C" bool Lower_141007AD0(u8*,bool);
extern "C" bool Raise_1410087B0(u8*,bool,bool);
extern "C" bool Ready_14101E070(u8*);
extern "C" void Begin_141009250(u8*,bool);
extern "C" void Set_14101E9E0(u8*);
extern "C" u8 State_140BF4690(u8*);
extern "C" void Update_14101EA30(u8*);
extern "C" void Restore_141007750(u8*,int);
extern "C" bool Active_141002F40(u8*);
extern "C" void Queue_140B534A0(u8*,int,u8*,u8);
template<class T> T& field(u8* obj,int offset) { return *reinterpret_cast<T*>(obj+offset); }
using Query = u8*(*)(u8*);
inline u8* Resolve(const u32& handle)
{
    if (handle != ~0u)
    {
        auto& entry = g_Entries_14241F1A8[_mm_cvtsi128_si32(_mm_cvtsi32_si128(handle & 65535))];
        if (entry.serial == (handle >> 16))
            return entry.entity;
    }
    return nullptr;
}
extern "C" u8* GetOffhand_140B53440(u8*, int);
using Check = bool (*)(u8*);
struct NetworkState
{
    virtual void Notify(u8*) = 0;
};
inline void SetFlag(u8* selected, int offset)
{
    if (selected[offset] != 1)
    {
        reinterpret_cast<NetworkState*>(selected + 0x1258)->Notify(selected + offset);
        selected[offset] = 1;
    }
}
}

// @decomp va=0x140b53af0 symbol=SwitchOffhand_140B53AF0 status=cleaned name=SwitchOffhand subsys=particles
extern "C" DECOMP_NOINLINE void SwitchOffhand_140B53AF0(u8* self,int slot)
{
    s64 index = slot;
    auto* selected = GetOffhand_140B53440(self,slot);
    auto* inventory = (*reinterpret_cast<Query**>(self))[0xa58/8](self);
    auto* old = Resolve(reinterpret_cast<u32*>(inventory+0x44)[index]);
    const int before = old ? field<int>(old,0x1234) : 0;
    const u8 pending = _mm_cvtsi128_si32(_mm_cvtsi32_si128((self+0x16f1)[index]));
    Select_140B53910(self,slot,selected);
    const int after = old ? field<int>(old,0x1234) : 0;
    auto* player = (*reinterpret_cast<Check**>(self))[0x2e8/8](self) ? self : nullptr;
    auto* info = field<u8*>(selected,0x15a8);
    if (field<int>(selected,0x2750) == 3)
    {
        if (pending)
        {
            SetFlag(selected, 0x1298);
            Raise_1410087B0(selected,0,false);
            if (pending == 1)
                SetFlag(selected, 0x1295);
        }
        else if (!Ready_14101E070(selected) || !info[0x277])
        {
            SetFlag(selected, 0x1298);
            Raise_1410087B0(selected,0,false);
        }
        else goto check;
        goto done;
    }
check:
    if (info[0x277])
        Begin_141009250(selected,true);
    else if (field<int>(selected,0x2750) == 4)
    {
        Set_14101E9E0(selected);
        if (player)
        {
            auto state = State_140BF4690(player);
            if (player[0x6387] != state)
            {
                player[0x6387] = state;
                player[0x638f] = true;
            }
        }
        Update_14101EA30(selected);
    }
    else
    {
        bool lower;
        if (old) lower = field<bool>(old,0x1965);
        else lower = false;
        Lower_141007AD0(selected,lower);
    }
done:
    if (old)
        Restore_141007750(old,before);
    const bool active = old && Active_141002F40(old) &&
        (field<int>(old,0x2750) != 3 || !old[0x1a7b]);
    if (field<int>(selected,0x2750) != 3 && old && old != selected && active)
        Queue_140B534A0(self,slot,old,2);
    if (old)
        Restore_141007750(old,after);
}
} // namespace src_m8

// --- Merged from zqpt_table.cpp ---
namespace src_m9 {
// Release script table entries and detach the table from its shared state.

namespace
{
using namespace ScriptNumeric;
struct Table;
struct State
{
    u8 reserved[0x4288];
    Table* head;
    byte gap[0x4430 - 0x4290];
    int context;
};

struct WeakRef
{
    u8 reserved[0x28];
    Value target;
};
struct Pair { Value key, value; int hash; u16 next, prev; };


struct Table
{
    const void* const* methods;
    int refs;
    WeakRef* weakRef;
    u8 reserved[0x10];
    Table* next;
    Table* previous;
    State* state;
    RefCounted* delegate;
    Pair* entries;
    unsigned capacity;
    byte pad54[8];
    int first;
};
struct Allocator;
struct Methods
{
    void* reserved[5];
    void (*free)(Allocator*, void*);
};
struct Allocator { Methods* methods; };
extern "C" Allocator* Heap_14D40B538;
extern "C" Allocator* GetHeap_140462930();
extern "C" u64 Bytes_14D4F3900[];
extern "C" u64 Total_14D4F38F8;
extern "C" const void* TableMethods_1414D6248[];
extern "C" const void* RefCountedVtable_1414D5BC0[];


static FORCEINLINE void Unlink(Table*& head, Table* self)
{
    Table* previous = self->previous;
    Table* next = self->next;
    if (previous)
        previous->next = next;
    else
        head = next;
    if (self->next)
        self->next->previous = self->previous;
    self->next = nullptr;
    self->previous = nullptr;
}

static FORCEINLINE void Release(Value& value)
{
    if ((value.type & 0x08000000) && --value.object->refs == 0)
        value.object->Release();
}

static FORCEINLINE void Release(Pair& pair)
{
    Release(pair.value);
    Release(pair.key);
}

static FORCEINLINE void FreeStorage(void* data, u32 bytes, int context)
{
    Bytes_14D4F3900[context] -= bytes;
    Total_14D4F38F8 -= bytes;
    if (!Heap_14D40B538)
        Heap_14D40B538 = GetHeap_140462930();
    Heap_14D40B538->methods->free(Heap_14D40B538, data);
}


}

// @decomp va=0x140b36710 symbol=DestroyTable_140B36710 status=cleaned name=DestroyTable subsys=particles
extern "C" DECOMP_NOINLINE void DestroyTable_140B36710(Table* self)
{
    self->methods = TableMethods_1414D6248;
    if (self->delegate)
    {
        if (!--self->delegate->refs)
            self->delegate->Release();
        self->delegate = nullptr;
    }
    self->delegate = nullptr;
    if (self->refs >= 0)
        Unlink(self->state->head, self);

    Pair* entries = self->entries;
    int index = self->first;
    if (index != -1)
    {
        for (;;)
        {
            Release(entries[index]);
            entries = self->entries;
            int next = entries[index].next;
            if (next == index)
                break;
            index = next;
        }
    }
    FreeStorage(entries, self->capacity * u32(sizeof(Pair)), self->state->context);
    self->methods = RefCountedVtable_1414D5BC0;
    if (self->weakRef)
    {
        self->weakRef->target.type = 0x1000001;
        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(&self->weakRef->target) + 4) = 0;
        self->weakRef->target.object = nullptr;
    }
}
} // namespace src_m9

// --- Merged from zqpt_tables.cpp ---
namespace src_m10 {
// Installs method tables on the global touch, table, and link hash structures.

namespace
{
struct Allocator;

struct Methods
{
    void* reserved;
    void* (*allocate)(Allocator*, size_t);
    void* reserved2;
    void* (*resize)(Allocator*, void*, size_t);
    void* reserved3;
    void (*release)(Allocator*, void*);
};

struct Allocator
{
    Methods* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

static FORCEINLINE void EnsureAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc();
}

struct EntryList
{
    void* entries;
    size_t capacity;
    size_t growth;
    int count;
};

extern "C" void OuterVectorRaw_ClearElements(EntryList*);
extern "C" void OuterVec_AddMultiple_1401D1BE0(EntryList*, int, int);

extern "C" byte g_TouchMethods_1414EAA40;
extern "C" byte g_TableMethods_1414EFA28;
extern "C" byte g_LinkMethods_1414F0428;
struct TouchLink;
struct EntityLink;
struct ObjectLink;
template<class T>
static bool EqualKeys(const T* const& left, const T* const& right)
{
    return left == right;
}
template<class T>
static size_t HashKey(const T* const& key)
{
    return reinterpret_cast<size_t>(key) >> 10;
}

template<class T>
struct Table
{
    void* methods;
    EntryList blocks;
    bool (*volatile equal)(const T* const&, const T* const&);
    size_t (*volatile hash)(const T* const&);
    bool initialized;
    int indexMask;

    static FORCEINLINE void* operator new(size_t size)
    {
        EnsureAllocator();
        return g_Allocator_14D40B538->methods->allocate(g_Allocator_14D40B538, size);
    }

    FORCEINLINE Table(void* vtable)
    {
        methods = vtable;
        EntryList* list = &blocks;
        list->entries = nullptr;
        list->capacity = 0;
        list->growth = 0;
        list->count = 0;
        equal = EqualKeys<T>;
        hash = HashKey<T>;
        OuterVectorRaw_ClearElements(list);
        OuterVec_AddMultiple_1401D1BE0(&blocks, blocks.count, 64);
        initialized = true;
        indexMask = 63;
    }
};
extern "C" Table<TouchLink>* g_Touch_14238DC90;
extern "C" Table<EntityLink>* g_Table_14238DC88;
extern "C" Table<ObjectLink>* g_Link_14238DC98;

template<class T>
static FORCEINLINE void Install(Table<T>*& slot, void* methods)
{
    Table<T>* table = new Table<T>(methods);
    slot = slot ? slot : table;
}
}

// @decomp va=0x140bcbf90 symbol=InitLinkTables_140BCBF90 status=cleaned name=InitLinkTables subsys=particles
extern "C" DECOMP_NOINLINE void InitLinkTables_140BCBF90()
{
    Install(g_Touch_14238DC90, &g_TouchMethods_1414EAA40);
    Install(g_Table_14238DC88, &g_TableMethods_1414EFA28);
    Install(g_Link_14238DC98, &g_LinkMethods_1414F0428);
}
} // namespace src_m10

// --- Merged from zqpt_thread.cpp ---
namespace src_m11 {
// Squirrel thread_getstatus binding returning idle, running, suspended, or error.

namespace
{
struct SharedState;
struct RefCounted
{
    virtual void Destroy() = 0;
    virtual void Release() = 0;
    u32 refs;
    byte reserved[0x1c];
    SharedState* owner;
};

struct Object
{
    u32 type;
    u32 flags;
    union
    {
        RefCounted* ref;
        int integer;
        u64 raw;
    };
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr(RefCounted* obj, u32 tag)
    {
        type = tag;
        flags = 0;
        ref = obj;
        ++ref->refs;
    }

    FORCEINLINE ObjectPtr& operator=(const ObjectPtr& obj)
    {
        if (obj.type & 0x08000000u)
            ++obj.ref->refs;
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            static_cast<Object&>(*this) = obj;
            if (--old->refs == 0)
                old->Release();
        }
        else
            static_cast<Object&>(*this) = obj;
        return *this;
    }

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

extern "C" RefCounted* Intern_140B34C60(void*, const char*, int);
struct SharedState
{
    byte pad[0x4048];
    void* strings;

    FORCEINLINE RefCounted* Intern(const char* name)
    {
        RefCounted* text = Intern_140B34C60(strings, name, -1);
        text->owner = this;
        return text;
    }
};

struct Thread
{
    byte pad[0x50];
    int calls;
    byte pad54[0x134 - 0x54];
    int suspended;
    int reserved;
    int error;
};
struct VM
{
    byte pad[0x58];
    Object* base;
    SharedState* shared;
    byte pad68[0x10];
    u32 top;
    byte pad7C[12];
    ObjectPtr* stack;

    FORCEINLINE void Push(const char* text)
    {
        ObjectPtr value(shared->Intern(text), 0x08000010);
        u32 i = top++;
        stack[i] = value;
    }
};
extern "C" int Throw_1410651E0(VM*, const char*);
}

// @decomp va=0x140b23c90 symbol=ThreadStatus_140B23C90 status=cleaned name=thread_getstatus subsys=particles
extern "C" DECOMP_NOINLINE int ThreadStatus_140B23C90(VM* vm)
{
    Thread* thread = reinterpret_cast<Thread*>(vm->base->ref);
    int state = thread->suspended ? 2 : thread->calls ? 1 : thread->error ? 3 : 0;
    switch (state)
    {
    case 0: vm->Push("idle"); break;
    case 1: vm->Push("running"); break;
    case 2: vm->Push("suspended"); break;
    case 3: vm->Push("error"); break;
    default: return Throw_1410651E0(vm, "internal VM error");
    }
    return 1;
}
} // namespace src_m11

// --- Merged from zqpt_threadcall.cpp ---
namespace src_m12 {
// Squirrel thread_call binding invoking a thread root function with variadic arguments.

namespace
{
struct SharedState;
struct RefCounted
{
    virtual void Destroy() = 0;
    virtual void Release() = 0;
    u32 refs;
    byte reserved[0x1c];
    SharedState* owner;
};

struct Object
{
    u32 type;
    u32 flags;
    union
    {
        RefCounted* ref;
        int integer;
        u64 raw;
    };
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr(const ObjectPtr& other)
    {
        static_cast<Object&>(*this) = other;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type)) & 0x08000000u)
            ++ref->refs;
    }

    FORCEINLINE ObjectPtr& operator=(const ObjectPtr& obj)
    {
        if (obj.type & 0x08000000u)
            ++obj.ref->refs;
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            static_cast<Object&>(*this) = obj;
            if (--old->refs == 0)
                old->Release();
        }
        else
            static_cast<Object&>(*this) = obj;
        return *this;
    }

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct VM
{
    byte pad[0x54];
    u32 bottom;
    ObjectPtr* base;
    SharedState* shared;
    byte pad68[0x10];
    u32 top;
    byte pad7C[12];
    ObjectPtr* stack;

    byte pad90[0x50];
    ObjectPtr root;
    byte padF0[0x4c];
    int error;

    FORCEINLINE void Push(const ObjectPtr& obj)
    {
        u32 i = top++;
        stack[i] = obj;
    }

    FORCEINLINE void Pop()
    {
        u32 i = top - 1;
        top = i;
        ObjectPtr& slot = stack[i];
        u32 tag = slot.type;
        slot.type = 0x1000001;
        slot.flags = 0;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(tag & 0x08000000)))
        {
            RefCounted* old = slot.ref;
            slot.ref = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
            slot.ref = nullptr;
    }
};
extern "C" int Miles_RaiseError_1410651E0(VM*, const char*);
extern "C" int Call_141065280(VM*, int, int, int);
extern "C" ObjectPtr g_Null_142348B20;
}

// @decomp va=0x140b23200 symbol=ThreadCall_140B23200 status=cleaned name=thread_call subsys=particles
extern "C" DECOMP_NOINLINE int ThreadCall_140B23200(VM* vm)
{
    ObjectPtr obj(vm->base[0]);
    if (obj.type == 0x08001000)
    {
        VM* thread = reinterpret_cast<VM*>(obj.ref);
        int count = vm->top - vm->bottom;
        thread->Push(thread->root);
        for (int i = 2; i < count + 1; ++i)
            thread->Push(i >= 0 ? vm->base[i - 1] : vm->stack[vm->top + i]);

        if (Call_141065280(thread, count, 1, 1) >= 0)
        {
            vm->Push(thread->stack[thread->top - 1]);
            thread->Pop();
        }
        else
        {
            thread->error = 1;
            const u64 address = _mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(thread)));
            reinterpret_cast<VM*>(address)->Pop();
            vm->Push(g_Null_142348B20);
        }
        return 1;
    }
    return Miles_RaiseError_1410651E0(vm, "wrong parameter");
}
} // namespace src_m12

// --- Merged from zqpt_timescale_shutdown.cpp ---
namespace src_m13 {
// Particles/game: disconnects and destroys a timescale subscription object.

namespace ServerTimescale
{
struct Allocator;
struct Methods
{
    void* reserved[5];
    void (*free)(Allocator*, void*);
};
struct Allocator { Methods* methods; };
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

struct Storage
{
    void* memory;
    u64 capacity;
    s64 growSize;

    FORCEINLINE void Purge()
    {
        if (growSize >= 0)
        {
            if (memory)
            {
                if (!g_Allocator_14D40B538)
                    g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
                g_Allocator_14D40B538->methods->free(g_Allocator_14D40B538, memory);
                memory = nullptr;
            }
            capacity = 0;
        }
    }
};
struct SubscriptionMap
{
    void* compare;
    Storage entries;
    u16 root, count, freeHead, last;
    byte reserved[0x20];
};
struct Timescale
{
    void* methods;
    SubscriptionMap subscriptions;
    Storage changes;
    int count;
};
extern "C" byte g_Methods_1414DA8A8[], g_BaseMethods_1414D92F8[];
extern "C" void Shutdown_1408394A0(Timescale*);
extern "C" void Disconnect_140BBF470(Timescale*);
extern "C" void Clear_14047BEE0(SubscriptionMap*);
extern "C" void RemoveAll_1404810A0(SubscriptionMap*);

// @decomp va=0x140BBEAE0 symbol=DestroyTimescale_140BBEAE0 status=cleaned name=DestroyTimescale subsys=particles
extern "C" DECOMP_NOINLINE void DestroyTimescale_140BBEAE0(Timescale* self)
{
    self->methods = g_Methods_1414DA8A8;
    Shutdown_1408394A0(self);
    self->count = 0;
    self->changes.Purge();
    self->changes.Purge();
    self->methods = g_BaseMethods_1414D92F8;
    Disconnect_140BBF470(self);
    SubscriptionMap& map = self->subscriptions;
    Clear_14047BEE0(&map);
    RemoveAll_1404810A0(&map);
    map.freeHead = 0xffff;
    map.entries.Purge();
    map.last = 0xffff;
    map.entries.Purge();
}
}
} // namespace src_m13

// --- Merged from zqpt_vectors.cpp ---
namespace src_m14 {
extern "C" void RecomputeTransform_140d00790(u8* self);
extern "C" void RecomputeVelocity_140d00f10(u8* self);

// @decomp va=0x140b38600 symbol=Entity_AbsOrigin status=cleaned name=sub_140b38600 subsys=particles
extern "C" DECOMP_NOINLINE float* Entity_AbsOrigin(u8* self)
{
    if (static_cast<u8>(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
        RecomputeTransform_140d00790(self);
    return reinterpret_cast<float*>(self + 0x450);
}

// @decomp va=0x140b38640 symbol=Entity_AbsAngles status=cleaned name=sub_140b38640 subsys=particles
extern "C" DECOMP_NOINLINE float* Entity_AbsAngles(u8* self)
{
    if (static_cast<u8>(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
        RecomputeTransform_140d00790(self);
    return reinterpret_cast<float*>(self + 0x45c);
}

// @decomp va=0x140b38820 symbol=Entity_AbsVelocity status=cleaned name=sub_140b38820 subsys=particles
extern "C" DECOMP_NOINLINE float* Entity_AbsVelocity(u8* self)
{
    if (static_cast<u8>(*reinterpret_cast<u32*>(self + 0x230) >> 12) & 1)
        RecomputeVelocity_140d00f10(self);
    return reinterpret_cast<float*>(self + 0x3dc);
}

// @decomp va=0x140b68dd0 symbol=Entity_BeginTracking status=cleaned name=sub_140b68dd0 subsys=particles
extern "C" DECOMP_NOINLINE void Entity_BeginTracking(u8* self)
{
    self[0x2401] = 1;
    if (static_cast<u8>(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
        RecomputeTransform_140d00790(self);
    float* origin = reinterpret_cast<float*>(self + 0x450);
    float* saved = reinterpret_cast<float*>(self + 0x24d0);
    saved[0] = origin[0];
    saved[1] = origin[1];
    saved[2] = origin[2];
}

// @decomp va=0x140b68e20 symbol=Entity_EndTracking status=cleaned name=sub_140b68e20 subsys=particles
extern "C" DECOMP_NOINLINE void Entity_EndTracking(u8* self)
{
    self[0x2401] = 0;
    if (static_cast<u8>(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
        RecomputeTransform_140d00790(self);
    float* origin = reinterpret_cast<float*>(self + 0x450);
    float* saved = reinterpret_cast<float*>(self + 0x24d0);
    saved[0] = origin[0];
    saved[1] = origin[1];
    saved[2] = origin[2];
}
} // namespace src_m14

// --- Merged from zqpt_wakeup.cpp ---
namespace src_m15 {
// Squirrel thread_wakeup binding resuming a suspended thread with optional yield return value.

namespace
{
struct SharedState;
struct RefCounted
{
    virtual void Destroy() = 0;
    virtual void Release() = 0;
    u32 refs;
    byte reserved[0x1c];
    SharedState* owner;
};

struct Object
{
    u32 type;
    u32 flags;
    union
    {
        RefCounted* ref;
        int integer;
        u64 raw;
    };
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr(const ObjectPtr& other)
    {
        static_cast<Object&>(*this) = other;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type)) & 0x08000000u)
            ++ref->refs;
    }

    FORCEINLINE ObjectPtr& operator=(const ObjectPtr& obj)
    {
        if (obj.type & 0x08000000u)
            ++obj.ref->refs;
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            static_cast<Object&>(*this) = obj;
            if (--old->refs == 0)
                old->Release();
        }
        else
            static_cast<Object&>(*this) = obj;
        return *this;
    }

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct VM
{
    byte pad[0x50];
    int calls;
    u32 bottom;
    ObjectPtr* base;
    SharedState* shared;
    byte pad68[0x10];
    u32 top;
    byte pad7C[12];
    ObjectPtr* stack;

    byte pad90[0x60];
    ObjectPtr lastError;
    byte pad100[0x34];
    int suspended;
    int reserved;
    int error;

    FORCEINLINE int Status()
    {
        return suspended ? 2 : calls ? 1 : error ? 3 : 0;
    }

    FORCEINLINE void Push(const ObjectPtr& obj)
    {
        u32 i = top++;
        stack[i] = obj;
    }

    FORCEINLINE void Pop()
    {
        u32 i = top - 1;
        top = i;
        ObjectPtr& slot = stack[i];
        u32 tag = slot.type;
        slot.type = 0x1000001;
        slot.flags = 0;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(tag & 0x08000000)))
        {
            RefCounted* old = slot.ref;
            slot.ref = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
            slot.ref = nullptr;
    }
};
extern "C" int Miles_RaiseError_1410651E0(VM*, const char*);
extern "C" int Wakeup_1410653B0(VM*, int);
extern "C" void Miles_SetStackSize_1410641B0(VM*, int);
extern "C" ObjectPtr g_Null_142348B20;
}

// @decomp va=0x140b239f0 symbol=ThreadWakeup_140B239F0 status=cleaned name=thread_wakeup subsys=particles
extern "C" DECOMP_NOINLINE int ThreadWakeup_140B239F0(VM* vm)
{
    struct WakeState
    {
        VM* thread;
        int hasValue;
        ObjectPtr object;
    } state{nullptr, 0, vm->base[0]};
    if (state.object.type == 0x08001000)
    {
        state.thread = reinterpret_cast<VM*>(state.object.ref);
        VM* thread = state.thread;
        if (!thread->suspended)
        {
            switch (thread->Status())
            {
            case 0: return Miles_RaiseError_1410651E0(vm, "cannot wakeup an idle thread");
            case 1: return Miles_RaiseError_1410651E0(vm, "cannot wakeup a running thread");
            case 3: return Miles_RaiseError_1410651E0(vm, "cannot wakeup a failed thread");
            }
        }
        state.hasValue = int(vm->top - vm->bottom) > 1;
        if (state.hasValue)
            thread->Push(vm->base[1]);
        if (Wakeup_1410653B0(thread, state.hasValue) >= 0)
        {
            vm->Push(thread->stack[thread->top - 1]);
            for (int i = 1; i > 0; --i)
                thread->Pop();
            if (!thread->Status())
                Miles_SetStackSize_1410641B0(thread, 1);
        }
        else
        {
            thread->error = 1;
            Miles_SetStackSize_1410641B0(thread, 1);
            vm->Push(g_Null_142348B20);
        }
        return 1;
    }
    return Miles_RaiseError_1410651E0(vm, "wrong parameter");
}
} // namespace src_m15

// --- Merged from zqpt_watch.cpp ---
namespace src_m16 {
// Removes a Squirrel debugger watch entry by ID or sends an XML error if missing.

namespace
{
struct VM
{
    byte pad[0x60];
    byte* shared;
};
struct String
{
    char buffer[16];
    size_t size, capacity;
};
struct Object
{
    u32 type, flags;
    void* ref;
};
struct Watch
{
    int id;
    String name;
    int active;
    Object first;
    int state;
    Object second;
    byte reserved[8];
};
struct Node
{
    Node* left;
    Node* parent;
    Node* right;
    byte color, nil;
    Watch value;
};
struct Tree
{
    Node* head;
    size_t count;
};
struct Server
{
    byte pad[0xa0c];
    int depth;
    VM* vm;
    byte padA18[0x50];
    Tree points;
    byte padA78[0xf14 - 0xa78];
    char buffer[1024];
    unsigned used;
};
extern "C" const char g_CRLF_141334918[3];
extern "C" void Assign_1401E1300(String*, const char*, size_t);
extern "C" void Release_1401E12A0(String*);
extern "C" void Unlink_140B34440(void*, Object*);
extern "C" void** Erase_140B29880(Tree*, void**, void*);
extern "C" bool SQDbgServer_BlockingSend(Server*, const char*, int);
extern "C" void StartElement_140B29370(Server*, const char*);
extern "C" void SetAttribute_140B294A0(Server*, const char*, const char*);
extern "C" void SQDbgServer_EndElem_140B296E0(Server*, const char*);

static FORCEINLINE bool Flush(Server* self)
{
    if (self->used)
    {
        if (!SQDbgServer_BlockingSend(self, self->buffer, self->used))
            return false;
        self->used = 0;
    }
    return true;
}

template<size_t N>
static FORCEINLINE void Write(Server* self, const char (&text)[N])
{
    const unsigned length = N - 1;
    if (self->used + length > sizeof(self->buffer))
    {
        if (!Flush(self))
            return;
        if (self->used + length > sizeof(self->buffer))
        {
            SQDbgServer_BlockingSend(self, text, length);
            return;
        }
    }
    memcpy(self->buffer + self->used, text, length);
    self->used += length;
}
}

// @decomp va=0x140b28090 symbol=RemoveWatch_140B28090 status=cleaned name=RemoveWatch subsys=particles
extern "C" DECOMP_NOINLINE void RemoveWatch_140B28090(Server* self, int id)
{
    Watch key;
    key.id = id;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&key.name.size), _mm_set_epi64x(15, 0));
    key.name.buffer[0] = 0;
    Assign_1401E1300(&key.name, "", 0);
    int needle = _mm_cvtsi128_si32(_mm_cvtsi32_si128(key.id));
    key.active = 0;
    Node* head = self->points.head;
    Node* item = head;
    Node* current = head->parent;
    while (!current->nil)
    {
        if (current->value.id < needle)
            current = current->right;
        else
        {
            item = current;
            current = current->left;
        }
    }
    head = reinterpret_cast<Node*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(head))));
    if (item == head || needle < item->value.id)
        item = head;
    Release_1401E12A0(&key.name);
    if (item == self->points.head)
    {
        self->depth = -1;
        Write(self, "<?xml version='1.0' encoding='utf-8'?>");
        StartElement_140B29370(self, "error");
        SetAttribute_140B294A0(self, "desc", "the watch does not exists");
        SQDbgServer_EndElem_140B296E0(self, "error");
        Write(self, g_CRLF_141334918);
        Flush(self);
    }
    else
    {
        if (item->value.active == 1)
        {
            Object first = item->value.first;
            Object second = item->value.second;
            if (!item->value.state && (second.type & 0x8000000))
                Unlink_140B34440(self->vm->shared + 0x4050, &second);
            if (first.type & 0x8000000)
                Unlink_140B34440(self->vm->shared + 0x4050, &first);
        }
        void* next;
        Erase_140B29880(&self->points, &next, item);
    }
}
} // namespace src_m16

// --- Merged from zqpt_watcherror.cpp ---
namespace src_m17 {
namespace
{
struct SharedState;
struct RefCounted
{
    virtual void Destroy() = 0;
    virtual void Release() = 0;
    u32 refs;
    byte reserved[0x1c];
    SharedState* owner;
};

struct Object
{
    u32 type;
    u32 flags;
    union
    {
        RefCounted* ref;
        int integer;
        u64 raw;
    };
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr()
    {
        type = 0x1000001;
        flags = 0;
        ref = nullptr;
    }
    FORCEINLINE ObjectPtr(const ObjectPtr& other)
    {
        static_cast<Object&>(*this) = other;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type)) & 0x08000000u)
            ++ref->refs;
    }

    FORCEINLINE ObjectPtr& operator=(const ObjectPtr& obj)
    {
        if (obj.type & 0x08000000u)
            ++obj.ref->refs;
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            static_cast<Object&>(*this) = obj;
            if (--old->refs == 0)
                old->Release();
        }
        else
            static_cast<Object&>(*this) = obj;
        return *this;
    }

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct VM
{
    byte pad[0x54];
    u32 bottom;
    ObjectPtr* base;
    SharedState* shared;
    byte pad68[0x10];
    u32 top;
    byte pad7C[12];
    ObjectPtr* stack;

    byte pad90[0x50];
    ObjectPtr root;
    ObjectPtr lastError;

    FORCEINLINE void Push(const ObjectPtr& obj)
    {
        u32 i = top++;
        stack[i] = obj;
    }

    FORCEINLINE void Pop()
    {
        u32 i = top - 1;
        top = i;
        ObjectPtr& slot = stack[i];
        u32 tag = slot.type;
        slot.type = 0x1000001;
        slot.flags = 0;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(tag & 0x08000000)))
        {
            RefCounted* old = slot.ref;
            slot.ref = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
            slot.ref = nullptr;
    }
};
struct Server
{
    byte pad[0xa0c];
    int depth;
    byte padA10[0xf14 - 0xa10];
    char buffer[1024];
    unsigned used;
};
extern "C" char g_Text_16A303CF0[];
extern "C" int Format_1401DBD00(char*, const char*, ...);
extern "C" void SQVM_Throw_14109AED0(VM*, ObjectPtr*, ObjectPtr*);
extern "C" void SQVM_RaiseFmt_1410833A0(VM*, const char*, ...);
extern "C" const char g_CRLF_141334918[3];
extern "C" bool SQDbgServer_BlockingSend(Server*, const char*, int);
extern "C" void StartElement_140B29370(Server*, const char*);
extern "C" void SetAttribute_140B294A0(Server*, const char*, const char*);
extern "C" void SQDbgServer_EndElem_140B296E0(Server*, const char*);

static FORCEINLINE bool Flush(Server* self)
{
    if (self->used)
    {
        if (!SQDbgServer_BlockingSend(self, self->buffer, self->used))
            return false;
        self->used = 0;
    }
    return true;
}

template<size_t N>
static FORCEINLINE void Write(Server* self, const char (&text)[N])
{
    const unsigned length = N - 1;
    unsigned current = self->used;
    if (current + length > sizeof(self->buffer))
    {
        unsigned used = current;
        if (used)
        {
            if (!SQDbgServer_BlockingSend(self, self->buffer, used))
                return;
            self->used = 0;
            used = 0;
        }
        current = used;
        if (current + length > sizeof(self->buffer))
        {
            SQDbgServer_BlockingSend(self, text, length);
            return;
        }
    }
    memcpy(self->buffer + current, text, length);
    self->used += length;
}
}

// @decomp va=0x140b25520 symbol=ReportWatchError_140B25520 status=cleaned name=ReportWatchError subsys=particles
extern "C" DECOMP_NOINLINE void ReportWatchError_140B25520(Server* self, VM* vm, const int* id, const char* type)
{
    vm->Push(vm->lastError);
    ObjectPtr& value = vm->stack[vm->top - 1];
    if (value.type != 0x8000010)
    {
        ObjectPtr tmp;
        SQVM_Throw_14109AED0(vm, &value, &tmp);
        SQVM_RaiseFmt_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", reinterpret_cast<char*>(tmp.ref) + 0x40);
    }
    else
    {
        RefCounted* text = value.ref;
        self->depth = -1;
        Write(self, "<?xml version='1.0' encoding='utf-8'?>");
        StartElement_140B29370(self, "watcherror");
        Format_1401DBD00(g_Text_16A303CF0, "%d", *id);
        SetAttribute_140B294A0(self, "id", g_Text_16A303CF0);
        SetAttribute_140B294A0(self, "type", type);
        SetAttribute_140B294A0(self, "error", reinterpret_cast<char*>(text) + 0x40);
        SQDbgServer_EndElem_140B296E0(self, "watcherror");
        Write(self, g_CRLF_141334918);
        Flush(self);
    }
    vm->Pop();
}
} // namespace src_m17

// --- Merged from zqsl_readnames.cpp ---
namespace src_m18 {
namespace
{
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

static FORCEINLINE const unsigned char* Cursor(const unsigned char* p)
{
    return reinterpret_cast<const unsigned char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)p)));
}

static FORCEINLINE int FoldLower(int character) {
    return static_cast<unsigned int>(character - 'A') <= ('Z' - 'A') ? character + ('a' - 'A') : character;
}

static FORCEINLINE int CompareType(const unsigned char* rhs, const unsigned char* lhs) {
    for (;;) {
        int left = lhs[0], right = rhs[0];
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
        left = lhs[1];
        right = rhs[1];
        lhs = Cursor(lhs + 2);
        rhs = Cursor(rhs + 2);
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
    }
}

struct Strings
{
    char** data;
    s64 capacity, grow;
    int count;
};
struct Reader
{
    struct Methods
    {
        byte pad[0x70];
        int (*Count)(Reader*);
        byte reserved[0x28];
        void (*ReadString)(Reader*, char*, int, bool);
    }* methods;
};
extern "C" Strings g_Strings_165789558;
extern "C" void Grow_1401EE690(Strings*, int);
}

// @decomp va=0x140b65560 symbol=ReadUniqueStrings_140B65560 status=cleaned name=ReadUniqueStrings subsys=particles
extern "C" DECOMP_NOINLINE void ReadUniqueStrings_140B65560(Reader* reader)
{
    Strings& strings = g_Strings_165789558;
    for (int i = 0; i < strings.count; ++i)
    {
        char* data = strings.data[i];
        Memory()->Free(data);
    }
    strings.count = 0;
    int count = reader->methods->Count(reader);
    for (int j = 0; j < count; ++j)
    {
        char name[1024] = {};
        reader->methods->ReadString(reader, name, sizeof(name), false);
        int i = 0;
        int num = strings.count;
        if (num > 0)
        {
            char** entry = strings.data;
            do
            {
                if (!CompareType((const byte*)name, (const byte*)*entry))
                    goto next;
                ++i;
                entry = (char**)Cursor((const byte*)(entry + 1));
            } while (i < num);
        }
        {
            int length = (int)strlen(name);
            char* copy = (char*)Memory()->Alloc((s64)length + 1);
            s64 size = (s64)_mm_cvtsi128_si32(_mm_cvtsi32_si128(length)) + 1;
            strncpy(copy, name, size);
            if (size > 0)
                copy[size - 1] = 0;
            int index = strings.count;
            Grow_1401EE690(&strings, 1);
            strings.data[index] = copy;
        }
    next:;
    }
}
} // namespace src_m18

// --- Merged from zqsl_value.cpp ---
namespace src_m19 {
namespace
{
struct Signature
{
    byte count, mode, flags, reserved;
    s16 result;
    s16 args[1];
};

struct Value
{
    int type;
    int reserved;
    union
    {
        struct { int first, second; };
        u64 number;
        Signature* signature;
        Value* link;
    };

    FORCEINLINE bool IsLiteral(int n) const
    {
        return type == 0 && first == n;
    }
};
}

// @decomp va=0x140b2c2b0 symbol=EqualValues_140B2C2B0 status=cleaned name=EqualValues subsys=particles
extern "C" DECOMP_NOINLINE bool EqualValues_140B2C2B0(const Value* a, const Value* b)
{
    if (a->type != b->type)
    {
        if (a->type == 8)
            return EqualValues_140B2C2B0(a->link, b);
        if (b->type == 8)
            return EqualValues_140B2C2B0(a, b->link);
        return false;
    }
    switch (b->type)
    {
    case 0:
        return a->first == b->first;
    case 1:
        if (a->first != b->first)
            return false;
        return EqualValues_140B2C2B0(a + a->second, b + b->second);
    case 2:
        return a->number == b->number;
    case 3:
    case 4:
        return EqualValues_140B2C2B0(a + a->first, b + b->first);
    case 5:
        if (a->signature->count != b->signature->count ||
            a->signature->flags != b->signature->flags ||
            a->signature->mode != b->signature->mode ||
            !EqualValues_140B2C2B0(a + a->signature->result, b + b->signature->result))
            return false;
        for (int i = 0; i < a->signature->count; ++i)
            if (!EqualValues_140B2C2B0(a + a->signature->args[i], b + b->signature->args[i]))
                return false;
        return true;
    case 6:
        if (EqualValues_140B2C2B0(a + a->second, b + b->second))
            return true;
        return a->IsLiteral(0x8000040) && b[b->second].IsLiteral(0);
    case 7:
        return (EqualValues_140B2C2B0(a + a->first, b + b->first) &&
                EqualValues_140B2C2B0(a + a->second, b + b->second)) ||
            (a->IsLiteral(0xa000020) && b[b->first].IsLiteral(0) && b[b->second].IsLiteral(0));
    case 8:
        return EqualValues_140B2C2B0(a->link, b->link);
    default:
        return false;
    }
}
} // namespace src_m19

// --- Merged from zqsp_attrib.cpp ---
namespace src_m20 {
// Particles: initializes the server particle attribute manager.


namespace ParticleAttributes
{
struct Buffer
{
    void* data;
    u64 capacity;
    u64 growth;
    volatile int count;
    FORCEINLINE Buffer() : data(nullptr), capacity(0), growth(0), count(0) {}
};
struct List
{
    void* data;
    int size, capacity, growth, used;
    int count;
    FORCEINLINE List(int initial = 0)
        : data(nullptr), size(0), capacity(0), growth(initial), used(0), count(0) {}
};
struct Attribute
{
    int type;
    const char* name;
    FORCEINLINE void Set(int kind, const char* label)
    {
        type = kind;
        name = label;
    }
};
struct __declspec(align(16)) Manager
{
    Buffer operators[8];
    void* context;
    List definitions;
    byte symbols[120];
    const char* table;
    List references;
    Buffer collections[4];
    void* pad;
    void* owner;
    List active, pending;
    u32 flags;
    bool updating;
    int state;
    byte gap[96];
    int count;
};
static_assert(offsetof(Manager, count) == 0x304, "Particle manager layout");
extern "C" Manager Manager_165DB1940;
extern "C" Manager* Current_14D4ECFE0;
extern "C" const char Table_1423A3B78[];
extern "C" Attribute Attributes_14D4ED030[25];
extern "C" void* SymbolTable_Init_14047FFF0(void*, int, u16, bool);
extern "C" void* Clear_14119FFD0(void*, int, size_t);
}
using namespace ParticleAttributes;

// @decomp va=0x140f4e990 symbol=InitParticleAttributes status=cleaned name=InitParticleAttributes subsys=particles
extern "C" DECOMP_NOINLINE Manager* InitParticleAttributes(void*, int growSize)
{
    auto& manager = Manager_165DB1940;
    new (manager.operators) Buffer[8];
    new (&manager.definitions) List(32);
    SymbolTable_Init_14047FFF0(manager.symbols, growSize, 32, true);
    new (&manager.references) List;
    new (manager.collections) Buffer[4];
    new (&manager.active) List;
    new (&manager.pending) List;
    Current_14D4ECFE0 = &manager;
    manager.table = Table_1423A3B78;
    manager.flags = 0x01010100;
    manager.context = nullptr;
    manager.state = 0;
    manager.owner = nullptr;
    manager.count = 0;
    manager.updating = false;

    auto& attributes = Attributes_14D4ED030;
    Clear_14119FFD0(attributes, 0, sizeof(attributes));
    attributes[0].Set(1, "XYZ");
    attributes[1].Set(0, "LIFE_DURATION");
    attributes[2].Set(1, "PREV_XYZ");
    attributes[3].Set(0, "RADIUS");
    attributes[4].Set(0, "ROTATION");
    attributes[5].Set(0, "ROTATION_SPEED");
    attributes[6].Set(1, "TINT_RGB");
    attributes[7].Set(0, "ALPHA");
    attributes[8].Set(0, "CREATION_TIME");
    attributes[9].Set(0, "SEQUENCE_NUMBER");
    attributes[10].Set(0, "TRAIL_LENGTH");
    attributes[11].Set(2, "PARTICLE_ID");
    attributes[12].Set(0, "YAW");
    attributes[13].Set(0, "SEQUENCE_NUMBER1");
    attributes[14].Set(2, "HITBOX_INDEX");
    attributes[15].Set(1, "HITBOX_RELATIVE_XYZ");
    attributes[16].Set(0, "ALPHA2");
    attributes[17].Set(1, "SCRATCH_VEC");
    attributes[18].Set(1, "SCRATCH_FLOAT");
    attributes[19].Set(0, "NORMAL_SPIN");
    attributes[20].Set(0, "PITCH");
    attributes[21].Set(1, "NORMAL");
    attributes[22].Set(2, "DECAL_ID");
    attributes[23].Set(0, "COLOR_SCALE");
    attributes[24].Set(0, "RAMP_OFFSET");
    return &manager;
}
} // namespace src_m20

// --- Merged from zqsparticles_allow_inventory_weapon.cpp ---
namespace src_m21 {
namespace
{
struct Weapon;
struct Player;
struct Slot
{
    Weapon* entity;
    unsigned serial;
    byte pad[36];
};
struct Definition
{
    byte pad[0x264];
    int category;
};
struct Entry
{
    byte pad[0x10];
    Definition* definition;
};
struct Config
{
    byte pad[0x6c];
    int allowDuplicate;
};
extern "C" Slot g_Slots_14241F1A8[];
extern "C" Entry* g_Definitions_142391238;
extern "C" Config* g_Config_14232B748;
extern "C" Weapon* FindInventoryWeapon_140B544E0(void*, const char*);
extern "C" bool Player_MatchesWeaponName_140B52440(Player*, Weapon*);

template<class T, class Owner>
static FORCEINLINE const T& Field(const Owner* owner, size_t offset)
{
    return *reinterpret_cast<const T*>(reinterpret_cast<const byte*>(owner) + offset);
}

static FORCEINLINE Weapon* Resolve(unsigned handle)
{
    if (handle != ~0u)
    {
        const auto& slot = g_Slots_14241F1A8[static_cast<u16>(handle)];
        if (slot.serial == handle >> 16)
            return slot.entity;
    }
    return nullptr;
}

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    const auto* a = reinterpret_cast<const byte*>(left);
    const auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x)
                return 0;
        }
        else
        {
            if (!y)
                return x - y;
            if (x >= 'A' && x <= 'Z')
                x += 32;
            if (y >= 'A' && y <= 'Z')
                y += 32;
            if (x != y)
                return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x)
                return 0;
        }
        else
        {
            if (!y)
                return x - y;
            if (x >= 'A' && x <= 'Z')
                x += 32;
            if (y >= 'A' && y <= 'Z')
                y += 32;
            if (x != y)
                return x - y;
        }
    }
}
}

// @decomp va=0x140be4610 symbol=AllowInventoryWeapon_140BE4610 status=cleaned name=AllowInventoryWeapon subsys=particles
extern "C" DECOMP_NOINLINE bool AllowInventoryWeapon_140BE4610(Weapon* weapon, Player* player)
{
    if (!(Field<u64>(player, 0xae8) & Field<u64>(weapon, 0xae8)) || Field<int>(weapon, 0x3a0) != -1 || Field<byte>(player, 0x6ecc))
        return false;

    Weapon* primary = Resolve(Field<unsigned>(player, 0x16cc));
    if (primary && static_cast<unsigned>(Field<int>(weapon, 0x2750) - 1) > 4)
    {
        int type = Field<int>(primary, 0x2750);
        if (static_cast<unsigned>(type - 1) <= 4 && type != 3)
            return false;
        auto* definitions = g_Definitions_142391238;
        u64 definitionWordIndex;
        _addcarry_u64(0, Field<u16>(primary, 0x2948) * 3ull, 0, &definitionWordIndex);
        const auto* definition = *reinterpret_cast<Definition* const*>(reinterpret_cast<const byte*>(definitions) + definitionWordIndex * sizeof(void*) + offsetof(Entry, definition));
        if (definition->category == 2 && definitions[Field<u16>(weapon, 0x2948)].definition->category != 2)
            return false;
        if (!Compare_140466D30(&Field<char>(primary, 0x15b0), &Field<char>(weapon, 0x15b0)) &&
            Field<int>(primary, 0x157c) == Field<int>(weapon, 0x157c))
            return false;
    }
    else
    {
        const ptrdiff_t index = Field<int>(weapon, 0x19a0);
        if (static_cast<unsigned>(index) < 6)
        {
            Weapon* existing = Resolve(Field<unsigned>(player, 0x16b4 + index * 4));
            if (existing)
            {
                const int compared = Compare_140466D30(&Field<char>(weapon, 0x15b0), &Field<char>(existing, 0x15b0));
                if (!compared)
                    return _mm_cvtsi128_si32(_mm_cvtsi32_si128(compared));
            }
        }
    }

    if (!g_Config_14232B748->allowDuplicate)
    {
        Weapon* existing = FindInventoryWeapon_140B544E0(reinterpret_cast<byte*>(player) + 0x1688, &Field<char>(weapon, 0x15b0));
        if (existing && Field<int>(existing, 0x157c) == Field<int>(weapon, 0x157c))
            return false;
    }
    if (!Player_MatchesWeaponName_140B52440(player, weapon))
        return false;
    return (~Field<byte>(weapon, 0x230) & 1) != 0;
}
} // namespace src_m21

// --- Merged from zqsparticles_check_breakpoint.cpp ---
namespace src_m22 {
namespace
{
struct String
{
    union
    {
        char local[16];
        const char* allocated;
    };
    size_t size, capacity;

    FORCEINLINE const char* Data() const { return capacity < 16 ? local : allocated; }
};
struct Breakpoint
{
    byte pad[0x40];
    String condition;
};
struct Tree
{
    Breakpoint* head;
    size_t count;
};
struct Server
{
    byte pad[0xa58];
    Tree points;
};
struct Reference
{
    struct Methods
    {
        void* reserved;
        void (*Release)(Reference*);
    }* methods;
    unsigned count;
};
struct Value
{
    int type;
    unsigned reserved;
    Reference* ref;
};
struct VM
{
    byte pad[0x58];
    Value* root;
    byte pad60[0x28];
    Value* stack;
};

extern "C" void Assign_1401E1300(String*, const char*, size_t);
extern "C" void Release_1401E12A0(String*);
extern "C" Breakpoint** Find_140B29930(Tree*, Breakpoint**, const String*);
extern "C" Value* AssignValue_140B1D2D0(Value*, const Value*);
extern "C" bool EvaluateBreakpointCondition_140B259D0(Server*, VM*, const char*);
extern "C" void Report_140B28A60(Server*, VM*, int, const char*, const char*, const char*);
extern "C" void BreakLoop_140B279C0(Server*);
extern "C" const char g_Breakpoint_1414D5D50[];

static FORCEINLINE void Release(Reference* ref)
{
    if (--ref->count == 0)
        ref->methods->Release(ref);
}

}

// @decomp va=0x140b26820 symbol=CheckBreakpoint_140B26820 status=cleaned name=CheckBreakpoint subsys=particles
extern "C" DECOMP_NOINLINE void CheckBreakpoint_140B26820(Server* self, VM* vm, int line, const char* function, const char* file, unsigned frame)
{
    if (!self->points.count)
        return;
    String text;
    String emptyCondition;
    text.capacity = 15;
    emptyCondition.capacity = 15;
    text.size = 1;
    text.local[0] = text.local[1] = 0;
    emptyCondition.size = 1;
    emptyCondition.local[0] = emptyCondition.local[1] = 0;
    Assign_1401E1300(&text, file, strlen(file));
    Breakpoint* found;
    Find_140B29930(&self->points, &found, &text);
    if (found != self->points.head)
    {
        bool trigger = true;
        auto* condition = &found->condition;
        size_t capacity = found->condition.capacity;
        const char* data = capacity < 16 ? condition->local : condition->allocated;
        if (*data)
        {
            Value* root = vm->root;
            Value saved = *root;
            Value old = saved;
            unsigned referenced;
            _addcarry_u32(0, old.type & 0x8000000, 0, &referenced);
            Reference* ref = old.ref;
            if (referenced)
            {
                ++ref->count;
                root = vm->root;
            }
            AssignValue_140B1D2D0(root, &vm->stack[frame]);
            trigger = EvaluateBreakpointCondition_140B259D0(self, vm, condition->Data());
            root = vm->root;
            if (referenced)
                ++ref->count;
            if (root->type & 0x8000000)
            {
                auto* prev = root->ref;
                *root = saved;
                Release(prev);
            }
            else
                *root = saved;
            if (!trigger)
            {
                if (referenced)
                    Release(ref);
                goto Cleanup;
            }
            if (referenced)
                Release(ref);
        }
        Report_140B28A60(self, vm, line, function, g_Breakpoint_1414D5D50, nullptr);
        BreakLoop_140B279C0(self);
    }
Cleanup:
    Release_1401E12A0(&emptyCondition);
    Release_1401E12A0(&text);
}
} // namespace src_m22

// --- Merged from zqsparticles_client_info.cpp ---
namespace src_m23 {
// Updates player information from client settings.

namespace
{
struct Player
{
    byte pad[0x58];
    short index;
    byte pad2[0x5960 - 0x5a];
    char name[256];
    byte pad3[0x5e74 - 0x5a60];
    bool connectionFlag;
    byte pad4[0x612c - 0x5e75];
    bool hasMic, inPartyChat, hasPartialInstall, discardedAssets;
};
struct ClientInfo
{
    struct
    {
        void* pad0[15];
        bool (*GetConnectionFlag)(ClientInfo*, int);
        void* pad1[32];
        const char* (*GetSetting)(ClientInfo*, int, const char*);
        const char* (*GetName)(ClientInfo*, int);
    }* methods;
};
struct Server
{
    byte pad[0x78];
    struct
    {
        byte pad[0x40];
        short dirty[1];
    }* entities;
};

extern "C" ClientInfo* g_ClientInfo_14D4EC388;
extern "C" Server* g_Server_14D4EC368;
extern "C" int ParseInt_1411ADD80(const char*);
extern "C" void CopyName_1405A0620(char*, const char*, size_t);

static FORCEINLINE int GetClientIndex(const Player* player)
{
    const short index = player->index;
    return index != -1 ? index : 0;
}

static FORCEINLINE bool GetSetting(const Player* player, const char* key)
{
    return ParseInt_1411ADD80(g_ClientInfo_14D4EC388->methods->GetSetting(g_ClientInfo_14D4EC388, GetClientIndex(player), key)) != 0;
}

static FORCEINLINE void SetFlag(Player* player, bool& field, bool value)
{
    if (field != value)
    {
        const short index = player->index;
        if (index != -1)
            _InterlockedOr16(&g_Server_14D4EC368->entities->dirty[index], 0x200);
        field = value;
    }
}
}

// @decomp va=0x140bb47a0 symbol=UpdateClientInfo_140BB47A0 status=cleaned name=UpdateClientInfo subsys=particles
extern "C" DECOMP_NOINLINE void UpdateClientInfo_140BB47A0(void*, Player* player)
{
    char* buffer = reinterpret_cast<char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(player->name))));
    const char* name = g_ClientInfo_14D4EC388->methods->GetName(g_ClientInfo_14D4EC388, GetClientIndex(player));
    if (strcmp(buffer, name) && name)
        CopyName_1405A0620(buffer, name, sizeof(player->name));

    SetFlag(player, player->hasMic, GetSetting(player, "hasMic"));
    SetFlag(player, player->inPartyChat, GetSetting(player, "inPartyChat"));
    auto* info = g_ClientInfo_14D4EC388;
    int partial = ParseInt_1411ADD80(info->methods->GetSetting(info, GetClientIndex(player), "hasPartialInstall"));
    info = g_ClientInfo_14D4EC388;
    const char* key = "hasAnyAssetsWithDiscardedStreamableData";
    player->hasPartialInstall = partial != 0;
    int index = GetClientIndex(player);
    const auto* methods = info->methods;
    int discarded = ParseInt_1411ADD80(methods->GetSetting(info, index, key));
    info = g_ClientInfo_14D4EC388;
    player->discardedAssets = discarded != 0;
    index = GetClientIndex(player);
    methods = info->methods;
    SetFlag(player, player->connectionFlag, methods->GetConnectionFlag(info, index));
}
} // namespace src_m23
