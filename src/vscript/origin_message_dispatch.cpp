// @decomp-flags /EHsc /fp:precise
// Origin callback dispatchers and string vector range destruction helpers.

#include "tier0/platform.h"

// Origin SDK LSX callback dispatchers


namespace Origin
{
    using CallbackFn = s32 (*)(void* ctx, void* data, u64 size, s32 err);

    template<u64 Off>
    struct CallbackDispatch
    {
        virtual void V00();
        virtual void V01();
        virtual void V02();
        virtual void V03();
        virtual void V04();
        virtual void V05();
        virtual void V06();
        virtual void V07();
        virtual s32 GetErrorCode(); // +0x40

        u8 _pad[Off - 8];
        CallbackFn m_fn;   // +Off
        void* m_ctx;       // +Off + 8
        u64 m_size;        // +Off + 0x10
        u8 m_data[8];      // +Off + 0x18

        DECOMP_NOINLINE s32 Dispatch()
        {
            if (m_fn)
                return GetErrorCode() == 0
                    ? m_fn(m_ctx, m_data, m_size, GetErrorCode())
                    : m_fn(m_ctx, nullptr, 0, GetErrorCode());
            return static_cast<s32>(0xA2000005u);
        }
    };
}

namespace Origin {

// @decomp va=0x1410aa450 symbol=?Dispatch@?$CallbackDispatch@$0CMA@@Origin@@QEAAHXZ status=cleaned name=CallbackDispatch_2C0 subsys=squirrel_vm
template s32 CallbackDispatch<0x2C0>::Dispatch();
// @decomp va=0x1410aa4c0 symbol=?Dispatch@?$CallbackDispatch@$0CLA@@Origin@@QEAAHXZ status=cleaned name=CallbackDispatch_2B0 subsys=squirrel_vm
template s32 CallbackDispatch<0x2B0>::Dispatch();
// @decomp va=0x1410aa530 symbol=?Dispatch@?$CallbackDispatch@$0CCA@@Origin@@QEAAHXZ status=cleaned name=CallbackDispatch_220 subsys=squirrel_vm
template s32 CallbackDispatch<0x220>::Dispatch();
// @decomp va=0x1410aa5a0 symbol=?Dispatch@?$CallbackDispatch@$0BOA@@Origin@@QEAAHXZ status=cleaned name=CallbackDispatch_1E0 subsys=squirrel_vm
template s32 CallbackDispatch<0x1E0>::Dispatch();
// @decomp va=0x1410aa610 symbol=?Dispatch@?$CallbackDispatch@$0BOI@@Origin@@QEAAHXZ status=cleaned name=CallbackDispatch_1E8 subsys=squirrel_vm
template s32 CallbackDispatch<0x1E8>::Dispatch();
// @decomp va=0x1410aa680 symbol=?Dispatch@?$CallbackDispatch@$0BNA@@Origin@@QEAAHXZ status=cleaned name=CallbackDispatch_1D0 subsys=squirrel_vm
template s32 CallbackDispatch<0x1D0>::Dispatch();
} // namespace Origin

// ---------------------------------------------------------------------------

// Origin SDK element range destroy helper


namespace OriginVec
{
    void Free(void* p);

    struct String
    {
        union
        {
            char* _ptr;
            char _buf[16];
        };
        u64 _size;
        u64 _cap;

        ~String() noexcept
        {
            if (_cap >= 16)
                Free(_ptr);
            _size = 0;
            _cap = 15;
            _buf[0] = '\0';
        }
    };

    struct SixStrRecord
    {
        String s0;
        String s1;
        String s2;
        String s3;
        String s4;
        String s5;
        u8 _tail[0x38];
    };
    static_assert(sizeof(SixStrRecord) == 0xF8, "SixStrRecord size");
}

namespace OriginVec {

// @decomp va=0x1410b3cb0 symbol=Origin_DestroySixStrRange status=cleaned name=Origin::DestroySixStrRange subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_DestroySixStrRange(SixStrRecord* first, SixStrRecord* last)
{
    for (; first != last; ++first)
        first->~SixStrRecord();
}
} // namespace OriginVec