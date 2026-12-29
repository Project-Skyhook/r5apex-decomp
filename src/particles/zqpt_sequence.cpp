#include "tier0/platform.h"

extern "C" bool ModelMesh_EnsureCached(u8*);
extern "C" int FindSequence_14033DBC0(u8*, const char*);
extern "C" int LookupActivity_140B41320(u8*, const char*);
extern "C" int CStudioHdr_LookupSequence(u8*, const char*);
extern "C" void SequenceCallback_140B388E0();
extern "C" int SelectSequence_140B405D0(int, void (*)(), u8*, int, bool, void*, int, int);

// @decomp va=0x140b41520 symbol=LookupServerSequence_140B41520 status=cleaned name=sub_140b41520 subsys=particles
extern "C" DECOMP_NOINLINE int LookupServerSequence_140B41520(u8* hdr, const char* name)
{
    if (!hdr)
        return -1;
    if (!ModelMesh_EnsureCached(hdr))
        return -1;
    int index = FindSequence_14033DBC0(hdr, name);
    if (index >= 0)
        return index;
    int activity = LookupActivity_140B41320(hdr, name);
    if (activity != -1)
        return SelectSequence_140B405D0(1, SequenceCallback_140B388E0, hdr, activity, false, nullptr, 0, -1);
    int alternate = CStudioHdr_LookupSequence(hdr, name);
    return alternate >= 0 ? alternate : -1;
}
