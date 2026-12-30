#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct ImeEntry { u8 data[0x94]; };
struct ImeTextStore
{
    u8       pad_00[0x78];
    ImeEntry result[2];
    ImeEntry composition[2];
    u8       pad_mid[0x173c - 0x1a0 - 2 * 0x94];
    u32      ids[0x2b];
    u8       pad_17e8[3];
    u8       pending;
    u8       idCount;
    u8       pad_17ed[3];
    u8       updateResult;
    u8       updateComposition;
    u8       curIdx;
    u8       srcIdx;
};
static_assert(offsetof(ImeTextStore, composition) == 0x1a0, "composition");
static_assert(offsetof(ImeTextStore, ids) == 0x173c, "ids");
static_assert(offsetof(ImeTextStore, pending) == 0x17eb, "pending");

struct InputSystem
{
    struct Methods
    {
        void* reserved[19];
        void (*Notify)(InputSystem*, u32);
    }* methods;
};

extern "C" InputSystem* g_System_14D40B380;
extern "C" void ImeCandidate_Copy(ImeEntry* dst, const ImeEntry* src);
extern "C" void SanitizeCandidate_14039BC80(ImeEntry* entry);
}

// @decomp va=0x14039e100 symbol=ImeTextStore_CommitUpdates status=cleaned name=ImeTextStore::vfunc_19 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ImeTextStore_CommitUpdates(ImeTextStore* self)
{
    self->pending = 0;
    if (self->updateResult)
    {
        ImeCandidate_Copy(&self->result[self->curIdx], &self->result[self->srcIdx]);
        unsigned idx = _mm_cvtsi128_si32(_mm_cvtsi32_si128(self->curIdx));
        auto* arr = self->result;
        _ReadBarrier();
        SanitizeCandidate_14039BC80(arr + idx);
    }
    if (self->updateComposition)
    {
        ImeCandidate_Copy(&self->composition[self->curIdx], &self->composition[self->srcIdx]);
        unsigned idx = _mm_cvtsi128_si32(_mm_cvtsi32_si128(self->curIdx));
        auto* arr = self->composition;
        _ReadBarrier();
        SanitizeCandidate_14039BC80(arr + idx);
    }

    for (s32 i = 0; i < self->idCount; ++i)
        g_System_14D40B380->methods->Notify(g_System_14D40B380, self->ids[i]);
    self->idCount = 0;
}
