#include "tier1/utlindexedlist.h"

namespace
{
struct ClientListNode
{
    byte data[0x10];
    u16 prev;
    u16 next;
};
static_assert(sizeof(ClientListNode) == 20, "Client list node size");
}

// @decomp va=0x1406b66e0 symbol=ClientListUnlink_1406B66E0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientListUnlink_1406B66E0(CUtlIndexedList<ClientListNode>* list, u16 index)
{
    list->UnlinkIndex(index);
}
