// @decomp-flags /d2ssa-sdsu-trees- /d2pattern-opt-lowered-post-color-
#include "tier0/platform.h"

namespace ClientFactory
{
struct IMemAlloc
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t bytes) = 0;
};

extern IMemAlloc* g_pMemAlloc; // 0x14d40b538
extern "C" IMemAlloc* CreateGlobalMemAlloc(); // 0x140462930

static FORCEINLINE void* Allocate(size_t bytes)
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc->Alloc(bytes);
}
}

extern "C" u8* Construct_1406333F0(u8*);

extern "C" void* FactoryMemset_14119FFD0(void*, int, size_t);

extern "C" u8* Construct_140638110(u8*);

extern "C" u8* Construct_1406381B0(u8*);

extern "C" u8* Construct_14063E860(u8*);

extern "C" u8* Construct_14066AF40(u8*);

extern "C" u8* Construct_1406928A0(u8*);

extern "C" u8* Construct_1406C8690(u8*);

extern "C" u8* Construct_1406E6E20(u8*);

struct FactoryHeader
{
    const void* vtable;
};

extern const void* const g_VTable_1413FF9A0[];

extern "C" u8* Construct_1406F2A90(u8*);

extern "C" u8* Construct_1406F5980(u8*);

extern "C" u8* Construct_1406FA5D0(u8*);

struct ClientFactoryObject
{
    const void* vtable;
    void* owner;
    s16 index;
};

extern const void* const g_VTable_1413F64A0[];

extern const void* const g_VTable_1413EE218[];

extern const void* const g_VTable_1413EE5A8[];

extern const void* const g_VTable_1413EB978[];

extern const void* const g_VTable_1413F4F28[];

extern const void* const g_VTable_1413FDFB8[];

extern const void* const g_VTable_141429E48[];

extern const void* const g_VTable_14142AA08[];

extern const void* const g_VTable_14142ABC0[];

extern const void* const g_VTable_14142A980[];

extern const void* const g_VTable_141428030[];

extern "C" u8* Construct_1407240A0(u8*);

extern "C" u8* Construct_140725900(u8*);

extern const void* const g_VTable_141428068[];

extern const void* const g_VTable_14142BB38[];

extern const void* const g_VTable_141424CE0[];

extern const void* const g_VTable_141426118[];

extern const void* const g_VTable_141425E58[];

extern const void* const g_VTable_14142ABF8[];

extern const void* const g_VTable_14142B058[];

extern const void* const g_VTable_14142BB70[];

extern const void* const g_VTable_14142A018[];

extern const void* const g_VTable_1414229B8[];

extern const void* const g_VTable_141426070[];

extern const void* const g_VTable_14142ADE0[];

extern const void* const g_VTable_141429508[];

extern const void* const g_VTable_1414261D8[];

extern const void* const g_VTable_141422940[];

extern const void* const g_VTable_141426B78[];

extern const void* const g_VTable_1414260E0[];

extern const void* const g_VTable_14142B0B0[];

extern const void* const g_VTable_141429F18[];

extern const void* const g_VTable_141424C70[];

extern const void* const g_VTable_14142AA40[];

extern const void* const g_VTable_14142A948[];

extern const void* const g_VTable_14142A910[];

extern const void* const g_VTable_141425E20[];

extern const void* const g_VTable_141425DE8[];

extern const void* const g_VTable_141424CA8[];

extern const void* const g_VTable_14142AA90[];

extern const void* const g_VTable_141426BB0[];

extern const void* const g_VTable_1414260A8[];

extern const void* const g_VTable_14142A050[];

extern const void* const g_VTable_141426210[];

extern const void* const g_VTable_141428938[];

extern const void* const g_VTable_141426038[];

extern const void* const g_VTable_141426170[];

extern const void* const g_VTable_141426A00[];

extern const void* const g_VTable_141424BE8[];

extern "C" u8* Construct_14082AE80(u8*);

extern "C" u8* Construct_140853A40(u8*);

extern "C" u8* Construct_140875AE0(u8*);

extern "C" u8* Construct_14087A460(u8*);

extern "C" u8* Construct_14088ECE0(u8*);

extern "C" u8* Construct_14089ACE0(u8*);

extern "C" u8* Construct_14089BB90(u8*);

extern "C" u8* Construct_1408A5870(u8*);

extern "C" u8* Construct_140922690(u8*);

extern "C" u8* Construct_14092F2D0(u8*);

extern "C" u8* Construct_140933B70(u8*);

extern "C" u8* Construct_140938950(u8*, void*, const char*);

extern "C" u8* Construct_140939290(u8*, void*, const char*);

// @decomp va=0x140633390 symbol=CreateClientInstance_140633390 status=cleaned name=sub_140633390 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_140633390()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0xB80));
    FactoryMemset_14119FFD0(storage, 0, 0xB80);
    return storage ? Construct_1406333F0(storage) : nullptr;
}

// @decomp va=0x140636390 symbol=CreateClientInstance_140636390 status=cleaned name=sub_140636390 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_140636390()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0xA80));
    FactoryMemset_14119FFD0(storage, 0, 0xA80);
    return storage ? Construct_140638110(storage) : nullptr;
}

// @decomp va=0x1406363f0 symbol=CreateClientInstance_1406363F0 status=cleaned name=sub_1406363f0 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_1406363F0()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0xA40));
    FactoryMemset_14119FFD0(storage, 0, 0xA40);
    return storage ? Construct_1406381B0(storage) : nullptr;
}

// @decomp va=0x14063eb60 symbol=CreateClientInstance_14063EB60 status=cleaned name=sub_14063eb60 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_14063EB60()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x1AC0));
    FactoryMemset_14119FFD0(storage, 0, 0x1AC0);
    return storage ? Construct_14063E860(storage) : nullptr;
}

// @decomp va=0x14066aee0 symbol=CreateClientInstance_14066AEE0 status=cleaned name=sub_14066aee0 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_14066AEE0()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x41C0));
    FactoryMemset_14119FFD0(storage, 0, 0x41C0);
    return storage ? Construct_14066AF40(storage) : nullptr;
}

// @decomp va=0x140690dd0 symbol=CreateClientInstance_140690DD0 status=cleaned name=sub_140690dd0 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_140690DD0()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x1340));
    FactoryMemset_14119FFD0(storage, 0, 0x1340);
    return storage ? Construct_1406928A0(storage) : nullptr;
}

// @decomp va=0x1406c7860 symbol=CreateClientInstance_1406C7860 status=cleaned name=sub_1406c7860 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_1406C7860()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0xB80));
    FactoryMemset_14119FFD0(storage, 0, 0xB80);
    return storage ? Construct_1406C8690(storage) : nullptr;
}

// @decomp va=0x1406e61c0 symbol=CreateClientInstance_1406E61C0 status=cleaned name=sub_1406e61c0 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_1406E61C0()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x1240));
    FactoryMemset_14119FFD0(storage, 0, 0x1240);
    return storage ? Construct_1406E6E20(storage) : nullptr;
}

// @decomp va=0x1406e71b0 symbol=CreateClientObject_1406E71B0 status=cleaned name=sub_1406e71b0 subsys=client_entities
extern "C" DECOMP_NOINLINE FactoryHeader* CreateClientObject_1406E71B0()
{
    auto* obj = static_cast<FactoryHeader*>(ClientFactory::Allocate(0x8));
    if (obj)
    {
        obj->vtable = g_VTable_1413FF9A0;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x1406f2a40 symbol=CreateClientInstance_1406F2A40 status=cleaned name=sub_1406f2a40 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_1406F2A40()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x340));
    return storage ? Construct_1406F2A90(storage) : nullptr;
}

// @decomp va=0x1406f5920 symbol=CreateClientInstance_1406F5920 status=cleaned name=sub_1406f5920 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_1406F5920()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x438));
    FactoryMemset_14119FFD0(storage, 0, 0x438);
    return storage ? Construct_1406F5980(storage) : nullptr;
}

// @decomp va=0x1406fa570 symbol=CreateClientInstance_1406FA570 status=cleaned name=sub_1406fa570 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_1406FA570()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x338));
    FactoryMemset_14119FFD0(storage, 0, 0x338);
    return storage ? Construct_1406FA5D0(storage) : nullptr;
}

// @decomp va=0x1407070e0 symbol=CreateClientObject_1407070E0 status=cleaned name=sub_1407070e0 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_1407070E0()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x38));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_1413F64A0;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x140707ff0 symbol=CreateClientObject_140707FF0 status=cleaned name=sub_140707ff0 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_140707FF0()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x80));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_1413EE218;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x140708550 symbol=CreateClientObject_140708550 status=cleaned name=sub_140708550 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_140708550()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x50));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_1413EE5A8;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x1407086d0 symbol=CreateClientObject_1407086D0 status=cleaned name=sub_1407086d0 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_1407086D0()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x50));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_1413EB978;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x1407088a0 symbol=CreateClientObject_1407088A0 status=cleaned name=sub_1407088a0 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_1407088A0()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x80));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_1413F4F28;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x140708da0 symbol=CreateClientObject_140708DA0 status=cleaned name=sub_140708da0 subsys=client_entities
extern "C" DECOMP_NOINLINE FactoryHeader* CreateClientObject_140708DA0()
{
    auto* obj = static_cast<FactoryHeader*>(ClientFactory::Allocate(0x8));
    if (obj)
    {
        obj->vtable = g_VTable_1413FDFB8;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x140723510 symbol=CreateClientObject_140723510 status=cleaned name=sub_140723510 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_140723510()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x28));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_141429E48;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x140723750 symbol=CreateClientObject_140723750 status=cleaned name=sub_140723750 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_140723750()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x40));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_14142AA08;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x140723a20 symbol=CreateClientObject_140723A20 status=cleaned name=sub_140723a20 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_140723A20()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x28));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_14142ABC0;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x140723bc0 symbol=CreateClientObject_140723BC0 status=cleaned name=sub_140723bc0 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_140723BC0()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x50));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_14142A980;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x140723d40 symbol=CreateClientObject_140723D40 status=cleaned name=sub_140723d40 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_140723D40()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x38));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_141428030;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x140724000 symbol=CreateClientInstance_140724000 status=cleaned name=sub_140724000 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_140724000()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x368));
    FactoryMemset_14119FFD0(storage, 0, 0x368);
    return storage ? Construct_1407240A0(storage) : nullptr;
}

// @decomp va=0x1407257f0 symbol=CreateClientInstance_1407257F0 status=cleaned name=sub_1407257f0 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_1407257F0()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x500));
    FactoryMemset_14119FFD0(storage, 0, 0x500);
    return storage ? Construct_140725900(storage) : nullptr;
}

// @decomp va=0x14073a600 symbol=CreateClientObject_14073A600 status=cleaned name=sub_14073a600 subsys=client_entities
extern "C" DECOMP_NOINLINE FactoryHeader* CreateClientObject_14073A600()
{
    auto* obj = static_cast<FactoryHeader*>(ClientFactory::Allocate(0x98));
    if (obj)
    {
        obj->vtable = g_VTable_141428068;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073a7c0 symbol=CreateClientObject_14073A7C0 status=cleaned name=sub_14073a7c0 subsys=client_entities
extern "C" DECOMP_NOINLINE FactoryHeader* CreateClientObject_14073A7C0()
{
    auto* obj = static_cast<FactoryHeader*>(ClientFactory::Allocate(0x50));
    if (obj)
    {
        obj->vtable = g_VTable_14142BB38;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073a8e0 symbol=CreateClientObject_14073A8E0 status=cleaned name=sub_14073a8e0 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_14073A8E0()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x38));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_141424CE0;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073aa60 symbol=CreateClientObject_14073AA60 status=cleaned name=sub_14073aa60 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_14073AA60()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x28));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_141426118;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073ab80 symbol=CreateClientObject_14073AB80 status=cleaned name=sub_14073ab80 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_14073AB80()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x20));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_141425E58;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073add0 symbol=CreateClientObject_14073ADD0 status=cleaned name=sub_14073add0 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_14073ADD0()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x28));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_14142ABF8;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073aef0 symbol=CreateClientObject_14073AEF0 status=cleaned name=sub_14073aef0 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_14073AEF0()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x28));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_14142B058;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073b040 symbol=CreateClientObject_14073B040 status=cleaned name=sub_14073b040 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_14073B040()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x28));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_14142BB70;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073b280 symbol=CreateClientObject_14073B280 status=cleaned name=sub_14073b280 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_14073B280()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x20));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_14142A018;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073b510 symbol=CreateClientObject_14073B510 status=cleaned name=sub_14073b510 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_14073B510()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x28));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_1414229B8;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073b7e0 symbol=CreateClientObject_14073B7E0 status=cleaned name=sub_14073b7e0 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_14073B7E0()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x20));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_141426070;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073ba60 symbol=CreateClientObject_14073BA60 status=cleaned name=sub_14073ba60 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_14073BA60()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x80));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_14142ADE0;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073bd00 symbol=CreateClientObject_14073BD00 status=cleaned name=sub_14073bd00 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_14073BD00()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x128));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_141429508;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073c010 symbol=CreateClientObject_14073C010 status=cleaned name=sub_14073c010 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_14073C010()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x128));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_1414261D8;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073c140 symbol=CreateClientObject_14073C140 status=cleaned name=sub_14073c140 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_14073C140()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x20));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_141422940;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073c2f0 symbol=CreateClientObject_14073C2F0 status=cleaned name=sub_14073c2f0 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_14073C2F0()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x20));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_141426B78;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073c490 symbol=CreateClientObject_14073C490 status=cleaned name=sub_14073c490 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_14073C490()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x20));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_1414260E0;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073c540 symbol=CreateClientObject_14073C540 status=cleaned name=sub_14073c540 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_14073C540()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x20));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_14142B0B0;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073c630 symbol=CreateClientObject_14073C630 status=cleaned name=sub_14073c630 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_14073C630()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x20));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_141429F18;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073c8a0 symbol=CreateClientObject_14073C8A0 status=cleaned name=sub_14073c8a0 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_14073C8A0()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x30));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_141424C70;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073cbc0 symbol=CreateClientObject_14073CBC0 status=cleaned name=sub_14073cbc0 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_14073CBC0()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x30));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_14142AA40;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073cf00 symbol=CreateClientObject_14073CF00 status=cleaned name=sub_14073cf00 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_14073CF00()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x20));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_14142A948;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073d190 symbol=CreateClientObject_14073D190 status=cleaned name=sub_14073d190 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_14073D190()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x130));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_14142A910;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073d270 symbol=CreateClientObject_14073D270 status=cleaned name=sub_14073d270 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_14073D270()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x20));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_141425E20;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073d310 symbol=CreateClientObject_14073D310 status=cleaned name=sub_14073d310 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_14073D310()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x38));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_141425DE8;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073d520 symbol=CreateClientObject_14073D520 status=cleaned name=sub_14073d520 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_14073D520()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x20));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_141424CA8;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073d5b0 symbol=CreateClientObject_14073D5B0 status=cleaned name=sub_14073d5b0 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_14073D5B0()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x20));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_14142AA90;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073d650 symbol=CreateClientObject_14073D650 status=cleaned name=sub_14073d650 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_14073D650()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x20));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_141426BB0;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073d700 symbol=CreateClientObject_14073D700 status=cleaned name=sub_14073d700 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_14073D700()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x20));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_1414260A8;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073d780 symbol=CreateClientObject_14073D780 status=cleaned name=sub_14073d780 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_14073D780()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x20));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_14142A050;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073d810 symbol=CreateClientObject_14073D810 status=cleaned name=sub_14073d810 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_14073D810()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x20));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_141426210;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073d900 symbol=CreateClientObject_14073D900 status=cleaned name=sub_14073d900 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_14073D900()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x20));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_141428938;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073d990 symbol=CreateClientObject_14073D990 status=cleaned name=sub_14073d990 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_14073D990()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x20));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_141426038;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073da40 symbol=CreateClientObject_14073DA40 status=cleaned name=sub_14073da40 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_14073DA40()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x20));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_141426170;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14073ddb0 symbol=CreateClientObject_14073DDB0 status=cleaned name=sub_14073ddb0 subsys=client_entities
extern "C" DECOMP_NOINLINE FactoryHeader* CreateClientObject_14073DDB0()
{
    auto* obj = static_cast<FactoryHeader*>(ClientFactory::Allocate(0x48));
    if (obj)
    {
        obj->vtable = g_VTable_141426A00;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x140747860 symbol=CreateClientObject_140747860 status=cleaned name=sub_140747860 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientFactoryObject* CreateClientObject_140747860()
{
    auto* obj = static_cast<ClientFactoryObject*>(ClientFactory::Allocate(0x20));
    if (obj)
    {
        obj->index = -1;
        obj->vtable = g_VTable_141424BE8;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x14082ae20 symbol=CreateClientInstance_14082AE20 status=cleaned name=sub_14082ae20 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_14082AE20()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0xA00));
    FactoryMemset_14119FFD0(storage, 0, 0xA00);
    return storage ? Construct_14082AE80(storage) : nullptr;
}

// @decomp va=0x140853160 symbol=CreateClientInstance_140853160 status=cleaned name=sub_140853160 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_140853160()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x1380));
    FactoryMemset_14119FFD0(storage, 0, 0x1380);
    return storage ? Construct_140853A40(storage) : nullptr;
}

// @decomp va=0x14087a150 symbol=CreateClientInstance_14087A150 status=cleaned name=sub_14087a150 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_14087A150()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0xF80));
    FactoryMemset_14119FFD0(storage, 0, 0xF80);
    return storage ? Construct_140875AE0(storage) : nullptr;
}

// @decomp va=0x14087f780 symbol=CreateClientInstance_14087F780 status=cleaned name=sub_14087f780 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_14087F780()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0xD00));
    FactoryMemset_14119FFD0(storage, 0, 0xD00);
    return storage ? Construct_14087A460(storage) : nullptr;
}

// @decomp va=0x14088e680 symbol=CreateClientInstance_14088E680 status=cleaned name=sub_14088e680 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_14088E680()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x1540));
    FactoryMemset_14119FFD0(storage, 0, 0x1540);
    return storage ? Construct_14088ECE0(storage) : nullptr;
}

// @decomp va=0x14089ac80 symbol=CreateClientInstance_14089AC80 status=cleaned name=sub_14089ac80 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_14089AC80()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0xA80));
    FactoryMemset_14119FFD0(storage, 0, 0xA80);
    return storage ? Construct_14089ACE0(storage) : nullptr;
}

// @decomp va=0x14089bbf0 symbol=CreateClientInstance_14089BBF0 status=cleaned name=sub_14089bbf0 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_14089BBF0()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0xA80));
    FactoryMemset_14119FFD0(storage, 0, 0xA80);
    return storage ? Construct_14089BB90(storage) : nullptr;
}

// @decomp va=0x1408a5810 symbol=CreateClientInstance_1408A5810 status=cleaned name=sub_1408a5810 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_1408A5810()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0xAC0));
    FactoryMemset_14119FFD0(storage, 0, 0xAC0);
    return storage ? Construct_1408A5870(storage) : nullptr;
}

// @decomp va=0x140922640 symbol=CreateClientInstance_140922640 status=cleaned name=sub_140922640 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_140922640()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x360));
    return storage ? Construct_140922690(storage) : nullptr;
}

// @decomp va=0x14092e8a0 symbol=CreateClientInstance_14092E8A0 status=cleaned name=sub_14092e8a0 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_14092E8A0()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x358));
    return storage ? Construct_14092F2D0(storage) : nullptr;
}

// @decomp va=0x140931040 symbol=CreateClientInstance_140931040 status=cleaned name=sub_140931040 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_140931040()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x7A8));
    return storage ? Construct_140933B70(storage) : nullptr;
}

// @decomp va=0x140937da0 symbol=CreateClientInstance_140937DA0 status=cleaned name=sub_140937da0 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_140937DA0()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x310));
    return storage ? Construct_140938950(storage, nullptr, nullptr) : nullptr;
}

// @decomp va=0x140939240 symbol=CreateClientInstance_140939240 status=cleaned name=sub_140939240 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_140939240()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x288));
    return storage ? Construct_140939290(storage, nullptr, nullptr) : nullptr;
}
