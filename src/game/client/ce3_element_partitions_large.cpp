// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <algorithm>

extern "C" __declspec(selectany) int _fltused = 0x9875;

namespace ClientElementPartitions {
struct ElementA {
    int type;
    float distance;
    byte reserved[6];
    byte priority;
    byte pad15;
};
struct ElementB {
    int type;
    float distance;
    byte reserved[7];
    bool preferred;
};
struct LessA {
    bool operator()(const ElementA& first, const ElementA& second) const
    {
        if (first.type != 6 && second.type != 6) {
            if (first.priority != second.priority)
                return first.priority < second.priority;
            return second.distance < first.distance;
        }
        return second.type == 6;
    }
};
struct LessB {
    bool operator()(const ElementB& first, const ElementB& second) const
    {
        if (first.type != second.type)
            return first.type < second.type;
        if (first.preferred != second.preferred)
            return first.preferred;
        return second.distance < first.distance;
    }
};

// @decomp va=0x1406b8130 symbol=??$_Partition_by_median_guess_unchecked@PEAUElementA@ClientElementPartitions@@ULessA@2@@std@@YA?AU?$pair@PEAUElementA@ClientElementPartitions@@PEAU12@@0@PEAUElementA@ClientElementPartitions@@0ULessA@3@@Z status=matched name=sub_1406b8130 subsys=client_entities
auto g_KeepElementAPartition = &std::_Partition_by_median_guess_unchecked<ElementA*, LessA>;

// @decomp va=0x1406b86c0 symbol=??$_Partition_by_median_guess_unchecked@PEAUElementB@ClientElementPartitions@@ULessB@2@@std@@YA?AU?$pair@PEAUElementB@ClientElementPartitions@@PEAU12@@0@PEAUElementB@ClientElementPartitions@@0ULessB@3@@Z status=matched name=sub_1406b86c0 subsys=client_entities
auto g_KeepElementBPartition = &std::_Partition_by_median_guess_unchecked<ElementB*, LessB>;

// @decomp va=0x1406b3990 symbol=??$_Sort_unchecked@PEAUElementA@ClientElementPartitions@@ULessA@2@@std@@YAXPEAUElementA@ClientElementPartitions@@0_JULessA@2@@Z status=matched name=sub_1406b3990 subsys=client_entities
auto g_KeepElementASort = &std::_Sort_unchecked<ElementA*, LessA>;

// @decomp va=0x1406b3bf0 symbol=??$_Sort_unchecked@PEAUElementB@ClientElementPartitions@@ULessB@2@@std@@YAXPEAUElementB@ClientElementPartitions@@0_JULessB@2@@Z status=matched name=sub_1406b3bf0 subsys=client_entities
auto g_KeepElementBSort = &std::_Sort_unchecked<ElementB*, LessB>;
}
