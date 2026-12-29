// @decomp-ltcg
#include "tier0/platform.h"
#include <string.h>
namespace AIEntity
{
struct Component
{
    void* methods;
    void* parent;
    void* secondary;
    void* storage;
    size_t capacity;
    size_t grow;
    int count;
    byte unused[12];
    void* owner;
    bool active;
    int mode;
};
struct Vector { float x, y, z; };
struct Probe
{
    Component component;
    int invalid;
    byte cache[40], gap[8];
    Vector origin;
    float weight, bias;
    bool enabled;
    byte pad[3], flags[3], gap2[13];
    int index;
    Vector point;
    float scale, offset;
    bool active;
    int mode;
    float start;
    bool pending;
    float low, high, time, pad2;
    float delay, minDelay, maxDelay, speed, factor;
    void* target;
    float wait, minWait, maxWait, interval, minInterval, maxInterval;
    void* path;
    void* route;
    int count;
    float radius, range, limit;
};
struct Primary
{
    Component component;
    Vector origin;
    int invalid;
    byte pad[0x38];
    void* target;
    float distance, width, height, offset;
    byte gap[16];
    void* methods;
    int count;
    byte reserved[12];
    int index;
    int state;
    byte tail[8];
};
struct Entity
{
    void* methods;
    byte pad[0x5960-8];
    void* secondary;
    void* tertiary;
    byte rest[0x6650-0x5970];
    void* owner;
    int mode;
    byte gap[12];
    void* link;
    int flags;
    byte gap2[20];
    void* first;
    void* last;
    void* context;
    float timeout;
    byte header[0x84];
    Primary primary;
    Probe probe;
    Component components[2];
};
static_assert(offsetof(Probe, flags) == 0x9c && offsetof(Probe, index) == 0xac, "Probe flags");
static_assert(offsetof(Probe, target) == 0xf8 && offsetof(Probe, count) == 0x128, "Probe target");
static_assert(offsetof(Entity, primary) == 0x6728 && offsetof(Entity, probe) == 0x6810 && sizeof(Probe) == 0x138, "AI layout");

extern byte Methods_141594A00[], Methods_141596ED8[], Methods_1415964A0[];
extern byte Methods_1415982D0[], Methods_141590F38[], Methods_1414DA970[];
extern byte Methods_1415993E0[], Methods_14159ADB8[], Methods_141595950[], Methods_1415930F8[];
extern byte Methods_141596F08[], Methods_141599368[];
extern "C" void Construct_140EB7120(Entity*);
extern "C" void InitHeader_140C37840(void*);
extern volatile Vector Default_167215060;

static FORCEINLINE void InitComponent(Component& c, void* methods, void* secondary, int mode)
{
    c.parent = nullptr;
    c.storage = nullptr;
    c.capacity = 0;
    c.grow = 0;
    c.count = 0;
    static_cast<volatile Component&>(c).methods = methods;
    static_cast<volatile Component&>(c).secondary = secondary;
    if (!mode)
        static_cast<volatile Component&>(c).mode = 0;
    c.owner = nullptr;
    c.active = false;
    if (mode)
        static_cast<volatile Component&>(c).mode = mode;
}
static DECOMP_NOINLINE Probe* InitProbe_140EE1C50(Probe* p)
{
    InitComponent(p->component, Methods_141596F08, Methods_141599368, 0);
    p->invalid = -1;
    p->origin.x = Default_167215060.x;
    p->origin.y = Default_167215060.y;
    p->origin.z = Default_167215060.z;
    p->weight = 1.f;
    p->bias = 0;
    p->enabled = false;
    p->point.x = Default_167215060.x;
    p->point.y = Default_167215060.y;
    p->point.z = Default_167215060.z;
    p->scale = 1.f;
    p->offset = 0;
    p->active = false;
    p->start = -1.f;
    p->pending = false;
    p->low = 4.f;
    p->high = 5.f;
    p->time = -1.f;
    p->delay = -1.f;
    p->minDelay = .5f;
    p->maxDelay = 1.5f;
    p->speed = -1.f;
    p->factor = 1.f;
    p->target = nullptr;
    p->wait = -1.f;
    p->minWait = 2.f;
    p->maxWait = 4.f;
    p->interval = -1.f;
    p->minInterval = 3.f;
    p->maxInterval = 12.f;
    p->path = p->route = nullptr;
    p->count = 0;
    p->radius = 32.f;
    p->range = p->limit = 100.f;
    for (int i = 0; static_cast<size_t>(i) < sizeof(p->cache); ++i)
        p->cache[i] = 0;
    memset(p->flags, 0, sizeof(p->flags));
    p->mode = 0;
    p->component.mode = 2;
    p->index = -1;
    return p;
}
}
using namespace AIEntity;

// @decomp va=0x140ec3380 symbol=ConstructEntity_140EC3380 status=cleaned name=sub_140ec3380 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Entity* ConstructEntity_140EC3380(Entity* e)
{
    Construct_140EB7120(e);
    e->methods = Methods_141594A00;
    e->secondary = Methods_141596ED8;
    e->tertiary = Methods_1415964A0;
    InitHeader_140C37840(e->header);

    Primary& p = e->primary;
    InitComponent(p.component, Methods_1415982D0, Methods_141590F38, 0);
    static_cast<volatile Primary&>(p).invalid = -1;
    p.count = 0;
    p.index = -1;
    p.state = 0;
    static_cast<volatile Primary&>(p).methods = Methods_1414DA970;
    static_cast<volatile Primary&>(p).origin.x = Default_167215060.x;
    static_cast<volatile Primary&>(p).origin.y = Default_167215060.y;
    static_cast<volatile Primary&>(p).origin.z = Default_167215060.z;
    p.invalid = -1;
    p.component.mode = 1;
    p.width = 1024;
    p.height = 1024;
    p.offset = 0;
    p.distance = 400;
    p.target = nullptr;

    InitProbe_140EE1C50(&e->probe);
    InitComponent(e->components[0], Methods_1415993E0, Methods_14159ADB8, 3);
    InitComponent(e->components[1], Methods_141595950, Methods_1415930F8, 4);

    e->owner = nullptr;
    e->mode = 0;
    e->first = nullptr;
    e->last = nullptr;
    e->link = nullptr;
    e->flags = 0;
    e->context = nullptr;
    e->timeout = .25f;
    return e;
}
