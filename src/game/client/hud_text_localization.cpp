#include "tier0/pointer_bits.h"

namespace
{
struct Message
{
    byte pad[56];
    const char* text;
};
struct Engine
{
    struct Methods
    {
        void* slots[26];
        Message* (*TextMessageGet)(Engine*, const char*);
    }* methods;
};
struct Localize
{
    struct Methods
    {
        void* slots[11];
        const wchar_t* (*Find)(Localize*, const char*);
        void* reserved[2];
        int (*ConvertUnicodeToANSI)(Localize*, const wchar_t*, char*, size_t);
    }* methods;
};
extern "C" Engine* g_Engine_14D415040;
extern "C" Localize* g_Localize_14D40B388;
extern "C" char g_Token_16A2CC7C0[];
}

// @decomp va=0x140747660 symbol=LocaliseTextString_140747660 status=cleaned name=CHudTextMessage::LocaliseTextString subsys=client_entities
extern "C" DECOMP_NOINLINE char* LocaliseTextString_140747660(void*, const char* input, char* buffer, int size)
{
    char* out = buffer;
    for (; *input && size > 0; --size)
    {
        _ReadWriteBarrier();
        const char* next = input + 1;
        if (*input == '#')
        {
            const char* start = PointerOps::ThroughSimd(input);
            char* token = g_Token_16A2CC7C0;
            input = next;
            while (*input >= 'A' && *input <= 'z')
                *token++ = *input++;
            *token = 0;

            Message* msg = g_Engine_14D415040->methods->TextMessageGet(g_Engine_14D415040, g_Token_16A2CC7C0);
            if (!msg || !msg->text)
            {
                input = start;
                *out++ = *input++;
                continue;
            }
            if (*msg->text == '#')
            {
                const wchar_t* localized = g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, msg->text);
                if (localized)
                {
                    g_Localize_14D40B388->methods->ConvertUnicodeToANSI(g_Localize_14D40B388, localized, out, size);
                    continue;
                }
            }
            const char* text = msg->text;
            while (*text)
                *out++ = *text++;
        }
        else
        {
            *out++ = *input;
            input = next;
        }
        *out = 0;
    }
    buffer[size - 1] = 0;
    return buffer;
}
