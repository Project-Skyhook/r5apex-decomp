// Consolidated Source Engine decompilation unit.
#include "decomp_types.h"
#include "vscript/script_numeric.h"
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from zqan_switch.cpp ---
namespace src_m0 {
// Animation: switch from the current offhand to the selected weapon.
namespace
{
struct Entry { u8* entity; u32 serial; u8 pad[20]; };
extern "C" Entry g_Entries_141F33F58[];
extern "C" void Select_1407CFBF0(u8*,u32,u8*);
extern "C" void Lower_140A43B60(u8*,bool);
extern "C" void Raise_140A44520(u8*,int,bool);
extern "C" bool Ready_140A5AC80(u8*);
extern "C" void Begin_140A44E00(u8*,bool);
extern "C" void Set_140A4D620(u8*,u64,u64);
extern "C" u8 State_140869300(u8*);
extern "C" void Update_140A5B180(u8*);
extern "C" void Restore_140A43910(u8*,int);
extern "C" bool Active_140A3DDB0(u8*);
extern "C" void Queue_1407CF820(u8*,u32,u8*,u8);
template<class T> T& field(u8* obj,int offset) { return *reinterpret_cast<T*>(obj+offset); }
using Query = u8*(*)(u8*);
inline u8* Resolve(u32 handle)
{
    if (handle != ~0u)
    {
        auto& entry = g_Entries_141F33F58[handle & 65535];
        if (entry.serial == (handle >> 16))
            return entry.entity;
    }
    return nullptr;
}
inline u8* GetOffhand(u8* self, u32 index)
{
    const s8 slot = reinterpret_cast<s8*>(self + 0x1716)[index];
    if (slot == -1)
        return nullptr;
    auto* inventory = (*reinterpret_cast<Query**>(self))[0x850 / 8](self);
    if (u8(slot) >= 6)
        return nullptr;
    const u32 handle = reinterpret_cast<u32*>(inventory + 0x2C)[slot];
    return Resolve(handle);
}
}

// @decomp va=0x1407cfd80 symbol=SwitchOffhand_1407CFD80 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void SwitchOffhand_1407CFD80(u8* self,u32 slot)
{
    auto* selected = GetOffhand(self,slot);
    auto* inventory = (*reinterpret_cast<Query**>(self))[0x848/8](self);
    auto* old = Resolve(reinterpret_cast<u32*>(inventory+0x44)[slot]);
    const int before = old ? field<int>(old,0x1344) : 0;
    const u8 pending = (self+0x1719)[slot];
    Select_1407CFBF0(self,slot,selected);
    const int after = old ? field<int>(old,0x1344) : 0;
    auto* player = (*reinterpret_cast<Query**>(self))[0x550/8](self);
    auto* info = field<u8*>(selected,0x16b8);
    if (field<int>(selected,0x27e0) == 3)
    {
        if (pending)
        {
            selected[0x13a8] = true;
            Raise_140A44520(selected,0,false);
            if (pending == 1)
                selected[0x13a5] = true;
        }
        else if (!Ready_140A5AC80(selected) || !info[0x277])
        {
            selected[0x13a8] = true;
            Raise_140A44520(selected,0,false);
        }
        else goto check;
        goto done;
    }
check:
    if (info[0x277])
        Begin_140A44E00(selected,true);
    else if (field<int>(selected,0x27e0) == 4)
    {
        Set_140A4D620(selected,field<u64>(selected,0x1ad8),field<u64>(selected,0x1ae0));
        if (player)
        {
            auto state = State_140869300(player);
            if (player[0x32cb] != state)
            {
                player[0x32cb] = state;
                player[0x32d3] = true;
            }
        }
        Update_140A5B180(selected);
    }
    else
    {
        bool lower;
        if (old) lower = field<bool>(old,0x19f5);
        else lower = false;
        Lower_140A43B60(selected,lower);
    }
done:
    if (old)
        Restore_140A43910(old,before);
    const bool active = old && Active_140A3DDB0(old) &&
        (field<int>(old,0x27e0) != 3 || !old[0x1b0b]);
    if (field<int>(selected,0x27e0) != 3 && old && old != selected && active)
        Queue_1407CF820(self,slot,old,2);
    if (old)
        Restore_140A43910(old,after);
}
} // namespace src_m0

// --- Merged from zqan_syncevent.cpp ---
namespace src_m1 {
// Sync an animation script event.

using namespace ScriptNumeric;
extern Value g_sqNullValue_142348B20;

static FORCEINLINE void PushNull(VM* vm)
{
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    Value& slot = *reinterpret_cast<Value*>(address);
    if (g_sqNullValue_142348B20.type & 0x08000000)
        ++g_sqNullValue_142348B20.object->refs;
    ReplaceSlot(slot, g_sqNullValue_142348B20);
}

namespace
{
struct ScriptVM { void* table; VM* vm; };
struct Event { byte pad[0x180]; Value object; };
struct Data { byte pad[0x104]; char value[256], name[256]; float start,end; };
struct Sync { u32 handle; char name[64]; int sequence; float start,end; };
struct Actor { byte pad[0xf2c]; int sequence; byte gap[0x12a8-0xf30]; Sync* sync[8]; int count; };
extern "C" ScriptVM* g_ScriptVM_14D4D9700;
extern "C" Value* g_Callback_141722688;
extern "C" void Invoke_141055F90(ScriptVM*,int,bool);
extern "C" void PushString_141061B50(VM*,const char*,int);
extern "C" int g_Index_142317528;
extern "C" void SetMember_1410633B0(VM*,int);
static FORCEINLINE void PushObject(VM* vm,const Value& src)
{
    Value tmp = src;
    if (tmp.type & 0x8000000)
        ++tmp.object->refs;
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    Value& slot = *reinterpret_cast<Value*>(address);
    if (tmp.type & 0x8000000)
        ++tmp.object->refs;
    ReplaceSlot(slot,tmp);
    if (tmp.type & 0x8000000)
    {
        auto* ref = tmp.object;
        _addcarry_u32(0,ref->refs,0xffffffffu,&ref->refs);
        if (!ref->refs)
            ref->Release();
    }
}
static FORCEINLINE void Pop(VM* vm)
{
    unsigned index = vm->top - 1;
    vm->top = index;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), u64(vm->stack), &address);
    Value& value = *reinterpret_cast<Value*>(address);
    u32 type = value.type;
    value.type = 0x1000001;
    reinterpret_cast<u32*>(&value)[1] = 0;
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type & 0x8000000)))
    {
        auto* ref = value.object;
        value.object = nullptr;
        _addcarry_u32(0,ref->refs,0xffffffffu,&ref->refs);
        if (!ref->refs)
            ref->Release();
    }
    else
        value.object = nullptr;
}
}
// @decomp va=0x1407cd930 symbol=SyncEvent_1407CD930 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void SyncEvent_1407CD930(Actor* self,Data* data,Event* event)
{
    auto* vm = g_ScriptVM_14D4D9700->vm;
    PushObject(vm,*g_Callback_141722688);
    PushNull(vm);
    PushObject(vm,event->object);
    PushString_141061B50(vm,data->value,-1);
    SetMember_1410633B0(vm,g_Index_142317528);
    Invoke_141055F90(g_ScriptVM_14D4D9700,2,false);
    Pop(vm);
    for (int i=0;i<self->count;++i)
    {
        auto* sync = self->sync[i];
        if (sync && !strcmp(sync->name,data->name))
        {
            sync->start = data->start;
            sync->end = data->end;
            sync->sequence = self->sequence;
        }
    }
}
} // namespace src_m1

// --- Merged from zqan_weapon_attachment.cpp ---
namespace src_m2 {
namespace
{
struct Vector { float x, y, z; };
struct Matrix { float rows[3][4]; };
struct Renderable { void** methods; };
struct Entity
{
    void** methods;
    byte pad[8];
    Renderable renderer;
    byte gap[0xe78 - 0x18];
    int attachment;
};
union Handle { unsigned h; struct { u16 index, serial; }; };
struct Inventory { byte pad[0x44]; Handle handle; };
struct Weapon { byte pad[0x2a80]; Renderable* model; };
struct Entry { Weapon* weapon; unsigned serial; byte pad[20]; };
extern "C" Entry g_Entities_141F33F58[];
extern "C" void MatrixAngles_14042AAA0(const Matrix*, Vector*);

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


// @decomp va=0x1407c5110 symbol=GetWeaponAttachment_1407C5110 status=cleaned name=GetWeaponAttachment subsys=animation
extern "C" DECOMP_NOINLINE bool GetWeaponAttachment_1407C5110(Entity* self, Vector* origin, Vector* angles)
{
    using GetInventory = Inventory* (*)(Entity*);
    using GetOffset = const Matrix* (*)(Renderable*);
    using GetAttachment = bool (*)(Renderable*, int, Matrix*);

    int index = self->attachment;
    if (index <= 0)
        return false;
    const Handle& key = reinterpret_cast<GetInventory>(self->methods[0x848 / 8])(self)->handle;
    Handle copy = {key.h};
    unsigned h = key.h;
    if (key.h == ~0u)
        return false;
    _ReadWriteBarrier();
    Entry& entry = g_Entities_141F33F58[h & 0xffff];
    if (entry.serial != copy.serial || !entry.weapon)
        return false;
    Renderable* model = entry.weapon->model;
    if (!model)
        return false;
    const Matrix* offset = reinterpret_cast<GetOffset>(model->methods[0x730 / 8])(model);
    if (!offset)
        return false;

    Matrix world;
    reinterpret_cast<GetAttachment>(self->renderer.methods[0xe0 / 8])(&self->renderer, index, &world);
    __m128 mask = _mm_load_ps(reinterpret_cast<const float*>(kTranslationMask));
    __m128 i = LoadRow(world.rows[0]);
    __m128 k = LoadRow(world.rows[2]);
    __m128 j = LoadRow(world.rows[1]);
    __m128 a = LoadRow(offset->rows[0]);
    __m128 b = LoadRow(offset->rows[1]);
    __m128 c = LoadRow(offset->rows[2]);
    __m128 x = MultiplyRow(i, a, b, c, mask);
    __m128 y = MultiplyRow(j, a, b, c, mask);
    __m128 z = MultiplyRow(k, a, b, c, mask);
    _mm_storeu_ps(world.rows[0], x);
    _mm_storeu_ps(world.rows[1], y);
    _mm_storeu_ps(world.rows[2], z);
    MatrixAngles_14042AAA0(&world, angles);
    origin->x = x.m128_f32[3];
    origin->y = y.m128_f32[3];
    origin->z = z.m128_f32[3];
    return true;
}
} // namespace src_m2

// --- Merged from zqnt_detach.cpp ---
namespace src_m3 {
// Detach an animation script instance and queue its handles for cleanup.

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
    FORCEINLINE ObjectPtr(const Object& other)
    {
        static_cast<Object&>(*this) = other;
        if (type & 0x08000000u)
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
extern "C" int Throw_1410651E0(VM*, const char*);
struct Entry
{
    byte* entity;
    u16 prev, next;
};

struct PendingList
{
    Entry* nodes;
    u16 capacity;
    byte reserved[14];
    u16 head, tail, free, count, allocated, last;

    FORCEINLINE bool Contains(u16 i) const
    {
        if (i >= capacity || i > last)
            return false;
        return nodes[i].prev != i;
    }

    FORCEINLINE void Append(u16 i, byte* entity)
    {
        if (i == 0xffff)
            return;
        if (Contains(i))
        {
            Entry* old = &nodes[i];
            if (old->prev != 0xffff)
                nodes[old->prev].next = old->next;
            else
                head = old->next;
            if (old->next != 0xffff)
                nodes[old->next].prev = old->prev;
            else
                tail = old->prev;
            old->prev = old->next = i;
            --count;
        }

        Entry* node = &nodes[i];
        node->next = 0xffff;
        u16 prev = tail;
        node->prev = tail;
        tail = i;
        if (prev == 0xffff)
            head = i;
        else
            nodes[prev].next = i;
        ++count;
        nodes[i].entity = entity;
    }
};


struct ScriptContext { byte pad[8]; VM *vm; };
struct Handles
{
    unsigned index, serial;
    Object *instance;
    void *owner;
};
struct Animation
{
    byte pad[8];
    unsigned handle;
    byte reserved[0x38 - 12];
    int state;
    byte padding[0x80 - 0x3c];
    Object *instance;
    void *owner;
};
extern "C"
{
extern ScriptContext *g_Context_14D4D9700;
extern Handles g_Handles_14D475650[];
extern bool g_Pending_14D4D5650[];
extern PendingList g_List_1422E8F60;
u16 Allocate_14084ACE0();
}
}

// @decomp va=0x1407d8d40 symbol=DetachScriptInstance_1407D8D40 status=cleaned name=DetachScriptInstance subsys=animation
extern "C" DECOMP_NOINLINE bool DetachScriptInstance_1407D8D40(Animation *self)
{
    if (self->state < 0)
        return false;
    ScriptContext *context = g_Context_14D4D9700;
    unsigned h = self->handle;
    unsigned low = _mm_cvtsi128_si32(_mm_cvtsi32_si128(u16(h)));
    unsigned index = h != ~0u ? low : 0xffff;

    Handles *entry = &g_Handles_14D475650[index];
    entry->index = unsigned(_mm_cvtsi128_si64(_mm_cvtsi64_si128(index)));
    entry->serial = self->handle >> 16;
    entry->instance = self->instance;
    entry->owner = self->owner;
    {
        VM *target = context->vm;
        target->Push(*entry->instance);
    }
    VM *vm = context->vm;
    ObjectPtr &value = vm->stack[vm->top - 1];
    if (!(value.type & 0x408000))
        Throw_1410651E0(vm, "the object is not a class instance");
    else
        *reinterpret_cast<void**>(reinterpret_cast<byte*>(value.ref) + 0x50) = nullptr;
    context->vm->Pop();
    g_List_1422E8F60.Append(Allocate_14084ACE0(), reinterpret_cast<byte*>(entry));
    g_Pending_14D4D5650[index] = true;
    return true;
}
} // namespace src_m3
