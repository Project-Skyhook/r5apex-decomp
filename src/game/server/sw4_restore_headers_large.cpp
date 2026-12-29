// Server read template restore header and read v script pre entity restore header.
#include "tier0/platform.h"

namespace ServerSaveRestore
{
struct Reader
{
    struct Methods
    {
        void* pad[12];
        void (*readShort)(Reader*, short*, int, int);
    }* methods;
};
extern short templateVersion_14172AA60;
extern short scriptVersion_14172A650;
}
using namespace ServerSaveRestore;

// @decomp va=0x140e1b5b0 symbol=ReadTemplateRestoreHeader_140E1B5B0 status=cleaned name=CTemplate_SaveRestoreBlockHandler::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ReadTemplateRestoreHeader_140E1B5B0(byte* handler, Reader* reader)
{
    short version;
    reader->methods->readShort(reader, &version, 1, 0);
    handler[8] = version == templateVersion_14172AA60;
}

// @decomp va=0x140e52260 symbol=ReadVScriptPreEntityRestoreHeader_140E52260 status=cleaned name=CVScriptPreEntitySaveRestoreBlockHandler::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ReadVScriptPreEntityRestoreHeader_140E52260(byte* handler, Reader* reader)
{
    short version;
    reader->methods->readShort(reader, &version, 1, 0);
    handler[12] = version == scriptVersion_14172A650;
}
