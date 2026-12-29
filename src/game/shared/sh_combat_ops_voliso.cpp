// @decomp-flags /volatile:iso
// Weapon entity factory helper.
#include <intrin.h>
#include "tier0/platform.h"

namespace WeaponFactoryW3J {

struct Allocator {
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
};

struct Entity {
    struct Methods {
        void* first;
        void (*Destroy)(Entity*, int);
        void* reserved[23];
        bool (*Init)(Entity*, const char*);
    }* methods;
};

extern "C" {
extern Allocator* g_pMemAlloc_w3jwf;
extern Entity::Methods g_methods_14159D1D8_w3jwf;
Allocator* CreateGlobalMemAlloc_140462930_w3jwf();
void* FactoryMemset_14119FFD0_w3jwf(void*, int, size_t);
Entity* ConstructEntity_140CE3770_w3jwf(void*, bool);
}

static FORCEINLINE void* Allocate(size_t size) {
    if (!g_pMemAlloc_w3jwf)
        g_pMemAlloc_w3jwf = CreateGlobalMemAlloc_140462930_w3jwf();
    void* storage = g_pMemAlloc_w3jwf->Allocate(size);
    FactoryMemset_14119FFD0_w3jwf(storage, 0, size);
    return storage;
}

static FORCEINLINE Entity* AsEntity(void* storage) {
    return reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
}

} // namespace WeaponFactoryW3J

using namespace WeaponFactoryW3J;

// @decomp va=0x140f82da0 size=197 status=cleaned symbol=Weapon_CreateEntity_w3j
extern "C" DECOMP_NOINLINE void* Weapon_CreateEntity_w3j(void*, const char* name) {
    void* storage = Allocate(0xb30);
    Entity* entity = AsEntity(storage);
    if (storage) {
        ConstructEntity_140CE3770_w3jwf(entity, false);
        entity->methods = &g_methods_14159D1D8_w3jwf;
        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(entity) + 0xb14) = 0;
        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(entity) + 0xb18) = 0;
        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(entity) + 0xb1c) = 0;
        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(entity) + 0xb20) = 0;
    } else {
        entity = nullptr;
    }
    if (!entity->methods->Init(entity, name)) {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}
