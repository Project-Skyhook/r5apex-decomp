#include <cstddef>
#include <cstdint>

namespace lzham_init_pos
{
typedef unsigned char uint8;
typedef unsigned int uint;

extern "C" int sprintf_s_1402700D0(char* buf, size_t size, const char* fmt, ...);
extern "C" int printf_1401E0860(const char* fmt, ...);
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char* lpOutputString);
extern "C" __declspec(dllimport) int __stdcall IsDebuggerPresent();
extern "C" __declspec(dllimport) void __stdcall DebugBreak();

static inline void lzham_assert(const char* pExp, const char* pFile, unsigned line)
{
    char buf[512];
    sprintf_s_1402700D0(buf, sizeof(buf), "%s(%u): Assertion failed: \"%s\"\n", pFile, line, pExp);
    OutputDebugStringA(buf);
    printf_1401E0860("%s", buf);
    if (IsDebuggerPresent())
        DebugBreak();
}

#define LZHAM_VERIFY(_exp) (void)((!!(_exp)) || (lzham_assert(#_exp, "c:\\depot\\r5launch\\src\\utils\\lzham\\lzhamdecomp\\lzham_lzdecompbase.cpp", 43), 0))

struct CLZDecompBase
{
    enum
    {
        cLZXMaxPositionSlots = 128
    };

    uint m_dict_size_log2;
    uint m_dict_size;
    uint m_num_lzx_slots;
    uint m_lzx_position_base[cLZXMaxPositionSlots];
    uint m_lzx_position_extra_mask[cLZXMaxPositionSlots];
    uint8 m_lzx_position_extra_bits[cLZXMaxPositionSlots];

    __forceinline void init_position_slots(uint dict_size_log2);
};

static_assert(offsetof(CLZDecompBase, m_lzx_position_base) == 0x00C, "position_base");
static_assert(offsetof(CLZDecompBase, m_lzx_position_extra_mask) == 0x20C, "position_extra_mask");
static_assert(offsetof(CLZDecompBase, m_lzx_position_extra_bits) == 0x40C, "position_extra_bits");
static_assert(sizeof(CLZDecompBase) == 0x48C, "CLZDecompBase size");

__forceinline void CLZDecompBase::init_position_slots(uint dict_size_log2)
{
    m_dict_size_log2 = dict_size_log2;
    m_dict_size = 1U << dict_size_log2;

    int i, j;
    for (i = 0, j = 0; i < cLZXMaxPositionSlots; i += 2)
    {
        m_lzx_position_extra_bits[i] = (uint8)j;
        m_lzx_position_extra_bits[i + 1] = (uint8)j;

        if ((i != 0) && (j < 25))
            j++;
    }

    for (i = 0, j = 0; i < cLZXMaxPositionSlots; i++)
    {
        m_lzx_position_base[i] = j;
        m_lzx_position_extra_mask[i] = (1 << m_lzx_position_extra_bits[i]) - 1;
        j += (1 << m_lzx_position_extra_bits[i]);
    }

    m_num_lzx_slots = 0;

    const uint largest_dist = m_dict_size - 1;
    for (i = 0; i < cLZXMaxPositionSlots; i++)
    {
        if ((largest_dist >= m_lzx_position_base[i]) &&
            (largest_dist < (m_lzx_position_base[i] + (1 << m_lzx_position_extra_bits[i]))))
        {
            m_num_lzx_slots = i + 1;
            break;
        }
    }

    LZHAM_VERIFY(m_num_lzx_slots);
}
} // namespace lzham_init_pos

// @decomp va=0x140379fe0 symbol=CLZDecompBase_init_position_slots_140379FE0 status=cleaned name=CLZDecompBase_init_position_slots subsys=files_and_rpak
extern "C" __declspec(noinline) void CLZDecompBase_init_position_slots_140379FE0(lzham_init_pos::CLZDecompBase* self, unsigned int dict_size_log2)
{
    self->init_position_slots(dict_size_log2);
}
