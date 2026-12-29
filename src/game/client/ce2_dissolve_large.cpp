#include "tier0/platform.h"
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: EntityDissolve_Init.
// ---------------------------------------------------------------------------

namespace
{
template<typename T>
FORCEINLINE T& Field(byte* object, size_t offset)
{
    return *reinterpret_cast<T*>(object + offset);
}

extern "C" void InitBaseEntity_1406161B0(byte*);
extern "C" byte VTable_1413CDFF0[];
extern "C" byte VTable_1413DBA08[];
extern "C" byte VTable_1413DB940[];
extern "C" byte VTable_1413D3F80[];
extern "C" byte VTable_1413DF3B0[];
extern "C" byte VTable_1413CB280[];
}

// @decomp va=0x140631ae0 symbol=EntityDissolve_Init status=cleaned name=EntityDissolve_Init subsys=client_entities
extern "C" byte* EntityDissolve_Init(byte* self)
{
    InitBaseEntity_1406161B0(self);
    Field<void*>(self, 0x0) = VTable_1413CDFF0;
    Field<void*>(self, 0x10) = VTable_1413DBA08;
    Field<void*>(self, 0x18) = VTable_1413DB940;
    Field<void*>(self, 0x20) = VTable_1413D3F80;
    Field<void*>(self, 0x28) = VTable_1413DF3B0;
    Field<void*>(self, 0xA00) = VTable_1413CB280;
    _ReadWriteBarrier();
    Field<int>(self, 0xA50) = -1;
    Field<void*>(self, 0xA58) = nullptr;
    Field<void*>(self, 0xA68) = nullptr;
    Field<bool>(self, 0xA4C) = false;
    Field<bool>(self, 0xA60) = true;
    Field<bool>(self, 0xA38) = true;
    return self;
}
