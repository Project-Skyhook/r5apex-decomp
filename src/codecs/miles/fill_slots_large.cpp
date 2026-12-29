// Source Engine codecs/miles: Miles_FillSlots implementation.
struct Slot { __int64 bits; };
// @decomp va=0x1410526b0 symbol=Miles_FillSlots_1410526B0 status=cleaned name=Miles_FillSlots subsys=audio_and_miles
extern "C" __declspec(noinline) void Miles_FillSlots_1410526B0(Slot* first, Slot* last, Slot const& value)
{
    for (; first != last; ++first)
        *first = value;
}
