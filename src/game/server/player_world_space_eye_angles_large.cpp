// Server CPlayer world-space eye angles enable and disable helpers.
namespace
{
struct EntitySlot
{
    void* entity;
    unsigned serial;
    char pad[36];
};

extern "C" EntitySlot g_EntitySlots_14241F1A8[];
extern "C" void Warning_1408DDB70(const char*, ...);

struct ViewState
{
    virtual void NetworkStateChanged(void*) = 0;
    unsigned handle;

    void* GetEntity() const
    {
        if (handle == ~0u)
            return nullptr;
        const EntitySlot& slot = g_EntitySlots_14241F1A8[handle & 0xffff];
        return slot.serial == (handle >> 16) ? slot.entity : nullptr;
    }
};

template<int Offset>
static __forceinline void SetEyeAngles(unsigned char* flag, bool enabled)
{
    if (*flag != enabled)
    {
        reinterpret_cast<ViewState*>(flag - Offset)->NetworkStateChanged(flag);
        *flag = enabled;
    }
}
}

// @decomp va=0x140dd87a0 symbol=EnableWorldSpacePlayerEyeAngles status=cleaned name=CPlayer::EnableWorldSpacePlayerEyeAngles subsys=server_and_world
extern "C" void EnableWorldSpacePlayerEyeAngles(unsigned char* player)
{
    if (reinterpret_cast<ViewState*>(player + 0x6888)->GetEntity())
        SetEyeAngles<0x18>(player + 0x68A0, true);
    else if (reinterpret_cast<ViewState*>(player + 0x6870)->GetEntity())
        SetEyeAngles<0x14>(player + 0x6884, true);
    else
        Warning_1408DDB70("EnableWorldSpacePlayerEyeAngles(): Neither an anim view entity or view offset entity is set.\n");
}

// @decomp va=0x140dd8860 symbol=DisableWorldSpacePlayerEyeAngles status=cleaned name=CPlayer::DisableWorldSpacePlayerEyeAngles subsys=server_and_world
extern "C" void DisableWorldSpacePlayerEyeAngles(unsigned char* player)
{
    if (reinterpret_cast<ViewState*>(player + 0x6888)->GetEntity())
        SetEyeAngles<0x18>(player + 0x68A0, false);
    else if (reinterpret_cast<ViewState*>(player + 0x6870)->GetEntity())
        SetEyeAngles<0x14>(player + 0x6884, false);
    else
        Warning_1408DDB70("DisableWorldSpacePlayerEyeAngles(): Neither an anim view entity or view offset entity is set.\n");
}
