// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>
namespace
{
struct Color { float r, g, b; };
struct Node
{
    char text[256];
    int kind;
    Color color;
    Node* next;
};
struct Allocator
{
    struct Methods
    {
        void* pad;
        void* (*Allocate)(Allocator*, u64);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* Init_140462930();
extern "C" void StrList_PushSlice(Node**, const char*, int, int);
extern "C" void PushButton_1409A2A70(Node**, const char*, int, int, void*);

}

// @decomp va=0x1409a2c30 symbol=ParseMixedText_1409A2C30 status=cleaned name=MixedFontMessage::ParseText subsys=hud_and_rui
extern "C" DECOMP_NOINLINE Node** ParseMixedText_1409A2C30(Node** head, const char* text, void* context, const char** args, int count)
{
    *head = nullptr;
    int length = int(strlen(text));
    if (length)
    {
        int end = length - 1;
        int arg = count - 1;
        int i = end;
        while (i >= 0)
        {
            int current = i;
            if (text[i] == ']')
            {
                StrList_PushSlice(head, text, i + 1, end);
                int last = --i;
                while (i >= 0 && text[i] != '[')
                    --i;
                if (i < 0)
                    return head;
                PushButton_1409A2A70(head, text, i + 1, last, context);
                end = i - 1;
                i = end;
            }
            else if (text[i] == '%')
            {
                int start = current;
                --i;
                if (text[start + 1] == 's' && unsigned(text[start + 2] - '0') <= 9)
                {
                    if (arg < 0)
                        return head;
                    const char* value = args[arg--];
                    auto n = strlen(value);
                    StrList_PushSlice(head, text, start + 3, end);
                    StrList_PushSlice(head, value, 0, int(n) - 1);
                    end = i;
                    continue;
                }
                else
                {
                    while (i >= 0 && text[i] != '%')
                        --i;
                    if (i < 0)
                        return head;
                    StrList_PushSlice(head, text, i, end);
                    end = i - 1;
                    i = end;
                }
            }
            else if (text[i] == '^')
            {
                int start = current + 1;
                float channels[4];
                channels[0] = 255.0f;
                channels[1] = 255.0f;
                channels[2] = 255.0f;
                for (int component = 0; component < 4; ++component)
                {
                    int high;
                    char highDigit = text[start];
                    if (highDigit >= '0' && highDigit <= '9')
                        high = highDigit - '0';
                    else if (highDigit >= 'A' && highDigit <= 'F')
                        high = highDigit - 'A' + 10;
                    else if (highDigit >= 'a' && highDigit <= 'f')
                        high = highDigit - 'a' + 10;
                    else
                        break;
                    channels[component] = float(high << 4);
                    ++start;
                    int low;
                    _ReadWriteBarrier();
                    char lowDigit = text[start];
                    if (lowDigit >= '0' && lowDigit <= '9')
                        low = lowDigit - '0';
                    else if (lowDigit >= 'A' && lowDigit <= 'F')
                        low = lowDigit - 'A' + 10;
                    else if (lowDigit >= 'a' && lowDigit <= 'f')
                        low = lowDigit - 'a' + 10;
                    else
                        break;
                    channels[component] += float(low);
                    ++start;
                }
                Color color{channels[0] / 255.0f, channels[1] / 255.0f, channels[2] / 255.0f};
                StrList_PushSlice(head, text, start, end);
                if (!g_Allocator_14D40B538)
                    g_Allocator_14D40B538 = Init_140462930();
                auto* node = static_cast<Node*>(g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, sizeof(Node)));
                node->next = *head;
                *head = node;
                node->color = color;
                node->kind = 2;
                strncpy(node->text, "`", 2);
                node->text[1] = 0;
                end = --i;
            }
            else
                --i;
        }
        if (end >= 0)
            StrList_PushSlice(head, text, 0, end);
        return head;
    }
    return head;
}
