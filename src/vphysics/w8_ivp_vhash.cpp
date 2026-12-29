// IVP hash table constructor and destructor

#include "tier0/platform.h"
#include <cstring>

namespace IvpVHashImpl
{
    struct IMemAlloc
    {
        virtual void V00();
        virtual void* Alloc(u64 sz);       // +0x08
        virtual void V02();
        virtual void V03();
        virtual void V04();
        virtual void Free(void* p);        // +0x28
    };

    extern IMemAlloc* g_pMemAlloc;
    extern IMemAlloc* CreateGlobalMemAlloc();

    static FORCEINLINE IMemAlloc* MemAlloc()
    {
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        return g_pMemAlloc;
    }

    struct IVP_VHash_Store_Elem
    {
        u32 hash_index;
        u32 _pad;
        void* elem;
    };

    struct IVP_VHash
    {
        s32 buffersize_minus_one;   // +0x08
        u32 nelems;                 // +0x0C (low 24 bits = nelems, high 8 bits = dont_free)
        IVP_VHash_Store_Elem* elems;// +0x10

        virtual ~IVP_VHash();
        IVP_VHash(s32 size);
    };

    // @decomp va=0x14058a400 symbol=??1IVP_VHash@IvpVHashImpl@@UEAA@XZ status=cleaned name=IVP_VHash::~IVP_VHash subsys=physics
    IVP_VHash::~IVP_VHash()
    {
        if (!(nelems & 0xFF000000u))
        {
            IVP_VHash_Store_Elem* p = elems;
            if (p)
            {
                MemAlloc()->Free(p);
                elems = nullptr;
            }
        }
    }

    // @decomp va=0x14058a330 symbol=??0IVP_VHash@IvpVHashImpl@@QEAA@H@Z status=cleaned name=IVP_VHash::IVP_VHash subsys=physics
    IVP_VHash::IVP_VHash(s32 size)
    {
        nelems &= 0xFF000000u;
        buffersize_minus_one = size - 1;
        s32 byteSize = size * static_cast<s32>(sizeof(IVP_VHash_Store_Elem));
        IMemAlloc* a = g_pMemAlloc;
        reinterpret_cast<u8*>(&nelems)[3] = 0;
        if (!a)
        {
            a = CreateGlobalMemAlloc();
            g_pMemAlloc = a;
        }
        void* mem = a->Alloc(static_cast<s64>(byteSize));
        std::memset(mem, 0, static_cast<s64>(byteSize));
        elems = static_cast<IVP_VHash_Store_Elem*>(mem);
    }
}
