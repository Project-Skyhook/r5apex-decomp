// Server CPlayer item change and transform update handler.
namespace
{
struct Player
{
    char pad[0x5a78];
    int slots[2];
};
struct ItemData
{
    char pad[0x27d];
    bool enabled;
};
struct Item
{
    char pad[0x2fc];
    int type;
    char pad300[0x15a8 - 0x300];
    ItemData* data;
};
}
extern "C" float g_Origin_167215060[];
extern "C" float g_Angles_167215070[];
extern "C" void UpdateItem_140FFC820(Item*, Player*, int);
extern "C" void SetTransform_140D02400(Item*, float*, float*);
extern "C" void BaseChangeItem_140B52BD0(Player*, int, void*, Item*);

// @decomp va=0x140dc8560 symbol=ChangePlayerItem_140DC8560 status=cleaned name=CPlayer::ChangePlayerItem subsys=server_and_world
extern "C" void ChangePlayerItem_140DC8560(Player* self, int slot, void* previous, Item* item)
{
    if (item && item->data->enabled)
    {
        int type = slot == 1 ? self->slots[1] : self->slots[0];
        if (type != item->type)
        {
            UpdateItem_140FFC820(item, self, type);
            SetTransform_140D02400(item, g_Origin_167215060, g_Angles_167215070);
        }
    }
    BaseChangeItem_140B52BD0(self, slot, previous, item);
}
