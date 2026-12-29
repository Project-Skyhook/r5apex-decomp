// Server world: initializes networked entity table state.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <float.h>
#include <string.h>

namespace NetworkState
{
struct ChangeHandler
{
    virtual void Notify(void* field) = 0;
};
struct Entry { void* entity; unsigned serial; byte pad[36]; };
struct Matrix { float m[3][4]; };
struct Quaternion { float x, y, z, w; };
extern "C" Entry entries_14241F1A8[];
extern "C" Quaternion identity_141F06DA0;
extern "C" byte methods_14155DB80[];
extern "C" byte methods_14154C560[];
extern "C" byte methods_14155AB20[];
extern "C" byte methods_141558F78[];
extern "C" byte methods_14154BC80[];

template<typename T>
static FORCEINLINE T& Field(byte* object, size_t offset)
{
    return *reinterpret_cast<T*>(object + offset);
}

template<typename T>
static FORCEINLINE void Set(byte* self, size_t offset, const T& value, size_t owner = 0)
{
    T& field = Field<T>(self, offset);
    if (field != value)
    {
        reinterpret_cast<ChangeHandler*>(reinterpret_cast<byte*>(&field) - (offset - owner))->Notify(&field);
        field = value;
    }
}

template<bool fromField = false, typename T>
static FORCEINLINE void Assign(byte* self, size_t offset, const T& value)
{
    T& field = Field<T>(self, offset);
    auto* owner = reinterpret_cast<ChangeHandler*>(fromField ? reinterpret_cast<byte*>(&field) - offset : self);
    owner->Notify(&field);
    field = value;
}

static FORCEINLINE void InitList(byte* self)
{
    Field<u64>(self, 0x08) = 0;
    Field<u64>(self, 0x10) = 0;
    Field<u64>(self, 0x18) = 0;
    Field<u64>(self, 0x20) = 0;
    Field<u64>(self, 0x28) = 0;
    Field<u64>(self, 0x3c) = 0;
    Field<int>(self, 0x38) = 0;
    Field<int>(self, 0x44) = 0;
}

static FORCEINLINE void InitBlock(byte* self)
{
    Field<int>(self, 0x78) = 0;
    Field<int>(self, 0x94) = 0;
    Field<u64>(self, 0x9c) = 0;
    Field<int>(self, 0xa8) = 0;
}
}
using namespace NetworkState;

// @decomp va=0x140de1bb0 symbol=InitializeNetworkState_140DE1BB0 status=cleaned name=InitializeNetworkState subsys=server_and_world
extern "C" byte* InitializeNetworkState_140DE1BB0(byte* self)
{
    Field<void*>(self, 0) = methods_14155DB80;
    Field<u64>(self, 0x2c) = 0;
    Field<int>(self, 0x34) = 0;
    Field<int>(self, 0x38) = 0;
    Field<u64>(self, 0x3c) = 0;
    Field<int>(self, 0x48) = 0;
    Field<u64>(self, 0x60) = 0;
    Field<int>(self, 0x68) = 0;
    Field<int>(self, 0x70) = 0;
    Field<int>(self, 0x78) = 0;
    Field<int>(self, 0x84) = -1;
    InitList(self + 0xa0);
    InitList(self + 0xf0);
    InitBlock(self + 0x140);
    Field<void*>(self, 0xa0) = methods_14154C560;
    Field<void*>(self, 0x88) = methods_14155AB20;
    Field<void*>(self, 0xf0) = methods_141558F78;
    Field<void*>(self, 0x140) = methods_14154BC80;
    Field<int>(self, 0x1f4) = -1;
    Field<u64>(self, 0x204) = 0;
    Field<u64>(self, 0x20c) = 0;
    Field<int>(self, 0x214) = 0;
    Field<int>(self, 0x21c) = -1;
    Field<int>(self, 0x220) = 0;
    Field<u64>(self, 0x22c) = 0;
    Field<int>(self, 0x23c) = 0;
    Field<int>(self, 0x244) = 0;
    Field<int>(self, 0x254) = 0;
    Field<int>(self, 0x25c) = 0;
    Field<int>(self, 0x264) = 0;
    Field<u64>(self, 0x2bc) = 0;
    Field<int>(self, 0x2b8) = 0;
    Field<u64>(self, 0x2c4) = 0;
    Field<u64>(self, 0x2cc) = 0;
    Field<u64>(self, 0x2dc) = 0;
    Field<int>(self, 0x2d8) = 0;
    Field<u64>(self, 0x2e8) = 0;
    Field<int>(self, 0x2e4) = 0;
    Field<u64>(self, 0x2f4) = 0;
    Field<int>(self, 0x2f0) = 0;
    Field<u64>(self, 0x2fc) = -1;
    Field<int>(self, 0x304) = -1;
    Field<u64>(self, 0x308) = 0;
    Field<u64>(self, 0x310) = 0;
    Field<u64>(self, 0x318) = 0;
    Field<int>(self, 0x324) = -1;

    Set(self, 0x7c, 0);
    Set(self, 0x80, 0);
    Set(self, 0x1a8, 0, 0x140);
    Set(self, 0x1ac, 0, 0x140);
    Set(self, 0x1b0, 0, 0x140);
    Field<u64>(self, 0x58) = 0;
    Set(self, 0x6c, byte(1));
    Set(self, 0x38, 0.0f);
    Set(self, 0x3c, 0.0f);
    Set(self, 0x40, 0.0f);
    Set(self, 0x60, 1.0f);
    Set(self, 0x64, 1.0f);
    Set(self, 0x68, 1.0f);
    Set(self, 0x1dc, -FLT_MAX);
    Set(self, 0x1e0, -FLT_MAX);
    self[0x1e4] = 0;
    Set(self, 0x1e8, -1.0f);
    Set(self, 0x1ec, 0);
    Set(self, 0x1f0, -1);
    u32 handle = Field<u32>(self, 0x1f4);
    if (handle != ~0u)
    {
        u64 slot = u16(handle) * (sizeof(Entry) / sizeof(u64));
        Entry& entry = *reinterpret_cast<Entry*>(reinterpret_cast<u64*>(entries_14241F1A8) + slot);
        if (entry.serial == (handle >> 16) && entry.entity)
            Assign(self, 0x1f4, -1);
    }
    Set(self, 0x1f8, 0);
    Set(self, 0x1fc, 0);
    Set(self, 0x200, byte(0));
    Set(self, 0x234, byte(1));
    Set(self, 0x235, byte(1));
    Set(self, 0x78, 0.0f);
    float* matrix = reinterpret_cast<float*>(self + 0x268);
    memset(matrix, 0, sizeof(Matrix));
    matrix[0] = 1.0f;
    matrix[5] = 1.0f;
    matrix[10] = 1.0f;
    Assign(self, 0x298, identity_141F06DA0);
    Assign<true>(self, 0x2a8, identity_141F06DA0);
    Assign<true>(self, 0x2c4, 0.0f);
    Assign(self, 0x2c8, 0.0f);
    Assign(self, 0x2d0, 1.0f);
    Assign(self, 0x2d4, 1);
    return self;
}
