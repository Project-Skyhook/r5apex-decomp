// Server remove server index.
#include <string.h>

namespace ServerIndices
{
struct List { int* data; char pad[16]; int count; };
extern List g_Indices_165C55A70;
}
using namespace ServerIndices;

// @decomp va=0x140d856f0 symbol=RemoveServerIndex status=cleaned name=RemoveServerIndex subsys=server_and_world
extern "C" void RemoveServerIndex(void*, int index)
{
    List& list = g_Indices_165C55A70;
    long long move = list.count - index - 1;
    if (move > 0)
        memmove(&list.data[index], &list.data[index + 1], move * sizeof(int));
    --list.count;
}
