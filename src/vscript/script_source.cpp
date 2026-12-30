#include "tier0/platform.h"

struct ScriptSourceBuffer
{
    const s8* start;
    const s8* end;
    const s8* cursor;
};

// @decomp va=0x141065fc0 symbol=SQ_ReadSourceByte status=cleaned name=SQ_ReadSourceByte subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 SQ_ReadSourceByte(ScriptSourceBuffer* source)
{
    return *source->cursor++;
}

// @decomp va=0x141065fd0 symbol=SQ_RewindSource status=cleaned name=SQ_RewindSource subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQ_RewindSource(ScriptSourceBuffer* source)
{
    source->cursor = source->start;
}
