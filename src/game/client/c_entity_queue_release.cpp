// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Attachment
{
    struct Methods
    {
        void* reserved[0x810/8];
        void (*Enable)(Attachment*, bool);
    }* methods;
};
struct ClientObject
{
    struct Methods
    {
        void* reserved[0x110/8];
        Attachment* (*GetAttachment)(ClientObject*);
        void* padding[(0x3c0-0x118)/8];
        bool (*IsActive)(ClientObject*);
    }* methods;
    byte pad08[0x10];
    struct Networkable
    {
        struct Methods
        {
            void* reserved[2];
            void (*Release)(Networkable*);
        }* methods;
    } networkable;
    byte pad20[0x38];
    u32 state;
    byte pad5C[0x452-0x5c];
    bool activeMode, pending;
    u32 reserved;
    struct Collision
    {
        byte pad[0x28];
        u32 flags;
    } collision;
    byte pad484[0x7fc-0x484];
    bool active;
    byte pad7FD[0x8e0-0x7fd];
    u16 slot;
};
struct Queue
{
    byte reserved[0x100028];
    ClientObject* entries[0x8000];
};
extern "C" Queue g_Queue_167F60940;
extern "C" long g_Count_168060960;
extern "C" bool g_ReleaseImmediately_14171DC2D;
extern "C" void UpdateAttachment_1407CC1C0(Attachment*);
extern "C" void RefreshAttachment_1407CDBA0(Attachment*);
extern "C" void NotifyCollision_1407F12F0(ClientObject::Collision*);

static FORCEINLINE void AddFlags(ClientObject::Collision* collision, u32 mask)
{
    const u32 original = collision->flags;
    const u32 flags = original | mask;
    if (flags != original)
    {
        const u32 changed = flags ^ collision->flags;
        collision->flags = flags;
        if (changed & 0x80)
            NotifyCollision_1407F12F0(collision);
    }
}
}

// @decomp va=0x1406207f0 symbol=QueueRelease_1406207F0 status=cleaned name=QueueRelease subsys=client_entities
extern "C" DECOMP_NOINLINE void QueueRelease_1406207F0(ClientObject* obj)
{
    if (obj->state & 1)
        return;
    if (obj->methods->GetAttachment(obj))
    {
        auto* attachment = obj->methods->GetAttachment(obj);
        attachment->methods->Enable(attachment, true);
        UpdateAttachment_1407CC1C0(attachment);
        RefreshAttachment_1407CDBA0(attachment);
    }
    obj->state |= 1;
    if (obj->active || obj->methods->IsActive(obj))
    {
        AddFlags(&obj->collision, 4);
        obj->activeMode = false;
        obj->pending = false;
    }
    if (!g_ReleaseImmediately_14171DC2D)
    {
        if (obj->slot == 0xffff)
        {
            long index = _InterlockedExchangeAdd(&g_Count_168060960, 1);
            u64 slot;
            _addcarry_u64(0, s64(index), 0, &slot);
            u64 address;
            _addcarry_u64(0, reinterpret_cast<u64>(&g_Queue_167F60940), 0, &address);
            reinterpret_cast<Queue*>(address)->entries[slot] = obj;
            obj->slot = static_cast<u16>(index);
        }
    }
    else
    {
        obj->networkable.methods->Release(&obj->networkable);
    }
}
