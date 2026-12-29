// Source Engine networksystem: WriteDefinitionFormHeader implementation.
#include "tier0/platform.h"

namespace DefinitionForm
{
struct Buffer
{
    byte storage[24];
    s64 get, put;
    byte state, flags;
    s64 position;
    void* context;
};

extern "C" void Reset_14047F070(Buffer*, int);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
extern "C" void Print_14047EEA0(Buffer*, const char*, ...);
extern "C" const char* Build_1402478B0();
extern "C" void AddField_140328590(Buffer*, const char*, const char*);
}
using namespace DefinitionForm;

// @decomp va=0x14035cbd0 symbol=WriteDefinitionFormHeader_14035CBD0 status=cleaned name=WriteDefinitionFormHeader subsys=network
extern "C" DECOMP_NOINLINE void WriteDefinitionFormHeader_14035CBD0(Buffer* buffer, const char* verb, u64 version)
{
    buffer->flags |= 5;
    buffer->get = 0;
    buffer->put = 0;
    buffer->state = 0;
    buffer->context = nullptr;
    buffer->position = -1;
    Reset_14047F070(buffer, 0);

    char text[256];
    if (version == 0)
        Format_14047CBE0(text, sizeof(text), "INVALID-%d", int(version));
    else if (version <= 0xffff)
        Format_14047CBE0(text, sizeof(text), "LEGACY-%d", int(version));
    else
        Format_14047CBE0(text, sizeof(text), "DG-%016llX", version);

    Print_14047EEA0(buffer, "--------------0xKhTmLbOuNdArY\r\n");
    Print_14047EEA0(buffer, "Content-Disposition: form-data; name=\"%s\"\r\n\r\n", "prot");
    Print_14047EEA0(buffer, "%lld\r\n", 529LL);
    AddField_140328590(buffer, "build", Build_1402478B0());
    AddField_140328590(buffer, "pdef_ver", text);
    AddField_140328590(buffer, "verb", verb);
}
