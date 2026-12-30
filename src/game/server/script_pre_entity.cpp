// @decomp-ltcg
#include "vscript/script_vm_storage.h"
#include "script_table_save.h"

namespace ScriptPreEntity
{
struct Setting { byte pad[0x6c]; int enabled; };
struct Handler
{
    void* table;
    int enabled;
};
struct Field { byte data[32]; };
extern "C" void* table_14D4EC378;
extern "C" void* table_14D4EC398;
extern "C" void* table_14D4ECBF8;
extern "C" void* table_14D4ECC10;
extern "C" void* table_14D4EC4B8;
extern "C" void* table_14D4EC4D8;
extern "C" void* table_14D4ECAE0;
extern "C" void* table_14D4ECC00;
extern "C" void* table_14D4ECAF8;
extern "C" void* table_14D4EC3A0;
extern "C" void* table_14D4EC370;
extern "C" void* table_14D4EC4C8;
extern "C" Field fields_141729048[82];
extern "C" byte data_1695075D8[8];
extern "C" byte data_169509820[0x1f40];
extern "C" byte data_1695091F0[0x528];

struct Cursor
{
    byte* base;
    char* data;
    int pos, limit;
    FORCEINLINE void Advance(int n) { data += n; pos += n; }
};
extern "C" Setting* enabled_142327D88;
extern "C" int g_Size_1427B68E0;
extern "C" u16 g_Count_1427B68E8;
extern "C" char g_Buffer_1427B28E0[];
extern "C" unsigned g_Version_1427B692C;
extern "C" void* strings_14D4EBF50[128];
extern "C" int handles_14D4EB700[128];
extern "C" int count_14D4EBF1C, size_165789570;
extern "C" void** data_165789558;
extern "C" u64* FindCacheEntry_14043CF10(void*);

static DECOMP_NOINLINE void SaveBuffer_Write_140E527A0(Handler*, void* writer, void* stream, Buffer* buffer)
{
    SaveLength length;
    WriteTable(length, writer, stream, buffer);
}
}
using namespace ScriptPreEntity;

// @decomp va=0x140e51d90 size=1021 symbol=SavePreEntityScript_140E51D90 status=cleaned name=CVScriptPreEntitySaveRestoreBlockHandler::Save subsys=server_and_world
extern "C" DECOMP_NOINLINE void SavePreEntityScript_140E51D90(Handler* handler, void* save)
{
    handler->enabled = ScriptVMStorage::g_AudioState_14D4EA680 && enabled_142327D88->enabled ? 1 : 0;
    Invoke<void>(save, 12, &handler->enabled, 1);
    if (handler->enabled)
    {
        Invoke<void>(save, 12, &g_Size_1427B68E0, 1);
        Invoke<void>(save, 10, &g_Count_1427B68E8, 1);
        Invoke<void>(save, 18, g_Buffer_1427B28E0, g_Size_1427B68E0);
        Invoke<void>(save, 12, &g_Version_1427B692C, 1);
        int* length = reinterpret_cast<int*>(Invoke<Cursor*>(save, 55)->data);
        Invoke<Cursor*>(save, 55)->Advance(4);
        auto stream = Invoke<Cursor*>(save, 55);
        int remaining = stream->limit - stream->pos;
        int size = ScriptVMStorage::SaveVM_141057730(handler, Invoke<Cursor*>(save, 55)->data, remaining);
        *length = size;
        Invoke<Cursor*>(save, 55)->Advance(size);
    }
    alignas(16) Buffer buffer;
    SaveBuffer_Write_140E527A0(handler, table_14D4EC378, save, &buffer);
    SaveBuffer_Write_140E527A0(handler, table_14D4EC398, save, &buffer);
    SaveBuffer_Write_140E527A0(handler, table_14D4ECBF8, save, &buffer);
    SaveBuffer_Write_140E527A0(handler, table_14D4ECC10, save, &buffer);
    SaveBuffer_Write_140E527A0(handler, table_14D4EC4B8, save, &buffer);
    SaveBuffer_Write_140E527A0(handler, table_14D4EC4D8, save, &buffer);
    SaveBuffer_Write_140E527A0(handler, table_14D4ECAE0, save, &buffer);
    SaveBuffer_Write_140E527A0(handler, table_14D4ECC00, save, &buffer);
    SaveBuffer_Write_140E527A0(handler, table_14D4ECAF8, save, &buffer);
    SaveBuffer_Write_140E527A0(handler, table_14D4EC3A0, save, &buffer);
    SaveBuffer_Write_140E527A0(handler, table_14D4EC370, save, &buffer);
    SaveBuffer_Write_140E527A0(handler, table_14D4EC4C8, save, &buffer);

    Field* field = fields_141729048;
    for (size_t i = 82; i; --i, ++field)
        Invoke<void>(save, 50, field);
    Invoke<void>(save, 18, data_1695075D8, 8);
    Invoke<void>(save, 18, data_169509820, 0x1f40);
    Invoke<void>(save, 18, data_1695091F0, 0x528);
    u64 strings[128];
    for (int i = 0; i != 128; ++i)
    {
        if (!strings_14D4EBF50[i])
        {
            strings[i] = 0;
            continue;
        }
        strings[i] = *FindCacheEntry_14043CF10(strings_14D4EBF50[i]);
    }
    Invoke<void>(save, 18, strings, 0x400);
    Invoke<void>(save, 51, handles_14D4EB700, 128);
    Invoke<void>(save, 12, &count_14D4EBF1C, 1);
    int size = size_165789570;
    Invoke<void>(save, 12, &size, 1);
    for (int i = 0; i < size; ++i)
        Invoke<void>(save, 22, data_165789558[i]);
}
