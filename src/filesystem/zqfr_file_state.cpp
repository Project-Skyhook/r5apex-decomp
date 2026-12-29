// Filesystem: accessors and flag updates for file state handles and buffers.
#include "tier0/platform.h"

// @decomp va=0x1403ae030 symbol=FileState_Remaining status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int FileState_Remaining(const volatile int* state)
{
    int used = state[11];
    return state[10] - used;
}

// @decomp va=0x14039ca30 symbol=FileState_FirstBuffer status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE u8* FileState_FirstBuffer(u8* state, int* size)
{
    *size = *reinterpret_cast<int*>(state + 0xf8 + 0x94ULL * state[0x17f2]);
    return state + 0x78 + 0x94ULL * state[0x17f2];
}

// @decomp va=0x14039ca60 symbol=FileState_SecondBuffer status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE u8* FileState_SecondBuffer(u8* state, int* size)
{
    *size = *reinterpret_cast<int*>(state + 0x220 + 0x94ULL * state[0x17f2]);
    return state + 0x1a0 + 0x94ULL * state[0x17f2];
}

// @decomp va=0x14039ceb0 symbol=FileState_PushEvent status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int FileState_PushEvent(u8* state)
{
    if (state[0x17e4] < 32)
    {
        reinterpret_cast<int*>(state + 0x1734)[state[0x17e4]] = 211;
        ++state[0x17e4];
    }
    return 0;
}

// @decomp va=0x1403997c0 symbol=FileState_RefreshHandle status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void FileState_RefreshHandle(void** state)
{
    using Query = void*(*)(void*);
    state[3] = static_cast<Query*>(state[4])[1](state[2]);
}

// @decomp va=0x1403b6370 symbol=FileState_UpdateFlags status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void FileState_UpdateFlags(u8* state)
{
    using Query = bool(*)(u8*);
    auto& table = *reinterpret_cast<Query**>(state);
    auto& flags = *reinterpret_cast<unsigned*>(state + 0x38);
    if (table[139](state))
        flags &= ~1u;
    if (table[140](state))
        flags &= ~2u;
}
