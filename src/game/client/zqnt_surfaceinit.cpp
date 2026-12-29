#include <intrin.h>
// @decomp-ltcg
#include "tier0/platform.h"

namespace Breakable
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual byte *Alloc(size_t) = 0;
};
struct Methods
{
    void *pad[32];
    void (*Init)(byte*, int, int, bool);
};
extern "C"
{
    extern Allocator *g_Allocator_14D40B538;
    Allocator *Create_140462930();
    void InitBase_1406161B0(byte*);
    void *Clear_14119FFD0(void*, int, size_t);
    extern Methods g_Table_1413D3528;
    extern byte g_Table_1413E0CC8[], g_Table_1413E4E38[], g_Table_1413E21B8[];
    extern byte g_Table_1413D6268[], g_Table_1413DEF78[];
}

template<typename T>
static FORCEINLINE T& Field(byte *self, int offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

struct Base { byte pad[24]; };
struct Networkable { byte pad2[0xf00 - 24]; };
struct Surface : Base, Networkable
{
    static FORCEINLINE void *operator new(size_t size) noexcept
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = Create_140462930();
        byte *self = g_Allocator_14D40B538->Alloc(0xf00);
        Clear_14119FFD0(self, 0, 0xf00);
        return self;
    }
    FORCEINLINE Surface()
    {
        auto self = reinterpret_cast<byte*>(this);
        InitBase_1406161B0(self);
        auto networkable = reinterpret_cast<byte*>(static_cast<Networkable*>(this));
        Field<Methods*>(self, 0) = &g_Table_1413D3528;
        Field<byte*>(self, 0x10) = g_Table_1413E0CC8;
        Field<byte*>(networkable, 0) = g_Table_1413E4E38;
        Field<byte*>(self, 0x20) = g_Table_1413E21B8;
        Field<byte*>(self, 0x28) = g_Table_1413D6268;
        Field<byte*>(self, 0xa00) = g_Table_1413DEF78;
        Field<s64>(reinterpret_cast<byte*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)self))), 0xa58) = 0;
        Field<s64>(self, 0xa60) = 0;
        Field<s64>(self, 0xa68) = 0;
        Field<unsigned>(self, 0xa78) = 0xffff0000;
        Field<int>(self, 0xa70) = -1;
        Field<int>(self, 0xa74) = 0xffff;
        Field<s64>(self, 0xa80) = 0;
        Field<void*>(self, 0xd88) = nullptr;
        Field<void*>(self, 0xda0) = nullptr;
        Field<void*>(self, 0xdb8) = nullptr;
        Field<void*>(self, 0xdd0) = nullptr;
        Field<void*>(self, 0xde8) = nullptr;
        Field<void*>(self, 0xe00) = nullptr;
        Field<void*>(self, 0xe18) = nullptr;
        Field<void*>(self, 0xe30) = nullptr;
        Field<void*>(self, 0xe48) = nullptr;
        Field<void*>(self, 0xe60) = nullptr;
        Field<s64>(self, 0xa18) = 0;
        Field<s64>(self, 0xa20) = 0;
        Field<void*>(self, 0xe78) = nullptr;
        Field<s64>(self, 0xa28) = 0;
        Field<void*>(self, 0xe90) = nullptr;
        Field<void*>(self, 0xea8) = nullptr;
        Field<s64>(self, 0xa30) = 0;
        Field<s64>(self, 0xa38) = 0;
        Field<void*>(self, 0xec0) = nullptr;
        Field<s64>(self, 0xa40) = 0;
        Field<int>(self, 0x4dc) |= 0x800;
        self[0xa48] = 0;
        Field<int>(self, 0xa50) = 0;
        Clear_14119FFD0(self + 0xb88, 0xff, 256);
    }
};

// @decomp va=0x140638450 symbol=CreateSurface_140638450 status=cleaned name=CreateSurface subsys=client_entities
extern "C" byte *CreateSurface_140638450(int index, int serial)
{
    auto surface = new Surface;
    auto self = reinterpret_cast<byte*>(surface);
    if (!self)
        return nullptr;
    Field<Methods*>(self, 0)->Init(self, index, serial, true);
    return reinterpret_cast<byte*>(static_cast<Networkable*>(surface));
}
}
