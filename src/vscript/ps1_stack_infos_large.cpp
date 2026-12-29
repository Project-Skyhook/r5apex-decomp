// Source Engine vscript: sq_stackinfos implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Object
{
    u32 type;
    u32 flags;
    void* ptr;

    FORCEINLINE const char* String() const
    {
        return static_cast<const char*>(ptr) + 0x40;
    }
};
struct Line
{
    int line, op;
};
struct Instruction
{
    byte data[16];
};
struct Proto
{
    byte state[0x48];
    Object source;
    Object name;
    byte info[0x30];
    int lineCount;
    Line* lines;
    byte data[0x78];
    Instruction instructions[1];
};
struct Native
{
    byte data[0x80];
    Object name;
};
struct Frame
{
    Instruction* ip;
    void* reserved;
    Object closure;
    Object function;
    byte state[24];
};
struct VM
{
    byte reserved[0x48];
    Frame* frames;
};
struct StackInfos
{
    const char* name;
    const char* source;
    int line;
};
}

// @decomp va=0x1410832c0 symbol=StackInfos_1410832C0 status=cleaned name=sq_stackinfos subsys=squirrel_vm
extern "C" DECOMP_NOINLINE int StackInfos_1410832C0(VM* vm, int level, StackInfos* info, int depth)
{
    memset(info, 0, sizeof(*info));
    Frame& frame = vm->frames[depth - level - 1];
    if (frame.function.type == 0x08002000)
    {
        auto proto = static_cast<Proto*>(frame.function.ptr);
        if (proto->name.type == 0x08000010)
            info->name = proto->name.String();
        if (proto->source.type == 0x08000010)
            info->source = proto->source.String();
        int offset = int(frame.ip - proto->instructions);
        int line = proto->lines[0].line;
        for (int i = 1; i < proto->lineCount; ++i)
        {
            if (proto->lines[i].op > offset)
                break;
            line = proto->lines[i].line;
        }
        info->line = line;
    }
    else
    {
        info->source = "NATIVE";
        info->name = "unknown";
        auto closure = static_cast<Native*>(frame.closure.ptr);
        if (closure->name.type == 0x08000010)
            info->name = closure->name.String();
        info->line = -1;
    }
    return 0;
}
