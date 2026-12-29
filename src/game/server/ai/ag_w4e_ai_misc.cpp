// Source Engine AI and navigation state helpers (default flags).
#include "tier0/platform.h"

namespace
{
struct NavRecord
{
    s32   id;
    u8    pad_04[0x80];
    float validUntil;
};

struct NavRecordList
{
    u8          pad_00[0x1068];
    s32         count;
    NavRecord** records;
};

struct NavigatorRef
{
    u8             pad_00[0x38];
    NavRecordList* list;
};

struct Behavior
{
    struct Methods
    {
        void* slots[18];
        void(__fastcall* Shutdown)(Behavior*);
    }* methods;
};

struct EnemyMemory
{
    u8 pad_00[0x538];
    u8 lock[40];
};

struct BaseNPC
{
    struct Methods
    {
        void* slots[387];
        void(__fastcall* DisableBehavior)(BaseNPC*, bool);
    }* methods;
    u8            pad_08[0x5a08];
    Behavior**    behaviors5a10;
    u8            pad_5a18[0x10];
    s32           behaviorCount5a28;
    u8            pad_5a2c[0x11c];
    EnemyMemory*  enemyMemory5b48;
    u8            pad_5b50[0xd8];
    NavigatorRef* navigator5c28;
    u8            pad_5c30[0x1c4];
    s32           record5df4;
    u8            pad_5df8[0x05];
    bool          shuttingDown5dfd;
};

struct Globals
{
    u8    pad_00[0x10];
    float time;
};
} // namespace

extern "C" {
extern Globals*  g_pGlobals_14d4ec368;
extern NavRecord g_DefaultNavRecord_14d4ec400;

__declspec(dllimport) void EnterCriticalSection(void*);
__declspec(dllimport) void LeaveCriticalSection(void*);
void __fastcall sub_140cd5400(BaseNPC* self);
}

// @decomp va=0x140ede580 symbol=shared_vfunc_ede580 status=cleaned name=shared_vfunc_ede580 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void shared_vfunc_ede580(BaseNPC* self)
{
    if (self->enemyMemory5b48)
    {
        EnterCriticalSection(self->enemyMemory5b48->lock);
        for (s32 i = 0; i < self->behaviorCount5a28; ++i)
        {
            Behavior* behavior = self->behaviors5a10[i];
            behavior->methods->Shutdown(behavior);
        }
        LeaveCriticalSection(self->enemyMemory5b48->lock);
        if (self->enemyMemory5b48)
        {
            EnterCriticalSection(self->enemyMemory5b48->lock);
            if (!self->shuttingDown5dfd)
                self->methods->DisableBehavior(self, false);
            sub_140cd5400(self);
            return LeaveCriticalSection(self->enemyMemory5b48->lock);
        }
    }
    return sub_140cd5400(self);
}
