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

extern BufferCleanup::Buffer g_buffer_141F2F590;

// @decomp va=0x1406b3210 symbol=Client_PurgeBuffer_141F2F590 status=cleaned name=Client::PurgeBuffer_141F2F590 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_PurgeBuffer_141F2F590()
{
    BufferCleanup::Purge(g_buffer_141F2F590);
}

extern BufferCleanup::Buffer g_buffer_1643234F8;

// @decomp va=0x1406b3730 symbol=Client_PurgeBuffer_1643234F8 status=cleaned name=Client::PurgeBuffer_1643234F8 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_PurgeBuffer_1643234F8()
{
    BufferCleanup::Purge(g_buffer_1643234F8);
}

extern BufferCleanup::Buffer g_buffer_16434DBD8;

// @decomp va=0x1406b7740 symbol=Client_PurgeBuffer_16434DBD8 status=cleaned name=Client::PurgeBuffer_16434DBD8 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_PurgeBuffer_16434DBD8()
{
    BufferCleanup::Purge(g_buffer_16434DBD8);
}

extern BufferCleanup::Buffer g_buffer_16434D920;

// @decomp va=0x1406b77a0 symbol=Client_PurgeBuffer_16434D920 status=cleaned name=Client::PurgeBuffer_16434D920 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_PurgeBuffer_16434D920()
{
    BufferCleanup::Purge(g_buffer_16434D920);
}

extern BufferCleanup::Buffer g_buffer_164323228;

// @decomp va=0x1406b7800 symbol=Client_PurgeBuffer_164323228 status=cleaned name=Client::PurgeBuffer_164323228 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_PurgeBuffer_164323228()
{
    BufferCleanup::Purge(g_buffer_164323228);
}

extern BufferCleanup::Buffer g_buffer_16434DB88;

// @decomp va=0x1406b7860 symbol=Client_PurgeBuffer_16434DB88 status=cleaned name=Client::PurgeBuffer_16434DB88 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_PurgeBuffer_16434DB88()
{
    BufferCleanup::Purge(g_buffer_16434DB88);
}

extern BufferCleanup::Buffer g_buffer_16434DC08;

// @decomp va=0x1406b78c0 symbol=Client_PurgeBuffer_16434DC08 status=cleaned name=Client::PurgeBuffer_16434DC08 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_PurgeBuffer_16434DC08()
{
    BufferCleanup::Purge(g_buffer_16434DC08);
}

extern BufferCleanup::Buffer g_buffer_16434DCB0;

// @decomp va=0x1406b7c20 symbol=Client_PurgeBuffer_16434DCB0 status=cleaned name=Client::PurgeBuffer_16434DCB0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_PurgeBuffer_16434DCB0()
{
    BufferCleanup::Purge(g_buffer_16434DCB0);
}

extern BufferCleanup::Buffer g_buffer_16434DC70;

// @decomp va=0x1406b7c80 symbol=Client_PurgeBuffer_16434DC70 status=cleaned name=Client::PurgeBuffer_16434DC70 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_PurgeBuffer_16434DC70()
{
    BufferCleanup::Purge(g_buffer_16434DC70);
}

extern BufferCleanup::Buffer g_buffer_16447CA60;

// @decomp va=0x14070e610 symbol=Client_PurgeBuffer_16447CA60 status=cleaned name=Client::PurgeBuffer_16447CA60 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_PurgeBuffer_16447CA60()
{
    BufferCleanup::Purge(g_buffer_16447CA60);
}

extern BufferCleanup::Buffer g_buffer_16447CB18;

// @decomp va=0x14070e670 symbol=Client_PurgeBuffer_16447CB18 status=cleaned name=Client::PurgeBuffer_16447CB18 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_PurgeBuffer_16447CB18()
{
    BufferCleanup::Purge(g_buffer_16447CB18);
}

extern BufferCleanup::Buffer g_buffer_1428665C0;

// @decomp va=0x14070e8e0 symbol=Client_PurgeBuffer_1428665C0 status=cleaned name=Client::PurgeBuffer_1428665C0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_PurgeBuffer_1428665C0()
{
    BufferCleanup::Purge(g_buffer_1428665C0);
}

extern BufferCleanup::Buffer g_buffer_16447CAC8;

// @decomp va=0x14070ec80 symbol=Client_PurgeBuffer_16447CAC8 status=cleaned name=Client::PurgeBuffer_16447CAC8 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_PurgeBuffer_16447CAC8()
{
    BufferCleanup::Purge(g_buffer_16447CAC8);
}

extern BufferCleanup::Buffer g_buffer_16447CA40;

// @decomp va=0x14070ece0 symbol=Client_PurgeBuffer_16447CA40 status=cleaned name=Client::PurgeBuffer_16447CA40 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_PurgeBuffer_16447CA40()
{
    BufferCleanup::Purge(g_buffer_16447CA40);
}

extern BufferCleanup::Buffer g_buffer_1422D22B8;

// @decomp va=0x14070ed40 symbol=Client_PurgeBuffer_1422D22B8 status=cleaned name=Client::PurgeBuffer_1422D22B8 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_PurgeBuffer_1422D22B8()
{
    BufferCleanup::Purge(g_buffer_1422D22B8);
}

extern BufferCleanup::Buffer g_buffer_1647B57B8;

// @decomp va=0x1407b4d00 symbol=Client_PurgeBuffer_1647B57B8 status=cleaned name=Client::PurgeBuffer_1647B57B8 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_PurgeBuffer_1647B57B8()
{
    BufferCleanup::Purge(g_buffer_1647B57B8);
}

extern BufferCleanup::Buffer g_buffer_1647B4FD8;

// @decomp va=0x1407b4d60 symbol=Client_PurgeBuffer_1647B4FD8 status=cleaned name=Client::PurgeBuffer_1647B4FD8 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_PurgeBuffer_1647B4FD8()
{
    BufferCleanup::Purge(g_buffer_1647B4FD8);
}

extern BufferCleanup::Buffer g_buffer_1647B4FB8;

// @decomp va=0x1407b4dc0 symbol=Client_PurgeBuffer_1647B4FB8 status=cleaned name=Client::PurgeBuffer_1647B4FB8 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_PurgeBuffer_1647B4FB8()
{
    BufferCleanup::Purge(g_buffer_1647B4FB8);
}

extern BufferCleanup::Buffer g_buffer_1647B5058;

// @decomp va=0x1407b4e20 symbol=Client_PurgeBuffer_1647B5058 status=cleaned name=Client::PurgeBuffer_1647B5058 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_PurgeBuffer_1647B5058()
{
    BufferCleanup::Purge(g_buffer_1647B5058);
}

extern BufferCleanup::Buffer g_buffer_1422E8F60;

// @decomp va=0x14084a740 symbol=Client_PurgeBuffer_1422E8F60 status=cleaned name=Client::PurgeBuffer_1422E8F60 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_PurgeBuffer_1422E8F60()
{
    BufferCleanup::Purge(g_buffer_1422E8F60);
}

extern BufferCleanup::Buffer g_buffer_1647BEE08;

// @decomp va=0x14084a830 symbol=Client_PurgeBuffer_1647BEE08 status=cleaned name=Client::PurgeBuffer_1647BEE08 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_PurgeBuffer_1647BEE08()
{
    BufferCleanup::Purge(g_buffer_1647BEE08);
}

extern BufferCleanup::Buffer g_buffer_14231EB30;

// @decomp va=0x14084ac80 symbol=Client_PurgeBuffer_14231EB30 status=cleaned name=Client::PurgeBuffer_14231EB30 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_PurgeBuffer_14231EB30()
{
    BufferCleanup::Purge(g_buffer_14231EB30);
}

extern BufferCleanup::Buffer g_buffer_142319240;

// @decomp va=0x14084b3a0 symbol=Client_PurgeBuffer_142319240 status=cleaned name=Client::PurgeBuffer_142319240 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_PurgeBuffer_142319240()
{
    BufferCleanup::Purge(g_buffer_142319240);
}

extern BufferCleanup::Buffer g_buffer_1422E4E38;

// @decomp va=0x14084b400 symbol=Client_PurgeBuffer_1422E4E38 status=cleaned name=Client::PurgeBuffer_1422E4E38 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_PurgeBuffer_1422E4E38()
{
    BufferCleanup::Purge(g_buffer_1422E4E38);
}

extern BufferCleanup::Buffer g_buffer_1647BEEE0;

// @decomp va=0x14084b460 symbol=Client_PurgeBuffer_1647BEEE0 status=cleaned name=Client::PurgeBuffer_1647BEEE0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_PurgeBuffer_1647BEEE0()
{
    BufferCleanup::Purge(g_buffer_1647BEEE0);
}

extern BufferCleanup::Buffer g_buffer_164C68CE0;

// @decomp va=0x1408fe900 symbol=Client_PurgeBuffer_164C68CE0 status=cleaned name=Client::PurgeBuffer_164C68CE0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_PurgeBuffer_164C68CE0()
{
    BufferCleanup::Purge(g_buffer_164C68CE0);
}

extern BufferCleanup::Buffer g_buffer_164C7C8E0;

// @decomp va=0x1408ffc40 symbol=Client_PurgeBuffer_164C7C8E0 status=cleaned name=Client::PurgeBuffer_164C7C8E0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_PurgeBuffer_164C7C8E0()
{
    BufferCleanup::Purge(g_buffer_164C7C8E0);
}

extern BufferCleanup::Buffer g_buffer_164C68D70;

// @decomp va=0x1408ffca0 symbol=Client_PurgeBuffer_164C68D70 status=cleaned name=Client::PurgeBuffer_164C68D70 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_PurgeBuffer_164C68D70()
{
    BufferCleanup::Purge(g_buffer_164C68D70);
}

extern BufferCleanup::Buffer g_buffer_164C68CA0;

// @decomp va=0x1408ffec0 symbol=Client_PurgeBuffer_164C68CA0 status=cleaned name=Client::PurgeBuffer_164C68CA0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_PurgeBuffer_164C68CA0()
{
    BufferCleanup::Purge(g_buffer_164C68CA0);
}

extern BufferCleanup::Buffer g_buffer_1647D8BA8;

// @decomp va=0x1408fffa0 symbol=Client_PurgeBuffer_1647D8BA8 status=cleaned name=Client::PurgeBuffer_1647D8BA8 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_PurgeBuffer_1647D8BA8()
{
    BufferCleanup::Purge(g_buffer_1647D8BA8);
}

extern BufferCleanup::Buffer g_buffer_142328BC0;

// @decomp va=0x140901010 symbol=Client_PurgeBuffer_142328BC0 status=cleaned name=Client::PurgeBuffer_142328BC0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_PurgeBuffer_142328BC0()
{
    BufferCleanup::Purge(g_buffer_142328BC0);
}
