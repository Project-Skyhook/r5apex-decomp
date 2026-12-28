#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>

namespace QueuedRender
{
static FORCEINLINE u64 CaptureOffset(u64 address)
{
    u64 value;
    _addcarry_u64(0, address, 0, &value);
    return value;
}

struct CommandBuffer;

// Playback reads the cursor immediately after the producer write offset.
struct ReadView
{
    void* reserved;
    u8* data;
    u32 writeOffset;
    u32 readOffset;

    // Use the low 64 bits of the unsigned address sum.
    FORCEINLINE u64 Current() const
    {
        u64 address;
        _addcarry_u64(0, readOffset, reinterpret_cast<u64>(data), &address);
        return address;
    }
};
}

using namespace QueuedRender;

namespace
{
struct Block24 { u8 data[24]; };
struct Block28 { u8 data[28]; };
struct alignas(16) AlignedBlock { u8 data[16]; };
struct Block40 { u8 data[40]; };
}

// @decomp va=0x1403cb480 symbol=Play_1403CB480 status=cleaned name=sub_1403cb480 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CB480(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, u32, void*, bool, u32);
        void* arg1;
        u32 arg2;
        void* arg3;
        bool arg4;
        u32 arg5;
    };
    static_assert(sizeof(Command) == 0x28, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4, cmd->arg5);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403cb4c0 symbol=Play_1403CB4C0 status=cleaned name=sub_1403cb4c0 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CB4C0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, void*, void*, void*, u32);
        void* arg1;
        void* arg2;
        void* arg3;
        u8 arg4[16];
        u32 arg5;
    };
    static_assert(sizeof(Command) == 0x38, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4, cmd->arg5);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403cb500 symbol=Play_1403CB500 status=cleaned name=sub_1403cb500 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CB500(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, bool);
        void* arg1;
        bool arg2;
    };
    static_assert(sizeof(Command) == 0x18, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403cb530 symbol=Play_1403CB530 status=cleaned name=sub_1403cb530 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CB530(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, void*, u16);
        void* arg1;
        void* arg2;
        u16 arg3;
    };
    static_assert(sizeof(Command) == 0x20, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403cb560 symbol=Play_1403CB560 status=cleaned name=sub_1403cb560 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CB560(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, float, float);
        void* arg1;
        float arg2;
        float arg3;
    };
    static_assert(sizeof(Command) == 0x18, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403cb590 symbol=Play_1403CB590 status=cleaned name=sub_1403cb590 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CB590(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, bool, bool, bool);
        void* arg1;
        bool arg2;
        bool arg3;
        bool arg4;
    };
    static_assert(sizeof(Command) == 0x18, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403cb5c0 symbol=Play_1403CB5C0 status=cleaned name=sub_1403cb5c0 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CB5C0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, u16, void*, AlignedBlock);
        void* arg1;
        u16 arg2;
        alignas(4) u8 arg3[76];
        AlignedBlock arg4;
    };
    static_assert(sizeof(Command) == 0x70, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    u64 address = reader->Current();
    u64 padding = CaptureOffset(-address & (alignof(Command) - 1));
    u64 base;
    _addcarry_u64(0, address, 0, &base);
    auto* cmd = reinterpret_cast<Command*>(base + padding);
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4);
    reader->readOffset += static_cast<u32>(padding + sizeof(Command));
}

// @decomp va=0x1403cb620 symbol=Play_1403CB620 status=cleaned name=sub_1403cb620 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CB620(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, u32, void*);
        void* arg1;
        u32 arg2;
        alignas(16) u8 arg3[64];
    };
    static_assert(sizeof(Command) == 0x60, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    u64 address = reader->Current();
    u64 padding = CaptureOffset(-address & (alignof(Command) - 1));
    u64 base;
    _addcarry_u64(0, address, 0, &base);
    auto* cmd = reinterpret_cast<Command*>(base + padding);
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3);
    reader->readOffset += static_cast<u32>(padding + sizeof(Command));
}

// @decomp va=0x1403cb670 symbol=Play_1403CB670 status=cleaned name=sub_1403cb670 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CB670(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, u32, void*);
        void* arg1;
        u32 arg2;
        alignas(16) u8 arg3[48];
    };
    static_assert(sizeof(Command) == 0x50, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    u64 address = reader->Current();
    u64 padding = CaptureOffset(-address & (alignof(Command) - 1));
    u64 base;
    _addcarry_u64(0, address, 0, &base);
    auto* cmd = reinterpret_cast<Command*>(base + padding);
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3);
    reader->readOffset += static_cast<u32>(padding + sizeof(Command));
}

// @decomp va=0x1403cb6c0 symbol=Play_1403CB6C0 status=cleaned name=sub_1403cb6c0 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CB6C0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, bool, bool, bool, bool);
        void* arg1;
        bool arg2;
        bool arg3;
        bool arg4;
        bool arg5;
    };
    static_assert(sizeof(Command) == 0x18, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4, cmd->arg5);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403cb700 symbol=Play_1403CB700 status=cleaned name=sub_1403cb700 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CB700(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, float, float, float, float);
        void* arg1;
        float arg2;
        float arg3;
        float arg4;
        float arg5;
    };
    static_assert(sizeof(Command) == 0x20, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4, cmd->arg5);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403cb740 symbol=Play_1403CB740 status=cleaned name=sub_1403cb740 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CB740(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, bool, bool);
        void* arg1;
        bool arg2;
        bool arg3;
    };
    static_assert(sizeof(Command) == 0x18, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403cb770 symbol=Play_1403CB770 status=cleaned name=sub_1403cb770 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CB770(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, void*, u32, void*, void*);
        void* arg1;
        void* arg2;
        u32 arg3;
        void* arg4;
        void* arg5;
    };
    static_assert(sizeof(Command) == 0x30, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4, cmd->arg5);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403cb7b0 symbol=Play_1403CB7B0 status=cleaned name=sub_1403cb7b0 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CB7B0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, void*);
        void* arg1;
        u8 arg2[32];
    };
    static_assert(sizeof(Command) == 0x30, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403cb7e0 symbol=Play_1403CB7E0 status=cleaned name=sub_1403cb7e0 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CB7E0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, u32, u32, u32, u32);
        void* arg1;
        u32 arg2;
        u32 arg3;
        u32 arg4;
        u32 arg5;
    };
    static_assert(sizeof(Command) == 0x20, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4, cmd->arg5);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403cb820 symbol=Play_1403CB820 status=cleaned name=sub_1403cb820 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CB820(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, u32, void*, u32, void*, u32);
        void* arg1;
        u32 arg2;
        void* arg3;
        u32 arg4;
        void* arg5;
        u32 arg6;
    };
    static_assert(sizeof(Command) == 0x38, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4, cmd->arg5, cmd->arg6);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403cb860 symbol=Play_1403CB860 status=cleaned name=sub_1403cb860 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CB860(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, void*);
        void* arg1;
        u8 arg2[296];
    };
    static_assert(sizeof(Command) == 0x138, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403cb890 symbol=Play_1403CB890 status=cleaned name=sub_1403cb890 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CB890(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, void*, void*, void*, float);
        int adjustment;
        u8* object;
        u8 arg2[12];
        u8 arg3[12];
        u8 arg4[12];
        float arg5;
    };
    static_assert(sizeof(Command) == 0x40, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->object + cmd->adjustment, cmd->arg2, cmd->arg3, cmd->arg4, cmd->arg5);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403cb8d0 symbol=Play_1403CB8D0 status=cleaned name=sub_1403cb8d0 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CB8D0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, u32, float);
        void* arg1;
        u32 arg2;
        float arg3;
    };
    static_assert(sizeof(Command) == 0x18, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403cb900 symbol=Play_1403CB900 status=cleaned name=sub_1403cb900 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CB900(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, float, float, float, float, float);
        void* arg1;
        float arg2;
        float arg3;
        float arg4;
        float arg5;
        float arg6;
    };
    static_assert(sizeof(Command) == 0x28, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4, cmd->arg5, cmd->arg6);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403cb950 symbol=Play_1403CB950 status=cleaned name=__RT_MT_IssueQueuedCall_Member<CStudioRender * __ptr64,void,void (__cdecl CStudioRender::*)(int,bool) __ptr64,int,bool> subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CB950(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, u32, bool);
        void* arg1;
        u32 arg2;
        bool arg3;
    };
    static_assert(sizeof(Command) == 0x18, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403cb980 symbol=Play_1403CB980 status=cleaned name=sub_1403cb980 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CB980(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, u32, u32, u32);
        void* arg1;
        u32 arg2;
        u32 arg3;
        u32 arg4;
    };
    static_assert(sizeof(Command) == 0x20, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403cb9b0 symbol=Play_1403CB9B0 status=cleaned name=sub_1403cb9b0 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CB9B0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*);
        int adjustment;
        u8* object;
    };
    static_assert(sizeof(Command) == 0x18, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->object + cmd->adjustment);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403cb9e0 symbol=Play_1403CB9E0 status=cleaned name=sub_1403cb9e0 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CB9E0(CommandBuffer* buffer)
{
    struct Command
    {
        bool (*execute)(void*);
        bool* result;
        void* arg1;
    };
    static_assert(sizeof(Command) == 0x18, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    auto value = cmd->execute(cmd->arg1);
    auto* output = cmd->result;
    reader->readOffset += sizeof(Command);
    *output = value;
}

// @decomp va=0x1403cba10 symbol=Play_1403CBA10 status=cleaned name=sub_1403cba10 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CBA10(CommandBuffer* buffer)
{
    struct Command
    {
        u32 (*execute)(void*, u32, void*);
        u32* result;
        void* arg1;
        u32 arg2;
        void* arg3;
    };
    static_assert(sizeof(Command) == 0x28, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    auto value = cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3);
    auto* output = cmd->result;
    reader->readOffset += sizeof(Command);
    *output = value;
}

// @decomp va=0x1403cba50 symbol=Play_1403CBA50 status=cleaned name=sub_1403cba50 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CBA50(CommandBuffer* buffer)
{
    struct Command
    {
        bool (*execute)(void*);
        bool* result;
        u8 arg1[64];
    };
    static_assert(sizeof(Command) == 0x50, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    auto value = cmd->execute(cmd->arg1);
    auto* output = cmd->result;
    reader->readOffset += sizeof(Command);
    *output = value;
}

// @decomp va=0x1403cba80 symbol=Play_1403CBA80 status=cleaned name=__RT_MT_IssueQueuedCall_Global<void,void (__cdecl*)(bool,float,float),bool,float,float> subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CBA80(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(bool, float, float);
        bool arg1;
        float arg2;
        float arg3;
    };
    static_assert(sizeof(Command) == 0x18, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403cbab0 symbol=Play_1403CBAB0 status=cleaned name=sub_1403cbab0 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CBAB0(CommandBuffer* buffer)
{
    struct Command
    {
        u16 (*execute)(void*, u32, u32);
        u16* result;
        void* arg1;
        u32 arg2;
        u32 arg3;
    };
    static_assert(sizeof(Command) == 0x20, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    auto value = cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3);
    auto* output = cmd->result;
    reader->readOffset += sizeof(Command);
    *output = value;
}

// @decomp va=0x1403cbaf0 symbol=Play_1403CBAF0 status=cleaned name=__RT_MT_IssueQueuedCall_Global<void,void (__cdecl*)(float,float,float),float,float,float> subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CBAF0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(float, float, float);
        float arg1;
        float arg2;
        float arg3;
    };
    static_assert(sizeof(Command) == 0x18, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403cbb20 symbol=Play_1403CBB20 status=cleaned name=sub_1403cbb20 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CBB20(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(Vector, Vector, float, float);
        Vector arg1;
        Vector arg2;
        float arg3;
        float arg4;
    };
    static_assert(sizeof(Command) == 0x28, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403cfe70 symbol=Play_1403CFE70 status=cleaned name=sub_1403cfe70 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CFE70(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, void*);
        void* arg1;
        alignas(16) u8 arg2[80];
    };
    static_assert(sizeof(Command) == 0x60, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    u64 address = reader->Current();
    u64 padding = CaptureOffset(-address & (alignof(Command) - 1));
    u64 base;
    _addcarry_u64(0, address, 0, &base);
    auto* cmd = reinterpret_cast<Command*>(base + padding);
    cmd->execute(cmd->arg1, cmd->arg2);
    reader->readOffset += static_cast<u32>(padding + sizeof(Command));
}

// @decomp va=0x1403cfeb0 symbol=Play_1403CFEB0 status=cleaned name=sub_1403cfeb0 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CFEB0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, void*, u32);
        int adjustment;
        u8* object;
        u8 arg2[24];
        u32 arg3;
    };
    static_assert(sizeof(Command) == 0x38, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->object + cmd->adjustment, cmd->arg2, cmd->arg3);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403cfee0 symbol=Play_1403CFEE0 status=cleaned name=sub_1403cfee0 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CFEE0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, void*);
        int adjustment;
        u8* object;
        u8 arg2[16];
    };
    static_assert(sizeof(Command) == 0x28, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->object + cmd->adjustment, cmd->arg2);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403cff10 symbol=Play_1403CFF10 status=cleaned name=sub_1403cff10 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CFF10(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, Block24, Vector);
        int adjustment;
        u8* object;
        Block24 arg2;
        Vector arg3;
    };
    static_assert(sizeof(Command) == 0x40, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->object + cmd->adjustment, cmd->arg2, cmd->arg3);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403cff70 symbol=Play_1403CFF70 status=cleaned name=sub_1403cff70 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CFF70(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, Block24, Vector, void*, u32);
        int adjustment;
        u8* object;
        Block24 arg2;
        Vector arg3;
        void* arg4;
        u32 arg5;
    };
    static_assert(sizeof(Command) == 0x50, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->object + cmd->adjustment, cmd->arg2, cmd->arg3, cmd->arg4, cmd->arg5);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403cffe0 symbol=Play_1403CFFE0 status=cleaned name=sub_1403cffe0 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403CFFE0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, Block24, void*, u32, u32, void*, u32);
        int adjustment;
        u8* object;
        Block24 arg2;
        void* arg3;
        u32 arg4;
        u32 arg5;
        void* arg6;
        u32 arg7;
    };
    static_assert(sizeof(Command) == 0x50, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->object + cmd->adjustment, cmd->arg2, cmd->arg3, cmd->arg4, cmd->arg5, cmd->arg6, cmd->arg7);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403d0050 symbol=Play_1403D0050 status=cleaned name=sub_1403d0050 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403D0050(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, void*, u32, Vector, void*);
        int adjustment;
        u8* object;
        void* arg2;
        u32 arg3;
        Vector arg4;
        void* arg5;
    };
    static_assert(sizeof(Command) == 0x38, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->object + cmd->adjustment, cmd->arg2, cmd->arg3, cmd->arg4, cmd->arg5);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403d00a0 symbol=Play_1403D00A0 status=cleaned name=sub_1403d00a0 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403D00A0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, Block24, Vector, void*, void*, u32);
        int adjustment;
        u8* object;
        Block24 arg2;
        Vector arg3;
        void* arg4;
        void* arg5;
        u32 arg6;
    };
    static_assert(sizeof(Command) == 0x58, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->object + cmd->adjustment, cmd->arg2, cmd->arg3, cmd->arg4, cmd->arg5, cmd->arg6);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403d0110 symbol=Play_1403D0110 status=cleaned name=sub_1403d0110 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403D0110(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, void*, u32, Vector);
        int adjustment;
        u8* object;
        void* arg2;
        u32 arg3;
        Vector arg4;
    };
    static_assert(sizeof(Command) == 0x30, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->object + cmd->adjustment, cmd->arg2, cmd->arg3, cmd->arg4);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403d0160 symbol=Play_1403D0160 status=cleaned name=sub_1403d0160 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403D0160(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, Block24, void*);
        int adjustment;
        u8* object;
        Block24 arg2;
        void* arg3;
    };
    static_assert(sizeof(Command) == 0x38, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->object + cmd->adjustment, cmd->arg2, cmd->arg3);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403d01b0 symbol=Play_1403D01B0 status=cleaned name=sub_1403d01b0 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403D01B0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, Block24, void*, u32, bool);
        int adjustment;
        u8* object;
        Block24 arg2;
        void* arg3;
        u32 arg4;
        bool arg5;
    };
    static_assert(sizeof(Command) == 0x40, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->object + cmd->adjustment, cmd->arg2, cmd->arg3, cmd->arg4, cmd->arg5);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403d0210 symbol=Play_1403D0210 status=cleaned name=sub_1403d0210 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403D0210(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, Block40);
        int adjustment;
        u8* object;
        Block40 arg2;
    };
    static_assert(sizeof(Command) == 0x40, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->object + cmd->adjustment, cmd->arg2);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403d0260 symbol=Play_1403D0260 status=cleaned name=sub_1403d0260 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403D0260(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, u32, u32, u32, bool, void*);
        int adjustment;
        u8* object;
        u32 arg2;
        u32 arg3;
        u32 arg4;
        bool arg5;
        void* arg6;
    };
    static_assert(sizeof(Command) == 0x30, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->object + cmd->adjustment, cmd->arg2, cmd->arg3, cmd->arg4, cmd->arg5, cmd->arg6);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403d02b0 symbol=Play_1403D02B0 status=cleaned name=sub_1403d02b0 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403D02B0(CommandBuffer* buffer)
{
    struct Command
    {
        bool (*execute)(u32, u32, u32, void*, void*, u32, void*);
        bool* result;
        u32 arg1;
        u32 arg2;
        u32 arg3;
        void* arg4;
        void* arg5;
        u32 arg6;
        void* arg7;
    };
    static_assert(sizeof(Command) == 0x40, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    auto value = cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4, cmd->arg5, cmd->arg6, cmd->arg7);
    auto* output = cmd->result;
    reader->readOffset += sizeof(Command);
    *output = value;
}

// @decomp va=0x1403d0310 symbol=Play_1403D0310 status=cleaned name=sub_1403d0310 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403D0310(CommandBuffer* buffer)
{
    struct Command
    {
        bool (*execute)(u32, void*, u32, void*);
        bool* result;
        u32 arg1;
        void* arg2;
        u32 arg3;
        void* arg4;
    };
    static_assert(sizeof(Command) == 0x30, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    auto value = cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4);
    auto* output = cmd->result;
    reader->readOffset += sizeof(Command);
    *output = value;
}

// @decomp va=0x1403d0350 symbol=Play_1403D0350 status=cleaned name=sub_1403d0350 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403D0350(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, void*, u32, u32, u32, u32, bool, float, float, float, float,
                        u32, u32, void*, u32, u32, float);
        void* arg1;
        void* arg2;
        u32 arg3;
        u32 arg4;
        u32 arg5;
        u32 arg6;
        bool arg7;
        float arg8;
        float arg9;
        float arg10;
        float arg11;
        u32 arg12;
        u32 arg13;
        void* arg14;
        u32 arg15;
        u32 arg16;
        float arg17;
    };
    static_assert(sizeof(Command) == 0x60, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4, cmd->arg5, cmd->arg6, cmd->arg7, cmd->arg8,
                 cmd->arg9, cmd->arg10, cmd->arg11, cmd->arg12, cmd->arg13, cmd->arg14, cmd->arg15, cmd->arg16, cmd->arg17);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403d0410 symbol=Play_1403D0410 status=cleaned name=sub_1403d0410 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403D0410(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, void*, void*, u16, bool);
        void* arg1;
        void* arg2;
        void* arg3;
        u16 arg4;
        bool arg5;
    };
    static_assert(sizeof(Command) == 0x28, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4, cmd->arg5);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403d0450 symbol=Play_1403D0450 status=cleaned name=sub_1403d0450 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403D0450(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, void*, void*, u32);
        void* arg1;
        void* arg2;
        void* arg3;
        u32 arg4;
    };
    static_assert(sizeof(Command) == 0x28, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403d0480 symbol=Play_1403D0480 status=cleaned name=sub_1403d0480 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403D0480(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, u32, void*);
        int adjustment;
        u8* object;
        u32 arg2;
        void* arg3;
    };
    static_assert(sizeof(Command) == 0x28, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->object + cmd->adjustment, cmd->arg2, cmd->arg3);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403d04b0 symbol=Play_1403D04B0 status=cleaned name=sub_1403d04b0 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403D04B0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(u32, u32, u32, u32, void*, u32, bool);
        u32 arg1;
        u32 arg2;
        u32 arg3;
        u32 arg4;
        void* arg5;
        u32 arg6;
        bool arg7;
    };
    static_assert(sizeof(Command) == 0x28, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4, cmd->arg5, cmd->arg6, cmd->arg7);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403d0500 symbol=Play_1403D0500 status=cleaned name=sub_1403d0500 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403D0500(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, void*, void*, u32, u32);
        void* arg1;
        void* arg2;
        void* arg3;
        u32 arg4;
        u32 arg5;
    };
    static_assert(sizeof(Command) == 0x28, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4, cmd->arg5);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403dacb0 symbol=Play_1403DACB0 status=cleaned name=sub_1403dacb0 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403DACB0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(u16, u32, u32, u32, u32, u32, u32, u32, u32, u32, void*);
        u16 arg1;
        u32 arg2;
        u32 arg3;
        u32 arg4;
        u32 arg5;
        u32 arg6;
        u32 arg7;
        u32 arg8;
        u32 arg9;
        u32 arg10;
        void* arg11;
    };
    static_assert(sizeof(Command) == 0x38, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4, cmd->arg5, cmd->arg6, cmd->arg7, cmd->arg8,
                 cmd->arg9, cmd->arg10, cmd->arg11);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403dad20 symbol=Play_1403DAD20 status=cleaned name=__RT_MT_IssueQueuedCall_Global<void,void (__cdecl*)(float,float,float,float),float,float,float,float> subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403DAD20(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(float, float, float, float);
        float arg1;
        float arg2;
        float arg3;
        float arg4;
    };
    static_assert(sizeof(Command) == 0x18, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403dad50 symbol=Play_1403DAD50 status=cleaned name=sub_1403dad50 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403DAD50(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(bool, bool, bool);
        bool arg1;
        bool arg2;
        bool arg3;
    };
    static_assert(sizeof(Command) == 0x10, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403dad80 symbol=Play_1403DAD80 status=cleaned name=sub_1403dad80 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403DAD80(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, void*, u32, u32, u32, u32);
        void* arg1;
        void* arg2;
        u32 arg3;
        u32 arg4;
        u16 arg5;
        u32 arg6;
    };
    static_assert(sizeof(Command) == 0x28, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4, cmd->arg5, cmd->arg6);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403e7060 symbol=Play_1403E7060 status=cleaned name=sub_1403e7060 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403E7060(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(u32, u16);
        u32 arg1;
        u16 arg2;
    };
    static_assert(sizeof(Command) == 0x10, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403e7090 symbol=Play_1403E7090 status=cleaned name=sub_1403e7090 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403E7090(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(u16, u16);
        u16 arg1;
        u16 arg2;
    };
    static_assert(sizeof(Command) == 0x10, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403eccb0 symbol=Play_1403ECCB0 status=cleaned name=sub_1403eccb0 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403ECCB0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(u32, u16, u16, u16, u16, float);
        u32 arg1;
        u16 arg2;
        u16 arg3;
        u16 arg4;
        u16 arg5;
        float arg6;
    };
    static_assert(sizeof(Command) == 0x18, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4, cmd->arg5, cmd->arg6);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403f10e0 symbol=Play_1403F10E0 status=cleaned name=sub_1403f10e0 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403F10E0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, void*, void*, float, void*, u32);
        alignas(16) u8 arg1[16];
        alignas(16) u8 arg2[16];
        alignas(16) u8 arg3[16];
        float arg4;
        void* arg5;
        u32 arg6;
    };
    static_assert(sizeof(Command) == 0x60, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    u64 address = reader->Current();
    u64 padding = CaptureOffset(-address & (alignof(Command) - 1));
    u64 base;
    _addcarry_u64(0, address, 0, &base);
    auto* cmd = reinterpret_cast<Command*>(base + padding);
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4, cmd->arg5, cmd->arg6);
    reader->readOffset += static_cast<u32>(padding + sizeof(Command));
}

// @decomp va=0x1403f58f0 symbol=Play_1403F58F0 status=cleaned name=__RT_MT_IssueQueuedCall_Global<void,void (__cdecl*)(unsigned int,unsigned int),unsigned int,unsigned int> subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403F58F0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(u32, u32);
        u32 arg1;
        u32 arg2;
    };
    static_assert(sizeof(Command) == 0x10, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403f8b40 symbol=Play_1403F8B40 status=cleaned name=sub_1403f8b40 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403F8B40(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, u32, u32, u32, u32, u32, u32, bool);
        void* arg1;
        u32 arg2;
        u32 arg3;
        u32 arg4;
        u32 arg5;
        u32 arg6;
        u32 arg7;
        bool arg8;
    };
    static_assert(sizeof(Command) == 0x30, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4, cmd->arg5, cmd->arg6, cmd->arg7, cmd->arg8);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403f8b90 symbol=Play_1403F8B90 status=cleaned name=sub_1403f8b90 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403F8B90(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, u32, void*, bool);
        void* arg1;
        u32 arg2;
        void* arg3;
        bool arg4;
    };
    static_assert(sizeof(Command) == 0x28, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403f9b60 symbol=Play_1403F9B60 status=cleaned name=sub_1403f9b60 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403F9B60(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*);
        u8 arg1[32];
    };
    static_assert(sizeof(Command) == 0x28, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403fee30 symbol=Play_1403FEE30 status=cleaned name=sub_1403fee30 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403FEE30(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, void*);
        u8 arg1[16];
        void* arg2;
    };
    static_assert(sizeof(Command) == 0x20, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403fee60 symbol=Play_1403FEE60 status=cleaned name=sub_1403fee60 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403FEE60(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*);
        u8 arg1[192];
    };
    static_assert(sizeof(Command) == 0xc8, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403ffaf0 symbol=Play_1403FFAF0 status=cleaned name=__RT_MT_IssueQueuedCall_Global<void,void (__cdecl*)(int,int,float,float),int,int,float,float> subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403FFAF0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(u32, u32, float, float);
        u32 arg1;
        u32 arg2;
        float arg3;
        float arg4;
    };
    static_assert(sizeof(Command) == 0x18, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403ffb20 symbol=Play_1403FFB20 status=cleaned name=__RT_MT_IssueQueuedCall_Global<void,void (__cdecl*)(int,int,int,int),int,int,int,int> subsys=rendering
extern "C" DECOMP_NOINLINE void Play_1403FFB20(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(u32, u32, u32, u32);
        u32 arg1;
        u32 arg2;
        u32 arg3;
        u32 arg4;
    };
    static_assert(sizeof(Command) == 0x18, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x140400b60 symbol=Play_140400B60 status=cleaned name=sub_140400b60 subsys=rendering
extern "C" DECOMP_NOINLINE void Play_140400B60(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(u32, u32, Block28);
        u32 arg1;
        u32 arg2;
        Block28 arg3;
    };
    static_assert(sizeof(Command) == 0x30, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3);
    reader->readOffset += sizeof(Command);
}
