#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client network factory: client entity creation entry points.
// ---------------------------------------------------------------------------

namespace ClientEntityFactory
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
};

struct Entity
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Init(int, int, bool) = 0;
};

extern Allocator* g_pMemAlloc; // 0x14d40b538
extern "C" Allocator* CreateGlobalMemAlloc(); // 0x140462930
extern "C" void* FactoryMemset_14119FFD0(void*, int, size_t);

static FORCEINLINE void* Allocate(size_t size)
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    void* storage = g_pMemAlloc->Allocate(size);
    FactoryMemset_14119FFD0(storage, 0, size);
    return storage;
}

template<size_t Size, Entity* (*Construct)(void*)>
static FORCEINLINE void* Create(int index, int serial)
{
    void* storage = Allocate(Size);
    Entity* entity = storage ? Construct(storage) : nullptr;
    if (entity)
    {
        entity->Init(index, serial, true);
        return reinterpret_cast<u8*>(entity) + 0x18;
    }
    return nullptr;
}
}

using namespace ClientEntityFactory;

extern "C" Entity* EntityCtor_1405DD250(void*);

// @decomp va=0x1405db060 symbol=CreateClientEntity_1405DB060 status=cleaned name=CreateClientEntity_1405DB060 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_1405DB060(int index, int serial)
{
    return Create<0x1a40, EntityCtor_1405DD250>(index, serial);
}

extern "C" Entity* EntityCtor_1405E17E0(void*);

// @decomp va=0x1405e0e20 symbol=CreateClientEntity_1405E0E20 status=cleaned name=CreateClientEntity_1405E0E20 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_1405E0E20(int index, int serial)
{
    return Create<0xa80, EntityCtor_1405E17E0>(index, serial);
}

extern "C" Entity* EntityCtor_1405EB5A0(void*);

// @decomp va=0x1405e51f0 symbol=CreateClientEntity_1405E51F0 status=cleaned name=CreateClientEntity_1405E51F0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_1405E51F0(int index, int serial)
{
    return Create<0x1300, EntityCtor_1405EB5A0>(index, serial);
}

extern "C" Entity* EntityCtor_1405FCD60(void*);

// @decomp va=0x1405fd4e0 symbol=CreateClientEntity_1405FD4E0 status=cleaned name=CreateClientEntity_1405FD4E0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_1405FD4E0(int index, int serial)
{
    return Create<0x1680, EntityCtor_1405FCD60>(index, serial);
}

extern "C" Entity* EntityCtor_140602440(void*);

// @decomp va=0x140602a60 symbol=CreateClientEntity_140602A60 status=cleaned name=CreateClientEntity_140602A60 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_140602A60(int index, int serial)
{
    return Create<0x1880, EntityCtor_140602440>(index, serial);
}

extern "C" Entity* EntityCtor_1406161B0(void*);

// @decomp va=0x14060a0b0 symbol=CreateClientEntity_14060A0B0 status=cleaned name=CreateClientEntity_14060A0B0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_14060A0B0(int index, int serial)
{
    return Create<0xa00, EntityCtor_1406161B0>(index, serial);
}

extern "C" Entity* EntityCtor_1405B8F00(void*);

// @decomp va=0x140625e30 symbol=CreateClientEntity_140625E30 status=cleaned name=CreateClientEntity_140625E30 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_140625E30(int index, int serial)
{
    return Create<0xa40, EntityCtor_1405B8F00>(index, serial);
}

extern "C" Entity* EntityCtor_14062B7E0(void*);

// @decomp va=0x14062b740 symbol=CreateClientEntity_14062B740 status=cleaned name=CreateClientEntity_14062B740 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_14062B740(int index, int serial)
{
    return Create<0x1300, EntityCtor_14062B7E0>(index, serial);
}

extern "C" Entity* EntityCtor_140631AE0(void*);

// @decomp va=0x140631390 symbol=CreateClientEntity_140631390 status=cleaned name=CreateClientEntity_140631390 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_140631390(int index, int serial)
{
    return Create<0xa80, EntityCtor_140631AE0>(index, serial);
}

extern "C" Entity* EntityCtor_1406333F0(void*);

// @decomp va=0x1406327f0 symbol=CreateClientEntity_1406327F0 status=cleaned name=CreateClientEntity_1406327F0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_1406327F0(int index, int serial)
{
    return Create<0xb80, EntityCtor_1406333F0>(index, serial);
}

extern "C" Entity* EntityCtor_14063B7B0(void*);

// @decomp va=0x14063af10 symbol=CreateClientEntity_14063AF10 status=cleaned name=CreateClientEntity_14063AF10 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_14063AF10(int index, int serial)
{
    return Create<0xa80, EntityCtor_14063B7B0>(index, serial);
}

extern "C" Entity* EntityCtor_14063E860(void*);

// @decomp va=0x14063eac0 symbol=CreateClientEntity_14063EAC0 status=cleaned name=CreateClientEntity_14063EAC0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_14063EAC0(int index, int serial)
{
    return Create<0x1ac0, EntityCtor_14063E860>(index, serial);
}

extern "C" Entity* EntityCtor_140642860(void*);

// @decomp va=0x140640cd0 symbol=CreateClientEntity_140640CD0 status=cleaned name=CreateClientEntity_140640CD0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_140640CD0(int index, int serial)
{
    return Create<0xac0, EntityCtor_140642860>(index, serial);
}

extern "C" Entity* EntityCtor_1406483A0(void*);

// @decomp va=0x140647e40 symbol=CreateClientEntity_140647E40 status=cleaned name=CreateClientEntity_140647E40 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_140647E40(int index, int serial)
{
    return Create<0x1380, EntityCtor_1406483A0>(index, serial);
}

extern "C" Entity* EntityCtor_14068D1A0(void*);

// @decomp va=0x14068c3a0 symbol=CreateClientEntity_14068C3A0 status=cleaned name=CreateClientEntity_14068C3A0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_14068C3A0(int index, int serial)
{
    return Create<0x3080, EntityCtor_14068D1A0>(index, serial);
}

extern "C" Entity* EntityCtor_14068F520(void*);

// @decomp va=0x14068dd10 symbol=CreateClientEntity_14068DD10 status=cleaned name=CreateClientEntity_14068DD10 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_14068DD10(int index, int serial)
{
    return Create<0xac0, EntityCtor_14068F520>(index, serial);
}

extern "C" Entity* EntityCtor_1406928A0(void*);

// @decomp va=0x140690d30 symbol=CreateClientEntity_140690D30 status=cleaned name=CreateClientEntity_140690D30 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_140690D30(int index, int serial)
{
    return Create<0x1340, EntityCtor_1406928A0>(index, serial);
}

extern "C" Entity* EntityCtor_1406961D0(void*);

// @decomp va=0x140693df0 symbol=CreateClientEntity_140693DF0 status=cleaned name=CreateClientEntity_140693DF0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_140693DF0(int index, int serial)
{
    return Create<0x1400, EntityCtor_1406961D0>(index, serial);
}

extern "C" Entity* EntityCtor_1406CDDC0(void*);

// @decomp va=0x1406cd270 symbol=CreateClientEntity_1406CD270 status=cleaned name=CreateClientEntity_1406CD270 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_1406CD270(int index, int serial)
{
    return Create<0xb80, EntityCtor_1406CDDC0>(index, serial);
}

extern "C" Entity* EntityCtor_1406CF960(void*);

// @decomp va=0x1406cf270 symbol=CreateClientEntity_1406CF270 status=cleaned name=CreateClientEntity_1406CF270 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_1406CF270(int index, int serial)
{
    return Create<0xa40, EntityCtor_1406CF960>(index, serial);
}

extern "C" Entity* EntityCtor_1406E25C0(void*);

// @decomp va=0x1406e16e0 symbol=CreateClientEntity_1406E16E0 status=cleaned name=CreateClientEntity_1406E16E0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_1406E16E0(int index, int serial)
{
    return Create<0xb00, EntityCtor_1406E25C0>(index, serial);
}

extern "C" Entity* EntityCtor_1407EB130(void*);

// @decomp va=0x1407e8e10 symbol=CreateClientEntity_1407E8E10 status=cleaned name=CreateClientEntity_1407E8E10 subsys=animation
extern "C" DECOMP_NOINLINE void* CreateClientEntity_1407E8E10(int index, int serial)
{
    return Create<0xac0, EntityCtor_1407EB130>(index, serial);
}

extern "C" Entity* EntityCtor_1407E8970(void*);

// @decomp va=0x1407ec070 symbol=CreateClientEntity_1407EC070 status=cleaned name=CreateClientEntity_1407EC070 subsys=animation
extern "C" DECOMP_NOINLINE void* CreateClientEntity_1407EC070(int index, int serial)
{
    return Create<0xa00, EntityCtor_1407E8970>(index, serial);
}

extern "C" Entity* EntityCtor_1407EC990(void*);

// @decomp va=0x1407ec8f0 symbol=CreateClientEntity_1407EC8F0 status=cleaned name=CreateClientEntity_1407EC8F0 subsys=animation
extern "C" DECOMP_NOINLINE void* CreateClientEntity_1407EC8F0(int index, int serial)
{
    return Create<0xa40, EntityCtor_1407EC990>(index, serial);
}

extern "C" Entity* EntityCtor_1407F3710(void*);

// @decomp va=0x1407f3670 symbol=CreateClientEntity_1407F3670 status=cleaned name=CreateClientEntity_1407F3670 subsys=animation
extern "C" DECOMP_NOINLINE void* CreateClientEntity_1407F3670(int index, int serial)
{
    return Create<0x1400, EntityCtor_1407F3710>(index, serial);
}

extern "C" Entity* EntityCtor_140839F40(void*);

// @decomp va=0x140839ea0 symbol=CreateClientEntity_140839EA0 status=cleaned name=CreateClientEntity_140839EA0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_140839EA0(int index, int serial)
{
    return Create<0xe40, EntityCtor_140839F40>(index, serial);
}

extern "C" Entity* EntityCtor_140853A40(void*);

// @decomp va=0x1408530c0 symbol=CreateClientEntity_1408530C0 status=cleaned name=CreateClientEntity_1408530C0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_1408530C0(int index, int serial)
{
    return Create<0x1380, EntityCtor_140853A40>(index, serial);
}

extern "C" Entity* EntityCtor_1406C2FC0(void*);

// @decomp va=0x140885480 symbol=CreateClientEntity_140885480 status=cleaned name=CreateClientEntity_140885480 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_140885480(int index, int serial)
{
    return Create<0xf00, EntityCtor_1406C2FC0>(index, serial);
}

extern "C" Entity* EntityCtor_140886A00(void*);

// @decomp va=0x140886b80 symbol=CreateClientEntity_140886B80 status=cleaned name=CreateClientEntity_140886B80 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_140886B80(int index, int serial)
{
    return Create<0xd80, EntityCtor_140886A00>(index, serial);
}

extern "C" Entity* EntityCtor_14088ECE0(void*);

// @decomp va=0x14088e2a0 symbol=CreateClientEntity_14088E2A0 status=cleaned name=CreateClientEntity_14088E2A0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_14088E2A0(int index, int serial)
{
    return Create<0x1540, EntityCtor_14088ECE0>(index, serial);
}

extern "C" Entity* EntityCtor_14088E6E0(void*);

// @decomp va=0x140893f10 symbol=CreateClientEntity_140893F10 status=cleaned name=CreateClientEntity_140893F10 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_140893F10(int index, int serial)
{
    return Create<0x1580, EntityCtor_14088E6E0>(index, serial);
}

extern "C" Entity* EntityCtor_14089ACE0(void*);

// @decomp va=0x14089a550 symbol=CreateClientEntity_14089A550 status=cleaned name=CreateClientEntity_14089A550 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_14089A550(int index, int serial)
{
    return Create<0xa80, EntityCtor_14089ACE0>(index, serial);
}

extern "C" Entity* EntityCtor_14089BB90(void*);

// @decomp va=0x14089baf0 symbol=CreateClientEntity_14089BAF0 status=cleaned name=CreateClientEntity_14089BAF0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_14089BAF0(int index, int serial)
{
    return Create<0xa80, EntityCtor_14089BB90>(index, serial);
}

extern "C" Entity* EntityCtor_1408A5870(void*);

// @decomp va=0x1408a5770 symbol=CreateClientEntity_1408A5770 status=cleaned name=CreateClientEntity_1408A5770 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_1408A5770(int index, int serial)
{
    return Create<0xac0, EntityCtor_1408A5870>(index, serial);
}

extern "C" Entity* EntityCtor_14090CB20(void*);

// @decomp va=0x14090c9f0 symbol=CreateClientEntity_14090C9F0 status=cleaned name=CreateClientEntity_14090C9F0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_14090C9F0(int index, int serial)
{
    return Create<0xb40, EntityCtor_14090CB20>(index, serial);
}

extern "C" Entity* EntityCtor_14096B250(void*);

// @decomp va=0x140969af0 symbol=CreateClientEntity_140969AF0 status=cleaned name=CreateClientEntity_140969AF0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* CreateClientEntity_140969AF0(int index, int serial)
{
    return Create<0x1540, EntityCtor_14096B250>(index, serial);
}

extern "C" Entity* EntityCtor_1409C8D90(void*);

// @decomp va=0x1409c82d0 symbol=CreateClientEntity_1409C82D0 status=cleaned name=CreateClientEntity_1409C82D0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CreateClientEntity_1409C82D0(int index, int serial)
{
    return Create<0x1380, EntityCtor_1409C8D90>(index, serial);
}

extern "C" Entity* EntityCtor_1409CAB80(void*);

// @decomp va=0x1409c8380 symbol=CreateClientEntity_1409C8380 status=cleaned name=CreateClientEntity_1409C8380 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CreateClientEntity_1409C8380(int index, int serial)
{
    return Create<0x13c0, EntityCtor_1409CAB80>(index, serial);
}

extern "C" Entity* EntityCtor_1409EE090(void*);

// @decomp va=0x1409edc50 symbol=CreateClientEntity_1409EDC50 status=cleaned name=CreateClientEntity_1409EDC50 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CreateClientEntity_1409EDC50(int index, int serial)
{
    return Create<0xa40, EntityCtor_1409EE090>(index, serial);
}

extern "C" Entity* EntityCtor_1409FB780(void*);

// @decomp va=0x1409fa7a0 symbol=CreateClientEntity_1409FA7A0 status=cleaned name=CreateClientEntity_1409FA7A0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CreateClientEntity_1409FA7A0(int index, int serial)
{
    return Create<0xa80, EntityCtor_1409FB780>(index, serial);
}

extern "C" Entity* EntityCtor_140A048D0(void*);

// @decomp va=0x140a011e0 symbol=CreateClientEntity_140A011E0 status=cleaned name=CreateClientEntity_140A011E0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CreateClientEntity_140A011E0(int index, int serial)
{
    return Create<0x2900, EntityCtor_140A048D0>(index, serial);
}

extern "C" Entity* EntityCtor_140A0E370(void*);

// @decomp va=0x140a09030 symbol=CreateClientEntity_140A09030 status=cleaned name=CreateClientEntity_140A09030 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CreateClientEntity_140A09030(int index, int serial)
{
    return Create<0xa40, EntityCtor_140A0E370>(index, serial);
}

extern "C" Entity* EntityCtor_140A0E5A0(void*);

// @decomp va=0x140a090e0 symbol=CreateClientEntity_140A090E0 status=cleaned name=CreateClientEntity_140A090E0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CreateClientEntity_140A090E0(int index, int serial)
{
    return Create<0x1040, EntityCtor_140A0E5A0>(index, serial);
}

extern "C" void InitNetworkEntity_1406171F0(Entity*, int, int, bool);

extern "C" Entity* EntityCtor_1405E0510(void*);

// @decomp va=0x1405dfbc0 symbol=CreateClientEntity_1405DFBC0 status=cleaned name=CreateClientEntity_1405DFBC0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_1405DFBC0(int index, int serial)
{
    void* storage = Allocate(0xd80);
    Entity* entity = storage ? EntityCtor_1405E0510(storage) : nullptr;
    if (entity)
    {
        InitNetworkEntity_1406171F0(entity, index, serial, true);
        return reinterpret_cast<u8*>(entity) + 0x18;
    }
    return nullptr;
}

extern "C" Entity* EntityCtor_14066AF40(void*);

// @decomp va=0x1406529e0 symbol=CreateClientEntity_1406529E0 status=cleaned name=CreateClientEntity_1406529E0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_1406529E0(int index, int serial)
{
    void* storage = Allocate(0x41c0);
    Entity* entity = storage ? EntityCtor_14066AF40(storage) : nullptr;
    if (entity)
    {
        InitNetworkEntity_1406171F0(entity, index, serial, true);
        return reinterpret_cast<u8*>(entity) + 0x18;
    }
    return nullptr;
}

extern "C" Entity* EntityCtor_1406E6E20(void*);

// @decomp va=0x1406e5a80 symbol=CreateClientEntity_1406E5A80 status=cleaned name=CreateClientEntity_1406E5A80 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_1406E5A80(int index, int serial)
{
    void* storage = Allocate(0x1240);
    Entity* entity = storage ? EntityCtor_1406E6E20(storage) : nullptr;
    if (entity)
    {
        InitNetworkEntity_1406171F0(entity, index, serial, true);
        return reinterpret_cast<u8*>(entity) + 0x18;
    }
    return nullptr;
}

extern "C" Entity* EntityCtor_1407E19D0(void*);

// @decomp va=0x1407dd0f0 symbol=CreateClientEntity_1407DD0F0 status=cleaned name=CreateClientEntity_1407DD0F0 subsys=animation
extern "C" DECOMP_NOINLINE void* CreateClientEntity_1407DD0F0(int index, int serial)
{
    void* storage = Allocate(0x28c0);
    Entity* entity = storage ? EntityCtor_1407E19D0(storage) : nullptr;
    if (entity)
    {
        InitNetworkEntity_1406171F0(entity, index, serial, true);
        return reinterpret_cast<u8*>(entity) + 0x18;
    }
    return nullptr;
}

extern "C" Entity* EntityCtor_1407E25B0(void*);

// @decomp va=0x1407e37d0 symbol=CreateClientEntity_1407E37D0 status=cleaned name=CreateClientEntity_1407E37D0 subsys=animation
extern "C" DECOMP_NOINLINE void* CreateClientEntity_1407E37D0(int index, int serial)
{
    void* storage = Allocate(0x4c40);
    Entity* entity = storage ? EntityCtor_1407E25B0(storage) : nullptr;
    if (entity)
    {
        InitNetworkEntity_1406171F0(entity, index, serial, true);
        return reinterpret_cast<u8*>(entity) + 0x18;
    }
    return nullptr;
}

extern "C" Entity* EntityCtor_14082AE80(void*);

// @decomp va=0x14082ad80 symbol=CreateClientEntity_14082AD80 status=cleaned name=CreateClientEntity_14082AD80 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_14082AD80(int index, int serial)
{
    void* storage = Allocate(0xa00);
    Entity* entity = storage ? EntityCtor_14082AE80(storage) : nullptr;
    if (entity)
    {
        InitNetworkEntity_1406171F0(entity, index, serial, true);
        return reinterpret_cast<u8*>(entity) + 0x18;
    }
    return nullptr;
}

extern "C" Entity* EntityCtor_140875AE0(void*);

// @decomp va=0x1408760d0 symbol=CreateClientEntity_1408760D0 status=cleaned name=CreateClientEntity_1408760D0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_1408760D0(int index, int serial)
{
    void* storage = Allocate(0xf80);
    Entity* entity = storage ? EntityCtor_140875AE0(storage) : nullptr;
    if (entity)
    {
        InitNetworkEntity_1406171F0(entity, index, serial, true);
        return reinterpret_cast<u8*>(entity) + 0x18;
    }
    return nullptr;
}

extern "C" Entity* EntityCtor_14087A460(void*);

// @decomp va=0x14087be20 symbol=CreateClientEntity_14087BE20 status=cleaned name=CreateClientEntity_14087BE20 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateClientEntity_14087BE20(int index, int serial)
{
    void* storage = Allocate(0xd00);
    Entity* entity = storage ? EntityCtor_14087A460(storage) : nullptr;
    if (entity)
    {
        InitNetworkEntity_1406171F0(entity, index, serial, true);
        return reinterpret_cast<u8*>(entity) + 0x18;
    }
    return nullptr;
}

extern "C" Entity* EntityCtor_1409F9750(void*);

// @decomp va=0x1409f9240 symbol=CreateClientEntity_1409F9240 status=cleaned name=CreateClientEntity_1409F9240 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CreateClientEntity_1409F9240(int index, int serial)
{
    void* storage = Allocate(0x1900);
    Entity* entity = storage ? EntityCtor_1409F9750(storage) : nullptr;
    if (entity)
    {
        InitNetworkEntity_1406171F0(entity, index, serial, true);
        return reinterpret_cast<u8*>(entity) + 0x18;
    }
    return nullptr;
}

extern "C" Entity* EntityCtor_140A363E0(void*);

// @decomp va=0x140a26550 symbol=CreateClientEntity_140A26550 status=cleaned name=CreateClientEntity_140A26550 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CreateClientEntity_140A26550(int index, int serial)
{
    void* storage = Allocate(0x6440);
    Entity* entity = storage ? EntityCtor_140A363E0(storage) : nullptr;
    if (entity)
    {
        InitNetworkEntity_1406171F0(entity, index, serial, true);
        return reinterpret_cast<u8*>(entity) + 0x18;
    }
    return nullptr;
}
