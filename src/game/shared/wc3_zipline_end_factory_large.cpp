// @decomp-flags /volatile:iso
// Source Engine game/shared: CEntityFactory::CreateZiplineEnd implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace ZiplineEndFactory
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
};
struct Entity
{
    struct Methods
    {
        void* first;
        void (*destroy)(Entity*, int);
        void* reserved[23];
        bool (*init)(Entity*, const char*);
    }* methods;
    byte data[0xb30 - 8];
};
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
struct Vector { float x, y, z; };
extern const Vector invalidVector_141F06DE0;
extern Entity::Methods methods_1415A7D60;
extern void Construct_140CE3770(Entity*, bool);
}
using namespace ZiplineEndFactory;

// @decomp va=0x140fdf1e0 symbol=CreateZiplineEnd_140FDF1E0 status=cleaned name=CEntityFactory::CreateZiplineEnd subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CreateZiplineEnd_140FDF1E0(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0xb30);
    Clear_14119FFD0(storage, 0, 0xb30);
    auto entity = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140CE3770(entity, false);
        entity->methods = &methods_1415A7D60;
        _ReadWriteBarrier();
        byte* p = reinterpret_cast<byte*>(entity);
        *reinterpret_cast<int*>(p + 0xb10) = 0;
        *reinterpret_cast<int*>(p + 0xb18) = -1;
        *reinterpret_cast<Vector*>(p + 0xb1c) = invalidVector_141F06DE0;
        *reinterpret_cast<int*>(p + 0x320) = 1;
    }
    else
        entity = nullptr;
    if (!entity->methods->init(entity, name))
    {
        entity->methods->destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<byte*>(entity) + 0x40;
}
