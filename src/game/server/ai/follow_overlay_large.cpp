// Server CAI_FollowBehavior debug overlay text helper.
namespace AIFollowOverlay
{
struct Actor { char pad[0x5e0]; unsigned overlays; };
struct Entry { void* entity; unsigned serial; char pad[36]; };
struct FollowBehavior
{
    void* vtable;
    Actor* owner;
    char pad[0x40];
    unsigned target;
};
extern Entry entries_14241F1A8[];
extern int BaseOverlay_140EDEB90(FollowBehavior*, int);
extern const char* GetDebugName_140B61E30(void*);
extern int Format_14047CBE0(char*, int, const char*, ...);
extern void ShowText_140CE53E0(Actor*, int, const char*, float, int, int, int, int);
}
using namespace AIFollowOverlay;

static __forceinline void* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = entries_14241F1A8[(unsigned short)handle];
    return entry.serial == handle >> 16 ? entry.entity : nullptr;
}

// @decomp va=0x140ee1f00 symbol=AI_FollowBehaviorOverlay_140EE1F00 status=cleaned name=CAI_FollowBehavior::FollowBehaviorOverlay subsys=ai_and_nav
extern "C" __declspec(noinline) int AI_FollowBehaviorOverlay_140EE1F00(FollowBehavior* self, int line)
{
    line = BaseOverlay_140EDEB90(self, line);
    if (self->owner->overlays & 1)
    {
        void* target = Resolve(self->target);
        char text[512];
        Format_14047CBE0(text, sizeof(text), "Follow: %s", GetDebugName_140B61E30(target));
        ShowText_140CE53E0(self->owner, line, text, 0.0f, 255, 255, 255, 255);
        ++line;
    }
    return line;
}
