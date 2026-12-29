#include "tier0/platform.h"
#include <string.h>

namespace RemoteFunctions
{
struct Reader
{
    struct Methods
    {
        void* slots[12];
        void (*ReadShort)(Reader*,u16*,int,void*);
        void* more[2];
        void (*ReadInt)(Reader*,unsigned*,int,void*);
        void* extra[2];
        void (*ReadBytes)(Reader*,char*,int,void*);
    }* methods;
};
struct Bucket
{
    const char** entries;
    byte pad[16];
    int count;
};
extern "C" char g_Buffer_1427B28E0[];
extern "C" unsigned g_Size_1427B68E0;
extern "C" u16 g_Count_1427B68E8;
extern "C" Bucket* g_Buckets_1427B68F0;
extern "C" unsigned g_BucketCount_1427B6908;
extern "C" bool (*g_Equal_1427B6910)(const char**,const char**);
extern "C" unsigned (*g_Hash_1427B6918)(const char**);
extern "C" bool g_UseMask_1427B6920;
extern "C" unsigned g_Mask_1427B6924;
extern "C" unsigned g_State_1427B6928;
extern "C" unsigned g_Version_1427B692C;
extern "C" size_t g_Total_1427B6930;
extern "C" void Grow_1401EE690(Bucket*,int);
extern "C" void Error_140464C60(const char*,...);

// @decomp va=0x140e43920 symbol=RestoreFunctions_140E43920 status=cleaned name=RestoreFunctions subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void RestoreFunctions_140E43920(const char* name,Reader* reader)
{
    reader->methods->ReadInt(reader,&g_Size_1427B68E0,1,nullptr);
    reader->methods->ReadShort(reader,&g_Count_1427B68E8,1,nullptr);
    if (g_Size_1427B68E0>0x4000)
        Error_140464C60("Couldn't restore remote functions: size %d too long (save game is corrupt)\n",g_Size_1427B68E0);
    else
    {
        reader->methods->ReadBytes(reader,g_Buffer_1427B28E0,g_Size_1427B68E0,nullptr);
        const char* ptr = g_Buffer_1427B28E0;
        for (int i=0; i<g_Count_1427B68E8; ++i)
        {
            name = ptr+4;
            unsigned hash = g_Hash_1427B6918(&name);
            ptrdiff_t index = (int)( g_UseMask_1427B6920 ? hash&g_Mask_1427B6924 : hash%g_BucketCount_1427B6908);
            Bucket& bucket = g_Buckets_1427B68F0[index];
            int count = bucket.count;
            int slot = 0;
            for (; slot<count; ++slot)
                if (g_Equal_1427B6910(&bucket.entries[slot],&name))
                    break;
            if (slot==count)
            {
                Bucket& dest = g_Buckets_1427B68F0[index];
                int n = dest.count;
                Grow_1401EE690(&dest,1);
                dest.entries[n] = name;
            }
            name += strlen(name)+1;
            byte size = byte(ptr[3]);
            ptr = name;
            if (size!=255)
                ptr += size;
        }
    }
    g_Total_1427B6930 = g_Count_1427B68E8;
    reader->methods->ReadInt(reader,&g_Version_1427B692C,1,nullptr);
    g_State_1427B6928 = 4;
}
}


