// @decomp-flags /volatile:iso
// Source Engine game/shared: CEntityFactory::CreateMissile implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace MissileFactory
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
    byte data[0x2560 - 8];
};
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
extern Entity::Methods methods_1415A35B0;
extern void Construct_140FA9F40(Entity*);
extern float origin_167215060[3];
extern byte* globals_14D4EC368;
extern byte* setting_1427D0548;
extern byte* setting_1427CFEA8;
template<class T> static FORCEINLINE T& Field(byte* p, size_t offset)
{
    return *reinterpret_cast<T*>(p + offset);
}
}
using namespace MissileFactory;

// @decomp va=0x140fdf2d0 symbol=CreateMissile_140FDF2D0 status=cleaned name=CEntityFactory::CreateMissile subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CreateMissile_140FDF2D0(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0x2560);
    Clear_14119FFD0(storage, 0, 0x2560);
    auto entity = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140FA9F40(entity);
        entity->methods = &methods_1415A35B0;
        _ReadWriteBarrier();
        byte* p = reinterpret_cast<byte*>(entity);
        Field<int>(p, 0x24c8) = -1;
        Field<u64>(p, 0x24dc) = 0;
        Field<int>(p, 0x24d8) = 0;
        Field<int>(p, 0x2554) = -1;
        Field<volatile u16>(p, 0x24f0) = 0;
        p[0x24f2] = 0;
        p[0x23cd] = 0;
        Field<u64>(p, 0x24ac) = 0;
        Field<float>(p, 0x24cc) = origin_167215060[0];
        Field<float>(p, 0x24d0) = origin_167215060[1];
        Field<float>(p, 0x24d4) = origin_167215060[2];
        Field<void*>(p, 0x1228) = nullptr;
        if (p[0x24e4])
        {
            short index = Field<short>(p, 0x58);
            if (index != -1)
            {
                short* flags = Field<short*>(globals_14D4EC368, 0x78);
                _InterlockedOr16(flags + index + 32, 0x200);
            }
            p[0x24e4] = 0;
        }
        p[0x2400] = 0;
        Field<int>(p, 0x2470) = Field<int>(setting_1427D0548, 0x68);
        float value = Field<float>(setting_1427CFEA8, 0x68);
        Field<float>(p, 0x24b4) = value;
        Field<float>(p, 0x24b8) = value;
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
