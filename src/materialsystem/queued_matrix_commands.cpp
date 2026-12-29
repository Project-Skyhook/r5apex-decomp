// CMatQueuedRenderContext 4x4 matrix command enqueuers
#include "tier0/platform.h"
#include <intrin.h>

namespace QueuedMatrix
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
using namespace QueuedMatrix;

extern "C" void Playback_1403CB620(CommandBuffer*);

template<void (*Dispatch)()>
static FORCEINLINE void QueueMatrix(Context* context, int index, const Matrix<4>* input)
{
    Matrix<4> matrix = *input;
    void* immediate = context->immediate;
    using Slot = Command<4>;
    Slot* slot = Reserve<Slot>(Playback_1403CB620);
    u32 zero;
    _addcarry_u32(0, 0, 0, &zero);
    Clear_14119FFD0(slot, zero, zero + static_cast<u32>(sizeof(Slot)));

    slot->dispatch = Dispatch;
    slot->immediate = immediate;
    slot->index = index;
    *reinterpret_cast<Matrix<4>*>(slot->matrix) = matrix;
    Commit_1403DF1B0(sizeof(Slot));
}

extern "C" void Dispatch_1403CC538();
extern "C" void Dispatch_1403CC308();
extern "C" void Dispatch_1403CC368();

// @decomp va=0x1403b8080 symbol=QueueMatrix4x4_1403B8080 status=cleaned name=CMatQueuedRenderContext::vfunc_55 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void QueueMatrix4x4_1403B8080(Context* context, int index, const Matrix<4>* input)
{
    QueueMatrix<Dispatch_1403CC538>(context, index, input);
}

// @decomp va=0x1403b81f0 symbol=QueueMatrix4x4_1403B81F0 status=cleaned name=CMatQueuedRenderContext::vfunc_56 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void QueueMatrix4x4_1403B81F0(Context* context, int index, const Matrix<4>* input)
{
    QueueMatrix<Dispatch_1403CC308>(context, index, input);
}

// @decomp va=0x1403b8370 symbol=QueueMatrix4x4_1403B8370 status=cleaned name=CMatQueuedRenderContext::vfunc_60 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void QueueMatrix4x4_1403B8370(Context* context, int index, const Matrix<4>* input)
{
    QueueMatrix<Dispatch_1403CC368>(context, index, input);
}
