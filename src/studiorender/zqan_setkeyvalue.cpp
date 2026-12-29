#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Vector { float x, y, z; };
struct Value
{
    union
    {
        const char* text;
        float scalar;
        int integer;
        bool boolean;
    };
    float third;
    short flags, type;
};
struct Entity
{
    struct Methods
    {
        void* prefix[0xe8 / 8];
        bool (*SetKeyValue)(Entity*, const char*, const char*);
    }* methods;
};
extern "C" int Strcmp_1411C3A50(const char*, const char*);
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" const char* TypeName_140716240(int);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
}

// @decomp va=0x1407d6230 symbol=SetKeyValue_1407D6230 status=cleaned name=SetKeyValue subsys=animation
extern "C" DECOMP_NOINLINE bool SetKeyValue_1407D6230(Entity* self, const char* key, const Value& value)
{
    if (strcmp(key, "model") == 0)
    {
        Warning_1408DDB70("Use \"SetValueForModelKey( model )\" instead of \"kv.model = model\"\n");
        return false;
    }
    if (strcmp(key, "texture") == 0)
    {
        Warning_1408DDB70("Use \"SetValueForTextureKey( texture )\" instead of \"kv.texture = texture\"\n");
        return false;
    }
    if (Strcmp_1411C3A50(key, "effect_name") == 0)
    {
        Warning_1408DDB70("Use \"SetValueForEffectNameKey( effect_name )\" instead of \"kv.effect_name = effect_name\"\n");
        return false;
    }
    char buffer[256];

    switch (value.type)
    {
    case 1:
        Format_14047CBE0(buffer, sizeof(buffer), "%f", value.scalar);
        break;
    case 3:
    {
        Vector v = *reinterpret_cast<const Vector*>(&value);
        Format_14047CBE0(buffer, sizeof(buffer), "%f %f %f", v.x, v.y, v.z);
        break;
    }
    case 5:
        Format_14047CBE0(buffer, sizeof(buffer), "%d", value.integer);
        break;
    case 6:
        Format_14047CBE0(buffer, sizeof(buffer), value.boolean ? "1" : "0");
        break;
    case 34:
        return self->methods->SetKeyValue(self, key, value.text);
    default:
        Warning_1408DDB70("Tried to set field kv.%s to unsupported value type \"%s\"", key, TypeName_140716240(value.type));
        return false;
    }
    return self->methods->SetKeyValue(self, key, buffer);
}
