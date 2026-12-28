// @decomp-flags /d2ssa-sdsu-trees-
#include "tier0/platform.h"

namespace BufferCleanup
{
// CUtlMemory uses a negative grow size for externally owned storage.
struct Buffer
{
    void* data;
    u64 allocationCount;
    s64 growSize;
};

struct IMemAlloc
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void* data) = 0;
};

extern IMemAlloc* g_pMemAlloc; // 0x14d40b538
extern IMemAlloc* CreateGlobalMemAlloc(); // 0x140462930

static FORCEINLINE void Purge(Buffer& buffer)
{
    if (buffer.growSize < 0)
        return;

    if (buffer.data)
    {
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        g_pMemAlloc->Free(buffer.data);
        buffer.data = nullptr;
    }
    buffer.allocationCount = 0;
}
}

extern BufferCleanup::Buffer g_buffer_16570D728;

// @decomp va=0x140a1e230 symbol=Weapon_PurgeBuffer_16570D728 status=cleaned name=Weapon::PurgeBuffer_16570D728 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_PurgeBuffer_16570D728()
{
    BufferCleanup::Purge(g_buffer_16570D728);
}

extern BufferCleanup::Buffer g_buffer_14233FEF8;

// @decomp va=0x140a1e4a0 symbol=Weapon_PurgeBuffer_14233FEF8 status=cleaned name=Weapon::PurgeBuffer_14233FEF8 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_PurgeBuffer_14233FEF8()
{
    BufferCleanup::Purge(g_buffer_14233FEF8);
}

extern BufferCleanup::Buffer g_buffer_142337E90;

// @decomp va=0x140a1e500 symbol=Weapon_PurgeBuffer_142337E90 status=cleaned name=Weapon::PurgeBuffer_142337E90 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_PurgeBuffer_142337E90()
{
    BufferCleanup::Purge(g_buffer_142337E90);
}

extern BufferCleanup::Buffer g_buffer_16570C600;

// @decomp va=0x140a1e560 symbol=Weapon_PurgeBuffer_16570C600 status=cleaned name=Weapon::PurgeBuffer_16570C600 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_PurgeBuffer_16570C600()
{
    BufferCleanup::Purge(g_buffer_16570C600);
}

extern BufferCleanup::Buffer g_buffer_16570C5E0;

// @decomp va=0x140a1e5c0 symbol=Weapon_PurgeBuffer_16570C5E0 status=cleaned name=Weapon::PurgeBuffer_16570C5E0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_PurgeBuffer_16570C5E0()
{
    BufferCleanup::Purge(g_buffer_16570C5E0);
}

extern BufferCleanup::Buffer g_buffer_165E4B788;

// @decomp va=0x140fe47e0 symbol=Weapon_PurgeBuffer_165E4B788 status=cleaned name=Weapon::PurgeBuffer_165E4B788 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_PurgeBuffer_165E4B788()
{
    BufferCleanup::Purge(g_buffer_165E4B788);
}

extern BufferCleanup::Buffer g_buffer_165E4A5F0;

// @decomp va=0x140fe4a50 symbol=Weapon_PurgeBuffer_165E4A5F0 status=cleaned name=Weapon::PurgeBuffer_165E4A5F0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_PurgeBuffer_165E4A5F0()
{
    BufferCleanup::Purge(g_buffer_165E4A5F0);
}

extern BufferCleanup::Buffer g_buffer_1427C6560;

// @decomp va=0x140fe4ab0 symbol=Weapon_PurgeBuffer_1427C6560 status=cleaned name=Weapon::PurgeBuffer_1427C6560 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_PurgeBuffer_1427C6560()
{
    BufferCleanup::Purge(g_buffer_1427C6560);
}

extern BufferCleanup::Buffer g_buffer_165E4B878;

// @decomp va=0x140fe4b10 symbol=Weapon_PurgeBuffer_165E4B878 status=cleaned name=Weapon::PurgeBuffer_165E4B878 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_PurgeBuffer_165E4B878()
{
    BufferCleanup::Purge(g_buffer_165E4B878);
}

extern BufferCleanup::Buffer g_buffer_165E4B768;

// @decomp va=0x140fe4b70 symbol=Weapon_PurgeBuffer_165E4B768 status=cleaned name=Weapon::PurgeBuffer_165E4B768 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_PurgeBuffer_165E4B768()
{
    BufferCleanup::Purge(g_buffer_165E4B768);
}

extern BufferCleanup::Buffer g_buffer_1427D4820;

// @decomp va=0x141029420 symbol=Weapon_PurgeBuffer_1427D4820 status=cleaned name=Weapon::PurgeBuffer_1427D4820 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_PurgeBuffer_1427D4820()
{
    BufferCleanup::Purge(g_buffer_1427D4820);
}

extern BufferCleanup::Buffer g_buffer_165E58200;

// @decomp va=0x1410381a0 symbol=Weapon_PurgeBuffer_165E58200 status=cleaned name=Weapon::PurgeBuffer_165E58200 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_PurgeBuffer_165E58200()
{
    BufferCleanup::Purge(g_buffer_165E58200);
}
