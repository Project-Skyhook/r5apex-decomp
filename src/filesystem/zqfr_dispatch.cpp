// Filesystem: dispatches file events and attaches material references.
#include "tier0/platform.h"

extern "C" void Dispatch_14039F520(void*, int, int, int, int, int, int);
extern "C" void Dispatch_14039F470(void*, int, int, int, int, int);

// @decomp va=0x1403a01a0 symbol=File_DispatchEvent status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void File_DispatchEvent(void* self, const int* event)
{
    int code = event[0];
    unsigned type = unsigned(code) - 2000;
    int d = event[4];
    int c = event[3];
    int b = event[2];
    int a = event[1];
    if (type < 10)
        Dispatch_14039F520(self, type + 2, code, a, b, c, d);
    else
        Dispatch_14039F470(self, code, a, b, c, d);
}

// @decomp va=0x1403b40c0 symbol=Material_AttachReferences status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Material_AttachReferences(void*** entries, void* object)
{
    using AddRef = void(*)(void*);
    for (s64 i = 10; i; ++entries, --i)
    {
        void** entry = *entries;
        if (entry && !entry[33])
        {
            entry[33] = object;
            (*static_cast<AddRef**>(object))[1](object);
        }
    }
}
