#include "tier0/pointer_bits.h"

namespace ViewModelBody
{
struct BodyPart
{
    int name, count, base, offset;
};
struct Header
{
    byte pad[0xf0];
    int bodyPartOffset;

    FORCEINLINE BodyPart &Part(int index)
    {
        return reinterpret_cast<BodyPart*>(reinterpret_cast<byte*>(this) + bodyPartOffset)[index];
    }
};
struct Studio
{
    void *data;
    Header *header;

    FORCEINLINE void Set(int &body,int group,int value)
    {
        BodyPart &part = header->Part(group);
        int current = (body / part.base) % part.count;
        body += (value - current) * part.base;
    }
};
struct Settings
{
    byte pad[0x6d8];
    int normal,alternate;
};
struct Weapon
{
    byte pad[0x13ad];
    bool alternate;
    byte pad2[0x16b8-0x13ae];
    Settings *data;
    byte pad3[0x2274-0x16c0];
    int variant;
};
struct Entry
{
    Weapon *entity;
    unsigned serial;
    byte pad[20];
};
extern "C" Entry g_Entities_141F33F58[];
extern "C" Studio *GetStudio_1405A7500(void*);
extern "C" void UpdateStudio_1407CA870(void*);
extern "C" bool UseVariant_140A5C6F0(Weapon*);

struct ViewModel
{
    struct Table
    {
        void *pad[11];
        void *(*GetModel)(ViewModel*);
    } *vt;
    byte pad[0xe40-8];
    int body;
    byte pad2[0x10d0-0xe44];
    Studio *studio;
    byte pad3[0x16cc-0x10d8];
    bool hidden;
    byte pad4[0x1ab4-0x16cd];
    unsigned weapon;
    byte pad5[0x1af4-0x1ab8];
    int weaponGroup, attachmentGroup, attachment, visibilityGroup;
    int baseGroup, variantGroup, extraGroup;

    FORCEINLINE Studio *GetStudio()
    {
        if (!studio && vt->GetModel(this))
            UpdateStudio_1407CA870((byte*)this - 16);
        return studio;
    }
};
static FORCEINLINE Weapon *Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry &entry = g_Entities_141F33F58[(u16)handle];
    return entry.serial == handle >> 16 ? entry.entity : nullptr;
}

// @decomp va=0x14062b3d0 symbol=ViewModelBody_14062B3D0 status=cleaned name=C_BaseViewModel::vfunc_13 subsys=client_entities
extern "C" int ViewModelBody_14062B3D0(ViewModel *self)
{
    Weapon *weapon = Resolve(self->weapon);
    if (self->variantGroup >= 0 && weapon && UseVariant_140A5C6F0(weapon))
    {
        Studio *studio = GetStudio_1405A7500((byte*)self - 16);
        int body = 0;
        if (self->baseGroup >= 0)
            body = studio->header->Part(self->baseGroup).base;
        if (self->attachmentGroup >= 0)
            studio->Set(body,self->attachmentGroup,0);
        if (self->visibilityGroup >= 0)
            studio->Set(body,self->visibilityGroup,0);
        if (self->extraGroup >= 0)
            studio->Set(body,self->extraGroup,1);
        if (self->weaponGroup >= 0)
        {
            int valueInput = weapon->data->alternate;
            unsigned valueBits;
            _addcarry_u32(0, static_cast<unsigned>(valueInput), 0, &valueBits);
            int value = static_cast<int>(valueBits);
            studio->Set(body,self->weaponGroup,value <= 0 ? 0 : value);
        }
        studio->Set(body,self->variantGroup,weapon->variant);
        return body;
    }

    int body = PointerOps::ThroughCarry(self)->body;
    unsigned __int64 selfValue;
    _addcarry_u64(0, reinterpret_cast<unsigned __int64>(self), 0, &selfValue);
    self = reinterpret_cast<ViewModel *>(selfValue);
    if (self->weaponGroup >= 0 && weapon)
    {
        int value = weapon->alternate ? weapon->data->alternate : weapon->data->normal;
        int group = value > 0 ? value : 0;
        Studio *studio = GetStudio_1405A7500((byte*)self - 16);
        studio->Set(body,self->weaponGroup,group);
    }
    if (PointerOps::ThroughSimd(self)->attachmentGroup >= 0)
    {
        int value = weapon && weapon->alternate ? 0 : PointerOps::ThroughCarry(self)->attachment;
        int attachment = value > 0 ? value : 0;
        Studio *studio = self->GetStudio();
        studio->Set(body,self->attachmentGroup,attachment);
    }
    if (PointerOps::ThroughSimd(self)->visibilityGroup >= 0)
    {
        Studio *studio = self->GetStudio();
        u64 groupBits;
        _addcarry_u64(0, s64(self->visibilityGroup), 0, &groupBits);
        const s64 group = static_cast<s64>(groupBits);
        auto* hdr = studio->header;
        const auto* partBase = reinterpret_cast<const byte*>(hdr) + hdr->bodyPartOffset;
        const auto& part = reinterpret_cast<const BodyPart*>(partBase)[group];
        const int current = (body / part.base) % part.count;
        int shown = PointerOps::ThroughCarry(self)->hidden ? 0 : 1;
        body += (shown - current) * part.base;
    }
    return body;
}
}
