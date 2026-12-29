// Server beam think.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace EnvBeam
{
struct Time { byte pad[0x10]; float current; };
struct Entity
{
    void** table;
    byte pad[0x78 - 8];
    const char* classname;

    template<int offset> bool Query()
    {
        return reinterpret_cast<bool (*)(Entity*)>(table[offset / 8])(this);
    }
};
struct Beam
{
    byte pad[0xb1c];
    float lastFire, damage;
    byte gap[0xc18 - 0xb24];
    int trigger;
    alignas(8) byte output[64];
};
struct Filter { void* table; int flags; void* skip; void* extra; int group; };
struct TraceFilter { void* table; int flags; };
struct Ray { byte data[0x50]; void* extra; byte tail[16]; };
struct Query { byte data[0x6c]; int flags; byte rest[0xa0]; };
struct Trace { byte data[0x30]; float fraction; byte gap[0x2c]; Entity* hit; byte rest[0x118]; };
struct Engine
{
    virtual void Cast(Query*, Filter*) = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void TraceRay(Ray*, int, TraceFilter*, Trace*) = 0;
};
struct Vector;
extern Time* globals;
extern const char* worldName;
extern Engine* engine;
extern byte simple[], all[], entities[], base[];
extern Vector* End_140B6EA80(Beam*);
extern Vector* Start_140B6E9B0(Beam*);
extern void Init_140258CD0(Query*, Vector*, Vector*, int);
extern void Damage_140B6F650(Beam*, Query*);
extern void Sparks_140B6F2D0(Beam*);
extern void InitRay_1401D1EB0(Ray*, Vector*, Vector*);
extern void Fire_140D0D600(void*, Entity*, Beam*, float);
extern void Think_140B5CEC0(Beam*, float, const char*);

// @decomp va=0x140d418a0 symbol=BeamThink_140D418A0 status=cleaned name=BeamThink subsys=server_and_world
extern "C" void BeamThink_140D418A0(Beam* beam)
{
    alignas(16) Query query;
    if (beam->damage > 0 && globals->current >= beam->lastFire + 0.1)
    {
        Vector* end = End_140B6EA80(beam);
        Vector* start = Start_140B6E9B0(beam);
        Filter filter;
        filter.table = simple;
        filter.flags = 0;
        filter.skip = nullptr;
        filter.group = 0;
        filter.extra = nullptr;
        Init_140258CD0(&query, start, end, 0x200420b);
        query.flags |= 1;
        engine->Cast(&query, &filter);
        Damage_140B6F650(beam, &query);
    }
    else
        Sparks_140B6F2D0(beam);

    if (beam->trigger)
    {
        Trace tr;
        alignas(16) Ray ray;
        ray.extra = nullptr;
        InitRay_1401D1EB0(&ray, Start_140B6E9B0(beam), End_140B6EA80(beam));
        TraceFilter filter;
        if (beam->trigger == 4)
        {
            filter.table = all;
            filter.flags = 0;
            engine->TraceRay(&ray, 0x46404033, &filter, &tr);
        }
        else
        {
            filter.table = entities;
            filter.flags = 0;
            engine->TraceRay(&ray, 0x46404033, &filter, &tr);
        }
        filter.table = base;
        Entity* ent;
        if (tr.fraction != 1 && (ent = tr.hit) != nullptr)
        {
            bool fire = false;
            if (beam->trigger != 2 && ent->Query<0x2e8>())
                fire = true;
            if (beam->trigger != 1 && ent->Query<0x230>())
                fire = true;
            if (beam->trigger == 4 && ent->classname == worldName)
                fire = true;
            if (fire)
            {
                Fire_140D0D600(beam->output, tr.hit, beam, 0);
                return;
            }
        }
    }
    Think_140B5CEC0(beam, globals->current, nullptr);
}
}
