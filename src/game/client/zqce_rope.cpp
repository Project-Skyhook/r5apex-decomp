// Client entities: creates and configures a C_RopeKeyframe entity from KeyValues.
#include "tier0/platform.h"


namespace
{
struct KeyValues
{
    byte reserved[8];
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float real;
    } value;
    byte reserved2[0xc];
    signed char type;
};

extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" int ParseInteger_1411ADD80(const char*);
extern "C" int ParseWideInteger_1411ADD54(const wchar_t*);

static FORCEINLINE int ReadInt(KeyValues* value)
{
    switch (value->type)
    {
        case 1:
            return ParseInteger_1411ADD80(value->text);
        case 3:
            return static_cast<int>(value->value.real);
        case 5:
            return ParseWideInteger_1411ADD54(value->wideText);
        case 7:
            return 0;
        default:
            return value->value.integer;
    }
}

struct Attachment
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual int Lookup(const char*);
};
struct Entity
{
    byte pad[16];
    Attachment attachment;
};
struct Rope
{
    byte pad[0xb50];
    int flags;
    byte pad2[0xe1c - 0xb54];
    int length;
    byte pad3[0xc];
    int slack;
    float textureScale;
};
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" float GetFloat_140474A20(KeyValues*, const char*, float);
extern "C" Rope* CreateRope_1406C3470(Entity*, Entity*, int, int, float, const char*, int, int);
}

// @decomp va=0x1406c35b0 symbol=CreateRopeFromSettings_1406C35B0 status=cleaned name=C_RopeKeyframe::CreateFromKeyValues subsys=client_entities
extern "C" DECOMP_NOINLINE Rope* CreateRopeFromSettings_1406C35B0(Entity* owner, KeyValues* settings)
{
    KeyValues* value = FindKey_1404744E0(settings, "NumSegments", false);
    int segments = value ? ReadInt(value) : 0;
    Rope* rope = CreateRope_1406C3470(owner, owner,
        owner->attachment.Lookup(GetString_140474AE0(settings, "StartAttachment", "")),
        owner->attachment.Lookup(GetString_140474AE0(settings, "EndAttachment", "")),
        GetFloat_140474A20(settings, "Width", 0.5f),
        GetString_140474AE0(settings, "Material", ""), segments, 0);
    if (rope)
    {
        value = FindKey_1404744E0(settings, "Gravity", false);
        if (value && !ReadInt(value))
            rope->flags |= 0x100;
        value = FindKey_1404744E0(settings, "Length", false);
        rope->length = value ? ReadInt(value) : 0;
        rope->textureScale = GetFloat_140474A20(settings, "TextureScale", rope->textureScale);
        rope->flags |= 8;
        rope->slack = 0;
    }
    return rope;
}
