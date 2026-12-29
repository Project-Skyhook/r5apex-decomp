// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace EntityTransfer
{
struct Vector { unsigned x, y, z; };
struct Entity
{
    void** methods;
    unsigned handle;
    byte beforeFlags[0x230 - 0xc];
    unsigned flags;
    byte beforeParent[0x310 - 0x234];
    unsigned parent;
    byte beforeMinimum[0x338 - 0x314];
    Vector minimum, maximum;
    byte beforeCollision[0x354 - 0x350];
    byte collision;
    byte beforeOrigin[0x450 - 0x355];
    Vector origin, angles;
    byte beforePass[0x5d8 - 0x468];
    int pass;
    byte saveParent;
};
struct Data
{
    Data* next;
    byte beforeFields[0x5f18 - 8];
    unsigned fieldStart;
    Vector origin, angles;
    byte beforeMinimum[0x5f48 - 0x5f34];
    Vector minimum, maximum;
    byte beforeEnd[0x64f8 - 0x5f60];
    unsigned fieldEnd;
};
struct EntityEntry { Entity* entity; unsigned generation; byte pad[36]; };
struct DataEntry { byte pad[0x10]; Data* data; };
struct Transfer
{
    byte prefix[8];
    DataEntry* table;
    byte beforeHead[0x38 - 0x10];
    Data* head;
    byte beforeMode[0x50 - 0x40];
    int mode;
};

extern "C" EntityEntry handles_14241F1A8[];
extern "C" unsigned short FindTransferIndex_140E5AF70(Transfer*, unsigned*);
extern "C" bool PrepareTransfer_140DE8750(Transfer*, Entity*, Data*, Entity*, void*, int);
extern "C" void RefreshTransform_140D00790(Entity*);
extern "C" bool TransferFields_140DE5B90(Transfer*, Entity*, Data*, unsigned*, unsigned*);

static FORCEINLINE void CopyVector(Vector& destination, const volatile Vector& source)
{
    destination.x = source.x;
    destination.y = source.y;
    destination.z = source.z;
}

static FORCEINLINE Entity* Resolve(unsigned handle)
{
    EntityEntry& entry = handles_14241F1A8[static_cast<unsigned short>(handle)];
    Entity* entity;
    if (entry.generation == handle >> 16)
        entity = entry.entity;
    else
        entity = nullptr;
    _ReadWriteBarrier();
    return entity;
}
}

// @decomp va=0x140de84d0 symbol=TransferEntity_140DE84D0 status=matched subsys=server_and_world
extern "C" void TransferEntity_140DE84D0(EntityTransfer::Transfer* transfer,
    EntityTransfer::Entity* entity, EntityTransfer::Data* data, EntityTransfer::Entity* root,
    int pass, void* context, int options)
{
    using namespace EntityTransfer;
    const int currentPass = pass;
    entity->pass = currentPass;
    if (root == entity)
        return;

    if (transfer->mode != 12)
    {
        unsigned parentHandle = entity->parent;
        if (parentHandle != ~0u)
        {
            Entity* parent = Resolve(parentHandle);
            while (parent)
            {
                if (parent->saveParent ||
                    reinterpret_cast<bool(*)(Entity*)>(parent->methods[0x2e8 / 8])(parent))
                {
                    if (parent->pass == entity->pass)
                        break;
                    unsigned handle = parent->handle;
                    unsigned index = FindTransferIndex_140E5AF70(transfer, &handle);
                    if (index != 0xffff)
                    {
                        TransferEntity_140DE84D0(transfer, parent, transfer->table[index].data,
                                                root, currentPass, context, options);
                        break;
                    }
                }
                parentHandle = parent->parent;
                if (parentHandle == ~0u)
                    break;
                parent = Resolve(parentHandle);
            }
        }
    }

    if (!PrepareTransfer_140DE8750(transfer, entity, data, root, context, options))
        return;

    if (static_cast<byte>(entity->flags >> 11) & 1)
        RefreshTransform_140D00790(entity);
    CopyVector(data->origin, entity->origin);
    if (static_cast<byte>(entity->flags >> 11) & 1)
        RefreshTransform_140D00790(entity);
    CopyVector(data->angles, entity->angles);
    if (entity->collision != 6)
    {
        CopyVector(data->minimum, entity->minimum);
        CopyVector(data->maximum, entity->maximum);
    }

    if (TransferFields_140DE5B90(transfer, entity, data, &data->fieldStart, &data->fieldEnd))
    {
        data->next = transfer->head;
        transfer->head = data;
    }
}
