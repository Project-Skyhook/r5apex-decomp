// Source Engine vgui: ClearPanelListSlots implementation.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
template<class T>
struct LinkedSlots
{
    T* entries;
    intp capacity;
    intp growSize;
    int head;
    int tail;
    int free;
    int count;
    int used;
    int lastUsed;

    __forceinline void Clear()
    {
        if (lastUsed != -1)
        {
            int index = head;
            while (index != -1)
            {
                T& entry = entries[index];
                const int next = entry.next;
                _ReadWriteBarrier();
                entry.previous = index;
                entry.next = next == -1 ? free : next;
                index = next;
            }
            if (head != -1)
                free = head;
            head = tail = -1;
            count = 0;
        }
    }
};

struct ListNode
{
    void* control;
    void* label;
    int previous;
    int next;
};

}

// @decomp va=0x1404d76b0 symbol=ClearPanelListSlots_1404D76B0 status=cleaned name=ClearPanelListSlots subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ClearPanelListSlots_1404D76B0(LinkedSlots<ListNode>* slots)
{
    slots->Clear();
}
