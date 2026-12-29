// Source Engine filesystem/materialsystem: CMatQueuedRenderContext matrix3x4 queue commands.
#include "tier0/platform.h"
#include <intrin.h>

namespace QueuedTransform
{
struct Context
{
    u8 reserved[0x100];
    void* immediate;
};

struct CommandBuffer
{
    void* reserved;
    u8* data;
    u32 writeOffset;
};

using Playback = void (*)(CommandBuffer*);
extern "C" CommandBuffer* Reserve_1403DE660(Playback, u32 bytes, u32 alignmentMask);
extern "C" void Commit_1403DF1B0(u32 bytes);

template<class Command>
static FORCEINLINE Command* Reserve(Playback playback)
{
    u32 size;
    _addcarry_u32(0, sizeof(Command), 0, &size);
    CommandBuffer* buffer = Reserve_1403DE660(playback, size, size - (sizeof(Command) - alignof(Command) + 1));
    u64 address;
    _addcarry_u64(0, buffer->writeOffset, reinterpret_cast<u64>(buffer->data), &address);
    return reinterpret_cast<Command*>(address);
}

extern "C" void* Clear_14119FFD0(void*, int, size_t);

template<int Rows>
struct Matrix { __m128 rows[Rows]; };

template<int Rows>
struct Command
{
    void (*dispatch)();
    void* immediate;
    int index;
    alignas(16) u8 matrix[sizeof(Matrix<Rows>)];
};
}
using namespace QueuedTransform;

extern "C" void Playback_1403CB670(CommandBuffer*);

template<void (*Dispatch)()>
static FORCEINLINE void QueueMatrix(Context* context, int index, const Matrix<3>* input)
{
    Matrix<3> matrix = *input;
    void* immediate = context->immediate;
    using Slot = Command<3>;
    Slot* slot = Reserve<Slot>(Playback_1403CB670);
    u32 zero;
    _addcarry_u32(0, 0, 0, &zero);
    Clear_14119FFD0(slot, zero, zero + static_cast<u32>(sizeof(Slot)));

    slot->dispatch = Dispatch;
    slot->immediate = immediate;
    u32 commandIndex;
    _addcarry_u32(0, index, 0, &commandIndex);
    slot->index = commandIndex;
    *reinterpret_cast<Matrix<3>*>(slot->matrix) = matrix;
    Commit_1403DF1B0(sizeof(Slot));
}

extern "C" void Dispatch_1403CC2D8();

// @decomp va=0x1403b8140 symbol=QueueMatrix3x4_1403B8140 status=cleaned name=CMatQueuedRenderContext::QueueMatrix3x4_54 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void QueueMatrix3x4_1403B8140(Context* context, int index, const Matrix<3>* input)
{
    QueueMatrix<Dispatch_1403CC2D8>(context, index, input);
}
extern "C" void Dispatch_1403CC580();

// @decomp va=0x1403b8430 symbol=QueueMatrix3x4_1403B8430 status=cleaned name=CMatQueuedRenderContext::QueueMatrix3x4_59 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void QueueMatrix3x4_1403B8430(Context* context, int index, const Matrix<3>* input)
{
    QueueMatrix<Dispatch_1403CC580>(context, index, input);
}
