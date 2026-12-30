// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "game/server/entity_handle_lookup.h"
#include <float.h>

namespace
{
template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE byte* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const auto& entry = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

struct State
{
    virtual void Changed(void*);
};

struct Target
{
    byte* entity;
    byte pad[8];
    float amount;
    int reserved;
    int locks;
    float start, end;
    byte tail[12];
};

extern "C" bool CanLock_140FBB040(byte*, byte*);

struct SmartState : State
{
    int count;
    u32 handles[8];
    float amount[8];
    byte reserved[64];
    int locks[8];
    float start[8], end[8];
};

struct Weapon { byte reserved[0x1340]; SmartState state; };

template<class T>
static FORCEINLINE void SetValue(Weapon* self, T* array, int index, T value)
{
    if (value != array[index])
    {
        self->state.Changed(array + index);
        array[index] = value;
    }
}

}

// @decomp va=0x140fb5140 symbol=UpdateSmartTargets_140FB5140 status=cleaned name=UpdateSmartTargets subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void UpdateSmartTargets_140FB5140(Weapon* self, Target* targets, size_t count)
{
    size_t limit = count < 8 ? count : 8;
    size_t cursor = 0;
    for (int i = 0; i < 8; ++i)
    {
        byte* entity = nullptr;
        float amount = 0.f, start = -FLT_MAX, end = -FLT_MAX;
        int locks = 0;
        while (cursor < limit)
        {
            Target& t = targets[cursor];
            if (t.entity)
            {
                byte* candidate = t.entity;
                bool valid = CanLock_140FBB040(reinterpret_cast<byte*>(self), candidate);
                if (t.locks || t.amount != 0.f || valid)
                {
                    using Method = byte*(*)(byte*);
                    byte* owner = Field<Method*>(candidate, 0)[0x480 / 8](candidate);
                    entity = owner ? owner : candidate;
                    amount = t.amount;
                    locks = t.locks;
                    start = t.start;
                    end = t.end;
                    ++cursor;
                    break;
                }
            }
            ++cursor;
        }
        self = reinterpret_cast<Weapon*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self))));
        u32* handles = self->state.handles;
        if (entity != Resolve(handles[i]))
        {
            self->state.Changed(handles + i);
            if (entity)
                handles[i] = Field<u32>(entity, 8);
            else
                handles[i] = ~0u;
        }
        SetValue(self, self->state.amount, i, amount);
        SetValue(self, self->state.locks, i, locks);
        SetValue(self, self->state.start, i, start);
        SetValue(self, self->state.end, i, end);
    }
    if (self->state.count != int(cursor))
    {
        self->state.Changed(&self->state.count);
        self->state.count = int(cursor);
    }
}
