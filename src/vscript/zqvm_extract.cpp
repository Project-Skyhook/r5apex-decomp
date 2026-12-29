// @decomp-flags /EHsc /GS /sdl
#include "tier0/platform.h"
#include <map>

struct OriginOrder { bool operator()(u64 a, u64 b) const { return a < b; } };
using OriginMap = std::map<u64, u64, OriginOrder>;

// @decomp va=0x1410b1350 symbol=?_Extract@?$_Tree@V?$_Tmap_traits@_K_KUOriginOrder@@V?$allocator@U?$pair@$$CB_K_K@std@@@std@@$0A@@std@@@std@@QEAAPEAU?$_Tree_node@U?$pair@$$CB_K_K@std@@PEAX@2@V?$_Tree_const_iterator@V?$_Tree_val@U?$_Tree_simple_types@U?$pair@$$CB_K_K@std@@@std@@@std@@@2@@Z status=cleaned name=std::_Tree::_Extract subsys=squirrel_vm
OriginMap::iterator OriginErase(OriginMap* map, OriginMap::const_iterator pos)
{
    return map->erase(pos);
}


