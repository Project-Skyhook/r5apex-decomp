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

extern BufferCleanup::Buffer g_buffer_1641E4F70;

// @decomp va=0x140496670 symbol=Vgui_PurgeBuffer_1641E4F70 status=cleaned name=Vgui::PurgeBuffer_1641E4F70 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Vgui_PurgeBuffer_1641E4F70()
{
    BufferCleanup::Purge(g_buffer_1641E4F70);
}

extern BufferCleanup::Buffer g_buffer_1641E5118;

// @decomp va=0x1404aa430 symbol=Vgui_PurgeBuffer_1641E5118 status=cleaned name=Vgui::PurgeBuffer_1641E5118 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Vgui_PurgeBuffer_1641E5118()
{
    BufferCleanup::Purge(g_buffer_1641E5118);
}

extern BufferCleanup::Buffer g_buffer_1641E5500;

// @decomp va=0x1405118d0 symbol=Vgui_PurgeBuffer_1641E5500 status=cleaned name=Vgui::PurgeBuffer_1641E5500 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Vgui_PurgeBuffer_1641E5500()
{
    BufferCleanup::Purge(g_buffer_1641E5500);
}

extern BufferCleanup::Buffer g_buffer_141F0AF88;

// @decomp va=0x1405315a0 symbol=Vgui_PurgeBuffer_141F0AF88 status=cleaned name=Vgui::PurgeBuffer_141F0AF88 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Vgui_PurgeBuffer_141F0AF88()
{
    BufferCleanup::Purge(g_buffer_141F0AF88);
}

extern BufferCleanup::Buffer g_buffer_1641E62C0;

// @decomp va=0x140533840 symbol=Vgui_PurgeBuffer_1641E62C0 status=cleaned name=Vgui::PurgeBuffer_1641E62C0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Vgui_PurgeBuffer_1641E62C0()
{
    BufferCleanup::Purge(g_buffer_1641E62C0);
}
