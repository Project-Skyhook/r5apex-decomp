// @decomp-ltcg
#include "tier0/platform.h"
namespace ClientWeaponDump
{
struct Group
{
    byte pad[8];
    const char** names;
    u16* ids;
    byte pad2[8];
    unsigned count;
};
struct Stats
{
    unsigned total, bytes;
    byte reserved[8];
};
struct Manager
{
    byte pad[0x40];
    void (*stats)(u16*, int, Stats*);
    byte pad2[0x18];
    void (*update)(u16*, float*, unsigned, u16);
    byte pad3[0x10];
    void (*dump)(u16, const char*, bool);
    Group* groups;
    byte pad4[0x2c];
    u16 mode;
};
struct ConVar
{
    struct Methods
    {
        void* unused[16];
        void (*set)(ConVar*, int);
    }* methods;
    byte padding[0x64];
    u16 id;
};
extern "C" ConVar* g_Dump_1423479E8;
extern "C" ConVar* g_Once_142347B28;
extern "C" int g_NumDumps_14D4E6D48;
extern "C" int Format_1401DBD00(char*, const char*, ...);

// @decomp va=0x140aa78c0 symbol=DumpGroups_140AA78C0 status=cleaned name=DumpGroups subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void DumpGroups_140AA78C0(Manager* self, const u16* groups, const float* times, unsigned count)
{
    u16 ids[2048];
    float values[2048];
    unsigned n = 0;
    for (unsigned i = 0; i < count; ++i)
    {
        float time = times[i];
        unsigned index = groups[i];
        Group& group = self->groups[index];
        for (unsigned j = 0; j < group.count; ++j)
        {
            Group& current = self->groups[index];
            u16 id = current.ids[j];
            u16 requested = g_Dump_1423479E8->id;
            if (requested < 128)
            {
                if (requested == id)
                {
                    int previous = g_NumDumps_14D4E6D48++;
                    Stats stats;
                    self->stats(&id,1,&stats);
                    if (unsigned(g_NumDumps_14D4E6D48) >= 60 || g_NumDumps_14D4E6D48 * stats.bytes >= 100000)
                    {
                        g_Dump_1423479E8->methods->set(g_Dump_1423479E8, -1);
                        g_NumDumps_14D4E6D48 = 0;
                    }
                    char path[256];
                    Format_1401DBD00(path,"dump_%s.txt",current.names[j]);
                    self->dump(id,path,previous>0);
                }
            }
            else
            {
                g_NumDumps_14D4E6D48 = 0;
                if (g_Once_142347B28->id == id)
                {
                    g_Once_142347B28->methods->set(g_Once_142347B28, -1);
                    self->dump(id,nullptr,false);
                }
            }
            ids[n] = group.ids[j];
            values[n] = time;
            ++n;
        }
    }
    self->update(ids,values,n,self->mode);
}
}

