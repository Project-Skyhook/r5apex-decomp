// Server AI alternate activity selection helper.
namespace AIAlternate
{
struct NPC { char pad[0xd04]; int activity; };
struct Random { void** methods; };
extern Random random_14241D000;
extern bool Start_140E96FF0(NPC*, int, int, int, void*);
}
using namespace AIAlternate;

// @decomp va=0x140e97140 symbol=AI_TryAlternateActivity_140E97140 status=cleaned name=AI_TryAlternateActivity subsys=ai_and_nav
extern "C" __declspec(noinline) bool AI_TryAlternateActivity_140E97140(NPC* self, int first, int second, int mode, int flags)
{
    using RandomInt = int (*)(Random*, int, int);
    int primary, fallback;
    if (reinterpret_cast<RandomInt>(random_14241D000.methods[3])(&random_14241D000, 0, 1))
    {
        primary = first;
        fallback = second;
    }
    else
    {
        primary = second;
        fallback = first;
    }
    int old = self->activity;
    if (old == primary)
        self->activity = 0;
    if (!Start_140E96FF0(self, primary, mode, flags, nullptr))
    {

        self->activity = old == fallback ? 0 : old;
        if (!Start_140E96FF0(self, fallback, mode, flags, nullptr))
        {
            self->activity = old;
            return false;
        }
    }
    return true;
}
