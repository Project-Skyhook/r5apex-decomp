// @decomp-remove-flags /EHs-c- /D_HAS_EXCEPTIONS=0 /D_ITERATOR_DEBUG_LEVEL=0
// @decomp-flags /EHsc /GS /sdl /fp:precise /D_ITERATOR_DEBUG_LEVEL=0
// Miles std::list erase helper (audio_and_miles).
#include "tier0/platform.h"
#include <list>

namespace AgW5kMilesList
{
struct Item16 { u64 a; u64 b; };
struct Wrap
{
    void* _proxy;
    std::list<Item16> l;
    DECOMP_NOINLINE void EraseNode(std::list<Item16>::iterator it) { l.erase(it); }
};
extern "C" void KeepErase(Wrap* w, std::list<Item16>::iterator it) { w->EraseNode(it); }
} // namespace AgW5kMilesList

// @decomp va=0x141052ba0 size=41 symbol=?EraseNode@Wrap@AgW5kMilesList@@QEAAXV?$_List_iterator@V?$_List_val@U?$_List_simple_types@UItem16@AgW5kMilesList@@@std@@@std@@@std@@@Z status=cleaned name=sub_141052ba0 subsys=audio_and_miles
