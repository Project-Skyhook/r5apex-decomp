// @decomp-ltcg
#include "tier0/platform.h"
#include "game/client/client_list_clear.h"
namespace
{
using ClientLists::Node_10_0C_rm;
using ClientLists::UtlList_rm;

using List = UtlList_rm<Node_10_0C_rm>;
struct ListPair
{
    byte reserved[0x18];
    List first;
    byte gap[0x30 - sizeof(List)];
    List second;
    byte pad[0x30 - sizeof(List)];
    int index;
};

static DECOMP_NOINLINE void UtlList_RemoveAll_14090D340(List* list)
{
    list->RemoveAll();
}
}

// @decomp va=0x14090b250 symbol=ResetListPair_14090B250 status=cleaned name=ResetListPair subsys=client_entities
extern "C" DECOMP_NOINLINE void ResetListPair_14090B250(ListPair* pair)
{
    pair->index = -1;
    UtlList_RemoveAll_14090D340(&pair->second);
    UtlList_RemoveAll_14090D340(&pair->first);
}
