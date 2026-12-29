// Server CNPC_MeleeOnly helper: melee only spawn.
namespace MeleeOnly
{
struct Actor
{
    void** methods;
    char pad[0x60];
    const char* model;
    char reserved[0x328 - 0x70];
    char collision[0x28];
    int solidFlags;
    char gap[0x5bf8 - 0x354];
    int capabilities;
    char extra[0x5e94 - 0x5bfc];
    int classification;
};
extern void SetModel_140B61AB0(Actor*, const char*);
extern void SetSolid_140B72690(void*, int);
extern void SetFlags_140B72A90(void*, int);
extern void SetMoveType_140CFA4A0(Actor*, int, int);
}
using namespace MeleeOnly;

// @decomp va=0x140d70930 symbol=MeleeOnlySpawn status=cleaned name=CNPC_MeleeOnly::vfunc_23 subsys=server_and_world
extern "C" void MeleeOnlySpawn(Actor* actor)
{
    using Method = void (*)(Actor*);
    reinterpret_cast<Method>(actor->methods[0xc0 / 8])(actor);
    SetModel_140B61AB0(actor, actor->model ? actor->model : "");
    SetSolid_140B72690(actor->collision, 11);
    SetFlags_140B72A90(actor->collision, actor->solidFlags | 0x10);
    SetMoveType_140CFA4A0(actor, 3, 0);
    actor->capabilities |= 0x5e463;
    actor->classification = 103;
    reinterpret_cast<Method>(actor->methods[0xc08 / 8])(actor);
}
