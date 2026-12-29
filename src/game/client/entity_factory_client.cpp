// @decomp-flags /volatile:iso
#include <intrin.h>
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entity factory: derived client entity constructor thunks.
// ---------------------------------------------------------------------------

namespace ClientFactoryDerived
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
};

struct Entity;
struct Methods
{
    void* slots[32];
    void (*Init)(Entity*, int, int, bool);
};

struct Entity
{
    Methods* methods;
    void* unknown;
    void* renderable;
    void* networkable;
    void* thinkable;
    void* model;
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

}

using namespace ClientFactoryDerived;

// Keep the constructed object distinct from the allocation for the
// null-preserving conversion to the networkable interface.
static FORCEINLINE Entity* AsEntity(void* storage)
{
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(storage), 0, &address);
    return reinterpret_cast<Entity*>(address);
}

// Keep the entity base in a register for the derived field stores.
static FORCEINLINE u8* RegisterBase(Entity* entity)
{
    return reinterpret_cast<u8*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(entity))));
}

template<class T>
static FORCEINLINE volatile T& Field(Entity* entity, size_t offset)
{
    return *reinterpret_cast<volatile T*>(reinterpret_cast<u8*>(entity) + offset);
}

static FORCEINLINE void InstallTables(Entity* entity, Methods* methods, void* renderable,
                                      void* networkable, void* thinkable, void* model)
{
    entity->methods = methods;
    entity->renderable = renderable;
    entity->networkable = networkable;
    entity->thinkable = thinkable;
    entity->model = model;
}

extern "C" Entity* ConstructClient_1405B8F00(void*);
extern "C" Entity* ConstructClient_1405EB5A0(void*);
extern "C" Entity* ConstructClient_1406161B0(void*);
extern "C" Entity* ConstructClient_14063B7B0(void*);
extern "C" Entity* ConstructClient_1406483A0(void*);
extern "C" Entity* ConstructClient_1406928A0(void*);
extern "C" Entity* ConstructClient_1407E8970(void*);
extern "C" Entity* ConstructClient_140888AA0(void*, int);
extern "C" Entity* ConstructClient_14088ECE0(void*);
extern "C" Entity* ConstructClient_1409E3B30(void*);
extern "C" Entity* g_clientList_1696DDA58;
extern "C" Methods g_table_1413D4028;
extern "C" Methods g_table_1413D47C8;
extern "C" Methods g_table_1413D8648;
extern "C" Methods g_table_1413D9C98;
extern "C" Methods g_table_1413E2C10;
extern "C" Methods g_table_1413E40A0;
extern "C" Methods g_table_1413E5A70;
extern "C" Methods g_table_1413E61A8;
extern "C" Methods g_table_1413E7868;
extern "C" Methods g_table_1413E81E0;
extern "C" Methods g_table_1413E91E8;
extern "C" Methods g_table_1413EA628;
extern "C" Methods g_table_1413EDAF8;
extern "C" Methods g_table_1413EFD28;
extern "C" Methods g_table_1413F18D0;
extern "C" Methods g_table_1413F21E0;
extern "C" Methods g_table_1413F5100;
extern "C" Methods g_table_1413F5A60;
extern "C" Methods g_table_1413FB700;
extern "C" Methods g_table_141449BB8;
extern "C" Methods g_table_14144B7B0;
extern "C" Methods g_table_14144D828;
extern "C" Methods g_table_14144EE60;
extern "C" Methods g_table_14144FFB0;
extern "C" Methods g_table_141450900;
extern "C" Methods g_table_141451478;
extern "C" Methods g_table_141458210;
extern "C" Methods g_table_14147AED0;
extern "C" Methods g_table_14148E7C8;
extern "C" Methods g_table_14148F328;
extern "C" Methods g_table_1414AC5A0;
extern "C" Methods g_table_1414AE450;
extern "C" void InitMember_140801F70(void*);
extern "C" void* g_table_1413C9F60;
extern "C" void* g_table_1413C9F98;
extern "C" void* g_table_1413CAAC0;
extern "C" void* g_table_1413CB090;
extern "C" void* g_table_1413CB460;
extern "C" void* g_table_1413CB780;
extern "C" void* g_table_1413CC198;
extern "C" void* g_table_1413CC260;
extern "C" void* g_table_1413CCB78;
extern "C" void* g_table_1413CDE48;
extern "C" void* g_table_1413CEF90;
extern "C" void* g_table_1413D04D8;
extern "C" void* g_table_1413D3E08;
extern "C" void* g_table_1413D3FB8;
extern "C" void* g_table_1413D6170;
extern "C" void* g_table_1413D6280;
extern "C" void* g_table_1413D6298;
extern "C" void* g_table_1413D6F98;
extern "C" void* g_table_1413D73B8;
extern "C" void* g_table_1413D7408;
extern "C" void* g_table_1413D7938;
extern "C" void* g_table_1413D7A68;
extern "C" void* g_table_1413D8350;
extern "C" void* g_table_1413D84F8;
extern "C" void* g_table_1413D8D68;
extern "C" void* g_table_1413DAB80;
extern "C" void* g_table_1413DAE98;
extern "C" void* g_table_1413DB1F0;
extern "C" void* g_table_1413DB3A0;
extern "C" void* g_table_1413DBD68;
extern "C" void* g_table_1413DC830;
extern "C" void* g_table_1413DC9A8;
extern "C" void* g_table_1413DD5B8;
extern "C" void* g_table_1413DDED8;
extern "C" void* g_table_1413DDFB8;
extern "C" void* g_table_1413DE9D0;
extern "C" void* g_table_1413DED78;
extern "C" void* g_table_1413E0C90;
extern "C" void* g_table_1413E21F0;
extern "C" void* g_table_1413E2B48;
extern "C" void* g_table_1413E4CA8;
extern "C" void* g_table_1413E5170;
extern "C" void* g_table_1413E6AD8;
extern "C" void* g_table_1413E7618;
extern "C" void* g_table_1413E7F88;
extern "C" void* g_table_1413EA0D0;
extern "C" void* g_table_1413EA2E8;
extern "C" void* g_table_1413EA4B0;
extern "C" void* g_table_1413EAD48;
extern "C" void* g_table_1413EAE48;
extern "C" void* g_table_1413EB8B0;
extern "C" void* g_table_1413EE268;
extern "C" void* g_table_1413EE280;
extern "C" void* g_table_1413F0C68;
extern "C" void* g_table_1413F29C8;
extern "C" void* g_table_1413F2A00;
extern "C" void* g_table_1413F2CD8;
extern "C" void* g_table_1413F3C50;
extern "C" void* g_table_1413F4CD0;
extern "C" void* g_table_1413F6310;
extern "C" void* g_table_1413F6E58;
extern "C" void* g_table_1413F8980;
extern "C" void* g_table_1413F9E20;
extern "C" void* g_table_1413F9FE8;
extern "C" void* g_table_1413FA400;
extern "C" void* g_table_1413FA920;
extern "C" void* g_table_1413FB670;
extern "C" void* g_table_1413FBF00;
extern "C" void* g_table_1413FC2A8;
extern "C" void* g_table_1413FD620;
extern "C" void* g_table_1413FE7A8;
extern "C" void* g_table_1413FE7E0;
extern "C" void* g_table_1413FF090;
extern "C" void* g_table_1413FF5B8;
extern "C" void* g_table_1413FF9D8;
extern "C" void* g_table_1413FFAF0;
extern "C" void* g_table_1414006D8;
extern "C" void* g_table_1414451C8;
extern "C" void* g_table_1414459B8;
extern "C" void* g_table_141445C40;
extern "C" void* g_table_141445C78;
extern "C" void* g_table_141447D70;
extern "C" void* g_table_14144A7F8;
extern "C" void* g_table_14144C018;
extern "C" void* g_table_14144C780;
extern "C" void* g_table_14144CEF0;
extern "C" void* g_table_14144D010;
extern "C" void* g_table_14144D2B0;
extern "C" void* g_table_14144D4B8;
extern "C" void* g_table_14144D7F0;
extern "C" void* g_table_14144EAA8;
extern "C" void* g_table_141450788;
extern "C" void* g_table_141451D48;
extern "C" void* g_table_141451D80;
extern "C" void* g_table_141452AD0;
extern "C" void* g_table_141453ED8;
extern "C" void* g_table_141453EF0;
extern "C" void* g_table_1414540D0;
extern "C" void* g_table_141454260;
extern "C" void* g_table_141454278;
extern "C" void* g_table_141455E00;
extern "C" void* g_table_141456040;
extern "C" void* g_table_141456920;
extern "C" void* g_table_1414571E8;
extern "C" void* g_table_141458A28;
extern "C" void* g_table_141458D48;
extern "C" void* g_table_141458D78;
extern "C" void* g_table_1414595B0;
extern "C" void* g_table_1414790E8;
extern "C" void* g_table_14147AC40;
extern "C" void* g_table_14147AD08;
extern "C" void* g_table_14147AE80;
extern "C" void* g_table_14147AE98;
extern "C" void* g_table_14148E6C8;
extern "C" void* g_table_14148E700;
extern "C" void* g_table_14148EEE8;
extern "C" void* g_table_14148F060;
extern "C" void* g_table_14148F0D0;
extern "C" void* g_table_14148F248;
extern "C" void* g_table_14148F260;
extern "C" void* g_table_14148FA48;
extern "C" void* g_table_1414A9720;
extern "C" void* g_table_1414AD200;
extern "C" void* g_table_1414AD238;
extern "C" void* g_table_1414AECB8;
extern "C" void* g_table_1414AFE00;
extern "C" void* g_table_1414B0B40;
extern "C" void* g_table_1414B0C60;
extern "C" void* g_table_1414B29F8;

// @decomp va=0x140614b10 symbol=CreateDerivedClient_140614B10 status=cleaned name=CreateDerivedClient_140614B10 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_140614B10(int index, int serial)
{
    void* storage = Allocate(0xa00);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_1406161B0(entity);
        InstallTables(entity, &g_table_1413E7868, &g_table_1413D8350,
                      &g_table_1413D6170, &g_table_1413DB1F0, &g_table_1413D73B8);
        entity->methods->Init(entity, index, serial, true);
        return !AsEntity(entity) ? nullptr : &entity->networkable;
    }
    return nullptr;
}

// @decomp va=0x140626030 symbol=CreateDerivedClient_140626030 status=cleaned name=CreateDerivedClient_140626030 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_140626030(int index, int serial)
{
    void* storage = Allocate(0xa80);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_1405B8F00(entity);
        InstallTables(entity, &g_table_1413D9C98, &g_table_1413EA4B0,
                      &g_table_1413D6F98, &g_table_1413CB090, &g_table_1413CC260);
        entity->methods->Init(entity, index, serial, true);
        return !AsEntity(entity) ? nullptr : &entity->networkable;
    }
    return nullptr;
}

// @decomp va=0x14062f320 symbol=CreateDerivedClient_14062F320 status=cleaned name=CreateDerivedClient_14062F320 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_14062F320(int index, int serial)
{
    void* storage = Allocate(0xa40);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_1406161B0(entity);
        InstallTables(entity, &g_table_1413E5A70, &g_table_1413EA2E8,
                      &g_table_1413CC198, &g_table_1413C9F60, &g_table_1413D8D68);
        entity->methods->Init(entity, index, serial, true);
        return !AsEntity(entity) ? nullptr : &entity->networkable;
    }
    return nullptr;
}

// @decomp va=0x1406310a0 symbol=CreateDerivedClient_1406310A0 status=cleaned name=CreateDerivedClient_1406310A0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_1406310A0(int index, int serial)
{
    void* storage = Allocate(0xb80);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_1406161B0(entity);
        InstallTables(entity, &g_table_1413D4028, &g_table_1413D04D8,
                      &g_table_1413E5170, &g_table_1413D7A68, &g_table_1413DBD68);
        InitMember_140801F70(reinterpret_cast<u8*>(entity) + 0xa00);
        entity->methods->Init(entity, index, serial, true);
        return !AsEntity(entity) ? nullptr : &entity->networkable;
    }
    return nullptr;
}

// @decomp va=0x14063afc0 symbol=CreateDerivedClient_14063AFC0 status=cleaned name=CreateDerivedClient_14063AFC0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_14063AFC0(int index, int serial)
{
    void* storage = Allocate(0xa80);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_14063B7B0(entity);
        InstallTables(entity, &g_table_1413D8648, &g_table_1413CB460,
                      &g_table_1413D7408, &g_table_1413E7618, &g_table_1413CB780);
        entity->methods->Init(entity, index, serial, true);
        return !AsEntity(entity) ? nullptr : &entity->networkable;
    }
    return nullptr;
}

// @decomp va=0x14063bec0 symbol=CreateDerivedClient_14063BEC0 status=cleaned name=CreateDerivedClient_14063BEC0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_14063BEC0(int index, int serial)
{
    void* storage = Allocate(0xa40);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_1405B8F00(entity);
        InstallTables(entity, &g_table_1413EA628, &g_table_1413D3E08,
                      &g_table_1413D6298, &g_table_1413DDFB8, &g_table_1413E4CA8);
        entity->methods->Init(entity, index, serial, true);
        return !AsEntity(entity) ? nullptr : &entity->networkable;
    }
    return nullptr;
}

// @decomp va=0x14063d570 symbol=CreateDerivedClient_14063D570 status=cleaned name=CreateDerivedClient_14063D570 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_14063D570(int index, int serial)
{
    void* storage = Allocate(0xb80);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_1406161B0(entity);
        InstallTables(entity, &g_table_1413E2C10, &g_table_1413DAE98,
                      &g_table_1413E2B48, &g_table_1413D3FB8, &g_table_1413D6280);
        entity->methods->Init(entity, index, serial, true);
        return !AsEntity(entity) ? nullptr : &entity->networkable;
    }
    return nullptr;
}

// @decomp va=0x140647c90 symbol=CreateDerivedClient_140647C90 status=cleaned name=CreateDerivedClient_140647C90 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_140647C90(int index, int serial)
{
    void* storage = Allocate(0xa40);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_1406161B0(entity);
        InstallTables(entity, &g_table_1413E91E8, &g_table_1413DAB80,
                      &g_table_1413EAD48, &g_table_1413CAAC0, &g_table_1413D7938);
        entity->methods->Init(entity, index, serial, true);
        return !AsEntity(entity) ? nullptr : &entity->networkable;
    }
    return nullptr;
}

// @decomp va=0x1406486f0 symbol=CreateDerivedClient_1406486F0 status=cleaned name=CreateDerivedClient_1406486F0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_1406486F0(int index, int serial)
{
    void* storage = Allocate(0x13c0);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_1406483A0(entity);
        volatile Entity* view = entity;
        view->methods = &g_table_1413E61A8;
        view->renderable = &g_table_1413CEF90;
        view->networkable = &g_table_1413DDED8;
        view->thinkable = &g_table_1413DC9A8;
        view->model = &g_table_1413DED78;
        Field<void*>(entity, 0x1300) = &g_table_1413DD5B8;
        Field<s32>(entity, 0x1380) = -1;
        view->methods->Init(entity, index, serial, true);
        return !AsEntity(entity) ? nullptr : &entity->networkable;
    }
    return nullptr;
}

// @decomp va=0x140691180 symbol=CreateDerivedClient_140691180 status=cleaned name=CreateDerivedClient_140691180 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_140691180(int index, int serial)
{
    void* storage = Allocate(0x1340);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_1406928A0(entity);
        InstallTables(entity, &g_table_1413D47C8, &g_table_1413E7F88,
                      &g_table_1413C9F98, &g_table_1413D84F8, &g_table_1413E6AD8);
        entity->methods->Init(entity, index, serial, true);
        return !AsEntity(entity) ? nullptr : &entity->networkable;
    }
    return nullptr;
}

// @decomp va=0x140696490 symbol=CreateDerivedClient_140696490 status=cleaned name=CreateDerivedClient_140696490 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_140696490(int index, int serial)
{
    void* storage = Allocate(0x1380);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_1406928A0(entity);
        InstallTables(entity, &g_table_1413E40A0, &g_table_1413DC830,
                      &g_table_1413DE9D0, &g_table_1413EA0D0, &g_table_1413DB3A0);
        entity->methods->Init(entity, index, serial, true);
        return !AsEntity(entity) ? nullptr : &entity->networkable;
    }
    return nullptr;
}

// @decomp va=0x1406967e0 symbol=CreateDerivedClient_1406967E0 status=cleaned name=CreateDerivedClient_1406967E0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_1406967E0(int index, int serial)
{
    void* storage = Allocate(0x1380);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_1406928A0(entity);
        *reinterpret_cast<u8*>(reinterpret_cast<u8*>(entity) + 0x1340) = 0;
        InstallTables(entity, &g_table_1413E81E0, &g_table_1413CDE48,
                      &g_table_1413CCB78, &g_table_1413E0C90, &g_table_1413E21F0);
        entity->methods->Init(entity, index, serial, true);
        return !AsEntity(entity) ? nullptr : &entity->networkable;
    }
    return nullptr;
}

// @decomp va=0x1406cafc0 symbol=CreateDerivedClient_1406CAFC0 status=cleaned name=CreateDerivedClient_1406CAFC0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_1406CAFC0(int index, int serial)
{
    void* storage = Allocate(0xa40);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_1406161B0(entity);
        *reinterpret_cast<float*>(reinterpret_cast<u8*>(entity) + 0xa00) = 100.0f;
        InstallTables(entity, &g_table_1413EFD28, &g_table_1413F3C50,
                      &g_table_1413F6E58, &g_table_1413FE7A8, &g_table_1413F2A00);
        entity->methods->Init(entity, index, serial, true);
        return !AsEntity(entity) ? nullptr : &entity->networkable;
    }
    return nullptr;
}

// @decomp va=0x1406d6ee0 symbol=CreateDerivedClient_1406D6EE0 status=cleaned name=CreateDerivedClient_1406D6EE0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_1406D6EE0(int index, int serial)
{
    void* storage = Allocate(0xa80);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_1405B8F00(entity);
        InstallTables(entity, &g_table_1413EDAF8, &g_table_1413FBF00,
                      &g_table_1413F0C68, &g_table_1413FC2A8, &g_table_1413FB670);
        entity->methods->Init(entity, index, serial, true);
        return !AsEntity(entity) ? nullptr : &entity->networkable;
    }
    return nullptr;
}

// @decomp va=0x1406d8b50 symbol=CreateDerivedClient_1406D8B50 status=cleaned name=CreateDerivedClient_1406D8B50 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_1406D8B50(int index, int serial)
{
    void* storage = Allocate(0xa40);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_1406161B0(entity);
        InstallTables(entity, &g_table_1413F5A60, &g_table_1413F9FE8,
                      &g_table_1413FF5B8, &g_table_1413F29C8, &g_table_1413F6310);
        entity->methods->Init(entity, index, serial, true);
        return !AsEntity(entity) ? nullptr : &entity->networkable;
    }
    return nullptr;
}

// @decomp va=0x1406d8c90 symbol=CreateDerivedClient_1406D8C90 status=cleaned name=CreateDerivedClient_1406D8C90 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_1406D8C90(int index, int serial)
{
    void* storage = Allocate(0xa80);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_1405B8F00(entity);
        InstallTables(entity, &g_table_1413F21E0, &g_table_1413FD620,
                      &g_table_1413FA400, &g_table_1413F2CD8, &g_table_1413EE280);
        entity->methods->Init(entity, index, serial, true);
        return !AsEntity(entity) ? nullptr : &entity->networkable;
    }
    return nullptr;
}

// @decomp va=0x1406e5390 symbol=CreateDerivedClient_1406E5390 status=cleaned name=CreateDerivedClient_1406E5390 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_1406E5390(int index, int serial)
{
    void* storage = Allocate(0xa40);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_1406161B0(entity);
        InstallTables(entity, &g_table_1413F18D0, &g_table_1413FE7E0,
                      &g_table_1413F8980, &g_table_1413F9E20, &g_table_1413EE268);
        entity->methods->Init(entity, index, serial, true);
        return !AsEntity(entity) ? nullptr : &entity->networkable;
    }
    return nullptr;
}

// @decomp va=0x1407e8ca0 symbol=CreateDerivedClient_1407E8CA0 status=cleaned name=CreateDerivedClient_1407E8CA0 subsys=animation
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_1407E8CA0(int index, int serial)
{
    void* storage = Allocate(0xa00);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_1407E8970(entity);
        InstallTables(entity, &g_table_141449BB8, &g_table_1414459B8,
                      &g_table_14144A7F8, &g_table_14144C780, &g_table_14144C018);
        entity->methods->Init(entity, index, serial, true);
        return !AsEntity(entity) ? nullptr : &entity->networkable;
    }
    return nullptr;
}

// @decomp va=0x1408019f0 symbol=CreateDerivedClient_1408019F0 status=cleaned name=CreateDerivedClient_1408019F0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_1408019F0(int index, int serial)
{
    void* storage = Allocate(0xa00);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_1406161B0(entity);
        InstallTables(entity, &g_table_14144B7B0, &g_table_141447D70,
                      &g_table_1414451C8, &g_table_141445C40, &g_table_141445C78);
        entity->methods->Init(entity, index, serial, true);
        return !AsEntity(entity) ? nullptr : &entity->networkable;
    }
    return nullptr;
}

// @decomp va=0x140801ad0 symbol=CreateDerivedClient_140801AD0 status=cleaned name=CreateDerivedClient_140801AD0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_140801AD0()
{
    void* storage = Allocate(0xa00);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_1406161B0(entity);
        InstallTables(entity, &g_table_14144B7B0, &g_table_141447D70,
                      &g_table_1414451C8, &g_table_141445C40, &g_table_141445C78);
        return entity;
    }
    return nullptr;
}

// @decomp va=0x1408871b0 symbol=CreateDerivedClient_1408871B0 status=cleaned name=CreateDerivedClient_1408871B0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_1408871B0(int index, int serial)
{
    void* storage = Allocate(0xd00);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_140888AA0(entity, 1);
        volatile Entity* view = entity;
        view->methods = &g_table_14144FFB0;
        view->renderable = &g_table_1414540D0;
        view->networkable = &g_table_141453EF0;
        view->thinkable = &g_table_141456040;
        view->model = &g_table_141456920;
        Field<s64>(entity, 0xcd8) = -1;
        Field<s64>(entity, 0xce0) = -1;
        view->methods->Init(entity, index, serial, true);
        return !AsEntity(entity) ? nullptr : &entity->networkable;
    }
    return nullptr;
}

// @decomp va=0x1408877a0 symbol=CreateDerivedClient_1408877A0 status=cleaned name=CreateDerivedClient_1408877A0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_1408877A0(int index, int serial)
{
    void* storage = Allocate(0xd00);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_140888AA0(entity, 2);
        volatile Entity* view = entity;
        view->methods = &g_table_14144EE60;
        view->renderable = &g_table_141454278;
        view->networkable = &g_table_14144CEF0;
        view->thinkable = &g_table_14144D2B0;
        view->model = &g_table_141453ED8;
        Field<s64>(entity, 0xcd0) = -1;
        Field<s64>(entity, 0xcd8) = -1;
        Field<s64>(entity, 0xce0) = -1;
        Field<s64>(entity, 0xce8) = -1;
        view->methods->Init(entity, index, serial, true);
        return !AsEntity(entity) ? nullptr : &entity->networkable;
    }
    return nullptr;
}

// @decomp va=0x140887e40 symbol=CreateDerivedClient_140887E40 status=cleaned name=CreateDerivedClient_140887E40 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_140887E40(int index, int serial)
{
    void* storage = Allocate(0xcc0);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_140888AA0(entity, 3);
        volatile Entity* view = entity;
        view->methods = &g_table_141458210;
        view->renderable = &g_table_14144EAA8;
        view->networkable = &g_table_1414595B0;
        view->thinkable = &g_table_14144D7F0;
        view->model = &g_table_141458D48;
        Field<s64>(entity, 0xc90) = -1;
        Field<s64>(entity, 0xc98) = -1;
        view->methods->Init(entity, index, serial, true);
        return !AsEntity(entity) ? nullptr : &entity->networkable;
    }
    return nullptr;
}

// @decomp va=0x1408884d0 symbol=CreateDerivedClient_1408884D0 status=cleaned name=CreateDerivedClient_1408884D0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_1408884D0(int index, int serial)
{
    void* storage = Allocate(0xc80);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_140888AA0(entity, 4);
        volatile Entity* view = entity;
        view->methods = &g_table_141450900;
        view->renderable = &g_table_141450788;
        view->networkable = &g_table_141452AD0;
        view->thinkable = &g_table_141458A28;
        view->model = &g_table_14144D4B8;
        Field<s32>(entity, 0xc6c) = -1;
        view->methods->Init(entity, index, serial, true);
        return !AsEntity(entity) ? nullptr : &entity->networkable;
    }
    return nullptr;
}

// @decomp va=0x140895ae0 symbol=CreateDerivedClient_140895AE0 status=cleaned name=CreateDerivedClient_140895AE0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_140895AE0(int index, int serial)
{
    void* storage = Allocate(0x1580);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_14088ECE0(entity);
        InstallTables(entity, &g_table_14144D828, &g_table_141451D80,
                      &g_table_141455E00, &g_table_141458D78, &g_table_141454260);
        entity->methods->Init(entity, index, serial, true);
        return !AsEntity(entity) ? nullptr : &entity->networkable;
    }
    return nullptr;
}

// @decomp va=0x140897170 symbol=CreateDerivedClient_140897170 status=cleaned name=CreateDerivedClient_140897170 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_140897170(int index, int serial)
{
    void* storage = Allocate(0x1040);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_1406161B0(entity);
        InstallTables(entity, &g_table_141451478, &g_table_1414571E8,
                      &g_table_14144D010, &g_table_141451D48, &g_table_1414790E8);
        entity->methods->Init(entity, index, serial, true);
        return !AsEntity(entity) ? nullptr : &entity->networkable;
    }
    return nullptr;
}

// @decomp va=0x1408972c0 symbol=CreateDerivedClient_1408972C0 status=cleaned name=CreateDerivedClient_1408972C0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_1408972C0()
{
    void* storage = Allocate(0x1040);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_1406161B0(entity);
        InstallTables(entity, &g_table_141451478, &g_table_1414571E8,
                      &g_table_14144D010, &g_table_141451D48, &g_table_1414790E8);
        return entity;
    }
    return nullptr;
}

// @decomp va=0x1408a3cf0 symbol=CreateDerivedClient_1408A3CF0 status=cleaned name=CreateDerivedClient_1408A3CF0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_1408A3CF0(int index, int serial)
{
    void* storage = Allocate(0xb00);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_1405B8F00(entity);
        volatile Entity* view = entity;
        view->methods = &g_table_1413F5100;
        view->renderable = &g_table_1413FF090;
        view->networkable = &g_table_1413EB8B0;
        view->thinkable = &g_table_1413FF9D8;
        view->model = &g_table_1413FA920;
        Field<s64>(entity, 0xabc) = -1;
        Field<u64>(entity, 0xaf0) = 0;
        Field<u32>(entity, 0xae8) = 0x1000001;
        *reinterpret_cast<u32*>(RegisterBase(entity) + 0x58) |= 0x40000;
        Field<s32>(entity, 0xadc) = -1;
        Field<u8>(entity, 0xae0) = 0;
        view->methods->Init(entity, index, serial, true);
        return !AsEntity(entity) ? nullptr : &entity->networkable;
    }
    return nullptr;
}

// @decomp va=0x1408a5580 symbol=CreateDerivedClient_1408A5580 status=cleaned name=CreateDerivedClient_1408A5580 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_1408A5580(int index, int serial)
{
    void* storage = Allocate(0xac0);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_1405B8F00(entity);
        entity->methods = &g_table_1413FB700;
        entity->renderable = &g_table_1413EAE48;
        entity->networkable = &g_table_1413FFAF0;
        entity->thinkable = &g_table_1414006D8;
        static_cast<volatile Entity*>(entity)->model = &g_table_1413F4CD0;
        Entity* next = static_cast<Entity* volatile&>(g_clientList_1696DDA58);
        *reinterpret_cast<Entity**>(RegisterBase(entity) + 0xa80) = next;
        g_clientList_1696DDA58 = entity;
        static_cast<volatile Entity*>(entity)->methods->Init(entity, index, serial, true);
        return !AsEntity(entity) ? nullptr : &entity->networkable;
    }
    return nullptr;
}

// @decomp va=0x14091d280 symbol=CreateDerivedClient_14091D280 status=cleaned name=CreateDerivedClient_14091D280 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_14091D280(int index, int serial)
{
    void* storage = Allocate(0x1300);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_1405EB5A0(entity);
        InstallTables(entity, &g_table_14147AED0, &g_table_14147AD08,
                      &g_table_14147AC40, &g_table_14147AE98, &g_table_14147AE80);
        entity->methods->Init(entity, index, serial, true);
        return !AsEntity(entity) ? nullptr : &entity->networkable;
    }
    return nullptr;
}

// @decomp va=0x140951150 symbol=CreateDerivedClient_140951150 status=cleaned name=CreateDerivedClient_140951150 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_140951150(int index, int serial)
{
    void* storage = Allocate(0xa40);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_1406161B0(entity);
        reinterpret_cast<u8*>(entity)[0xa14] = 0;
        reinterpret_cast<u8*>(entity)[0xa15] = 0;
        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(entity) + 0xa18) = 0;
        *reinterpret_cast<u8*>(reinterpret_cast<u8*>(entity) + 0xa1c) = 0;
        InstallTables(entity, &g_table_14148E7C8, &g_table_14148EEE8,
                      &g_table_14148E700, &g_table_14148E6C8, &g_table_14148F060);
        entity->methods->Init(entity, index, serial, true);
        return !AsEntity(entity) ? nullptr : &entity->networkable;
    }
    return nullptr;
}

// @decomp va=0x140951870 symbol=CreateDerivedClient_140951870 status=cleaned name=CreateDerivedClient_140951870 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_140951870(int index, int serial)
{
    void* storage = Allocate(0xa40);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_1406161B0(entity);
        InstallTables(entity, &g_table_14148F328, &g_table_14148F0D0,
                      &g_table_14148F260, &g_table_14148FA48, &g_table_14148F248);
        entity->methods->Init(entity, index, serial, true);
        return !AsEntity(entity) ? nullptr : &entity->networkable;
    }
    return nullptr;
}

// @decomp va=0x1409d63b0 symbol=CreateDerivedClient_1409D63B0 status=cleaned name=CreateDerivedClient_1409D63B0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_1409D63B0(int index, int serial)
{
    void* storage = Allocate(0x1340);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_1405EB5A0(entity);
        volatile Entity* view = entity;
        view->methods = &g_table_1414AC5A0;
        view->renderable = &g_table_1414AD238;
        view->networkable = &g_table_1414AECB8;
        view->thinkable = &g_table_1414B29F8;
        view->model = &g_table_1414B0B40;
        Field<s32>(entity, 0x1300) = -1;
        view->methods->Init(entity, index, serial, true);
        return !AsEntity(entity) ? nullptr : &entity->networkable;
    }
    return nullptr;
}

// @decomp va=0x1409e3020 symbol=CreateDerivedClient_1409E3020 status=cleaned name=CreateDerivedClient_1409E3020 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_1409E3020(int index, int serial)
{
    void* storage = Allocate(0x2800);
    Entity* entity = storage ? ConstructClient_1409E3B30(storage) : nullptr;
    if (entity)
    {
        entity->methods->Init(entity, index, serial, false);
        return &entity->networkable;
    }
    return nullptr;
}

// @decomp va=0x1409fec10 symbol=CreateDerivedClient_1409FEC10 status=cleaned name=CreateDerivedClient_1409FEC10 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_1409FEC10(int index, int serial)
{
    void* storage = Allocate(0x2840);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_1409E3B30(entity);
        InstallTables(entity, &g_table_1414AE450, &g_table_1414B0C60,
                      &g_table_1414A9720, &g_table_1414AD200, &g_table_1414AFE00);
        entity->methods->Init(entity, index, serial, false);
        return !AsEntity(entity) ? nullptr : &entity->networkable;
    }
    return nullptr;
}

// @decomp va=0x1409fed60 symbol=CreateDerivedClient_1409FED60 status=cleaned name=CreateDerivedClient_1409FED60 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CreateDerivedClient_1409FED60()
{
    void* storage = Allocate(0x2840);
    if (storage)
    {
        Entity* entity = static_cast<Entity*>(storage);
        ConstructClient_1409E3B30(entity);
        InstallTables(entity, &g_table_1414AE450, &g_table_1414B0C60,
                      &g_table_1414A9720, &g_table_1414AD200, &g_table_1414AFE00);
        return entity;
    }
    return nullptr;
}
