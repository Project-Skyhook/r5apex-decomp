// Engine slot pool free-list helper.
typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;
typedef long long s64;

extern "C" {
    extern u8 __ImageBase[];
    extern u16 g_freeCount_14b37c970; // 0x14b37c970

// @decomp va=0x1402428f0 size=120 status=cleaned symbol=sub_1402428f0
void __fastcall sub_1402428f0(s32 idx) {
    u16 cur = *reinterpret_cast<u16*>(__ImageBase + static_cast<s64>(idx) * 0x28 + 0x20676f00);
    if (cur != 0x135) {
        u16 last = g_freeCount_14b37c970 - 1;
        g_freeCount_14b37c970 = last;
        s32 swapIdx = *reinterpret_cast<s32*>(__ImageBase + last * 4 + 0x0b37ca70);
        *reinterpret_cast<s32*>(__ImageBase + cur * 4 + 0x0b37ca70) = swapIdx;
        *reinterpret_cast<u16*>(__ImageBase + static_cast<s64>(swapIdx) * 0x28 + 0x20676f00) = cur;
        *reinterpret_cast<u16*>(__ImageBase + static_cast<s64>(idx) * 0x28 + 0x20676f00) = 0x135;
        *reinterpret_cast<u8*>(__ImageBase + static_cast<s64>(idx) * 0x28 + 0x20676f03) = 0;
    }
}

} // extern "C"
