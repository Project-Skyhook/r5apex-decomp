// Server prop break particle effect precaching helper.
namespace
{
struct Prop
{
    char pad[0x68];
    const char* model;
    char pad70[0x12dc - 0x70];
    int index;
};
struct Registry
{
    void (**table)(Registry*, bool, const char*, int, void*);
};
}
extern "C" bool g_SkipPrecache_14D4EBF4D;
extern "C" Registry* g_Registry_14D4ECBF8;
extern "C" char g_StringPool_1657893A8[];
extern "C" int GetIndex_140E00CF0(const char*);
extern "C" const char* Intern_14047BDA0(void*, const char*);
extern "C" void Precache_140CFDCC0(const char*);

// @decomp va=0x140df2d00 symbol=PrecacheProp_140DF2D00 status=cleaned name=PrecacheProp subsys=server_and_world
extern "C" void PrecacheProp_140DF2D00(Prop* __restrict self)
{
    if (!g_SkipPrecache_14D4EBF4D)
        g_Registry_14D4ECBF8->table[8](g_Registry_14D4ECBF8, true, "PlayParticlesBreakEffect", -1, nullptr);
    self->index = GetIndex_140E00CF0(self->model);
    if (!g_SkipPrecache_14D4EBF4D)
    {
        if (!self->model)
        {
            const char* model = Intern_14047BDA0(g_StringPool_1657893A8, "mdl/error.rmdl");
            self->model = model && *model ? model : nullptr;
        }
        Precache_140CFDCC0(self->model ? self->model : "");
    }
}
