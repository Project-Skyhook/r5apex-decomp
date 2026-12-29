// Source Engine vscript (codecs/miles): Miles_CompoundAssignment implementation.
#include "tier0/platform.h"


namespace
{
struct Compiler { int state, token; void* arena; };
struct Instruction { int op, first, result; short second, flags; };
extern "C" void Load_141073BC0(Compiler*, int, int, int);
extern "C" void Compile_14107ED60(Compiler*, void*, int);
extern "C" int Pop_1410856E0(void*);
extern "C" int Push_141085560(void*, int);
extern "C" void Emit_141086630(void*, Instruction*);
extern "C" void Store_141073F30(Compiler*, int, int);
}

// @decomp va=0x141070ac0 symbol=Miles_CompoundAssignment_141070AC0 status=cleaned name=Miles_CompoundAssignment subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_CompoundAssignment_141070AC0(Compiler* self, int token, int target, int mode, void* expr)
{
    Load_141073BC0(self, target, -1, 0);
    Compile_14107ED60(self, expr, -1);
    int op;
    switch (token)
    {
    case 0x121: op = 0x43; break;
    case 0x122: op = 0x44; break;
    case 0x13d: op = 0x45; break;
    case 0x13e: op = 0x46; break;
    case 0x13f: op = 0x47; break;
    default: op = 0;
    }
    int first = Pop_1410856E0(self->arena);
    int second = Pop_1410856E0(self->arena);
    {
        Instruction inst;
        inst.op = op;
        inst.result = Push_141085560(self->arena, -1);
        inst.first = first;
        inst.second = static_cast<short>(second);
        inst.flags = 0;
        Emit_141086630(self->arena, &inst);
    }
    Store_141073F30(self, target, mode);
}
