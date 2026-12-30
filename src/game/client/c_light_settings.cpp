// @decomp-flags /fp:precise
#include "game/shared/entity_key.h"

namespace
{
struct EntityData { const char* text; };

struct Light
{
    byte pad[0xa04];
    float origin[3], angles[3];
    float exponent, cone, distance, halfBrightFraction, innerCone;
    bool pbrFalloff;
    float specularIntensity;
    float brightness, red, green, blue;
    bool realtimeShadows;
    int shadowFilterSize;
    float shadowBias;
    int shadowUpres;
    float emitterRadius;
};

extern "C" void ParseVector_140C428D0(float*, int, const char*);
extern "C" int Atoi_1411ADD80(const char*);
extern "C" double Atof_1411B2F0C(const char*);
extern "C" int Scan_1401DBD60(const char*, const char*, ...);
extern "C" double Pow_1411C4120(double, double);
}

// @decomp va=0x1406db370 symbol=Spawn_1406DB370 status=cleaned name=ReadLightSettings subsys=client_entities
extern "C" DECOMP_NOINLINE void Spawn_1406DB370(Light* self, EntityData* data)
{
    char value[2048];
    char token[2048];

    if (EntityKey::GetKey(data->text, "origin", value, token))
        ParseVector_140C428D0(self->origin, 3, value);
    if (EntityKey::GetKey(data->text, "angles", value, token))
        ParseVector_140C428D0(self->angles, 3, value);
    if (EntityKey::GetKey(data->text, "_exponent", value, token))
        self->exponent = static_cast<float>(Atof_1411B2F0C(value));
    if (EntityKey::GetKey(data->text, "_cone", value, token))
        self->cone = static_cast<float>(Atof_1411B2F0C(value));
    if (EntityKey::GetKey(data->text, "_distance", value, token))
        self->distance = static_cast<float>(Atof_1411B2F0C(value));
    if (EntityKey::GetKey(data->text, "_half_bright_fraction", value, token))
        self->halfBrightFraction = static_cast<float>(Atof_1411B2F0C(value));
    if (EntityKey::GetKey(data->text, "_inner_cone", value, token))
        self->innerCone = static_cast<float>(Atof_1411B2F0C(value));
    if (EntityKey::GetKey(data->text, "_pbr_falloff", value, token))
        self->pbrFalloff = Atoi_1411ADD80(value) != 0;
    if (EntityKey::GetKey(data->text, "_specular_intensity", value, token))
        self->specularIntensity = static_cast<float>(Atof_1411B2F0C(value));
    if (EntityKey::GetKey(data->text, "realtime_shadows", value, token))
        self->realtimeShadows = Atoi_1411ADD80(value) != 0;
    if (EntityKey::GetKey(data->text, "shadow_filter_size", value, token))
        self->shadowFilterSize = Atoi_1411ADD80(value);
    if (EntityKey::GetKey(data->text, "shadow_bias", value, token))
        self->shadowBias = static_cast<float>(Atof_1411B2F0C(value));
    if (EntityKey::GetKey(data->text, "shadow_upres", value, token))
        self->shadowUpres = Atoi_1411ADD80(value);
    if (EntityKey::GetKey(data->text, "_emitter_radius", value, token))
        self->emitterRadius = static_cast<float>(Atoi_1411ADD80(value));
    if (EntityKey::GetKey(data->text, "_light", value, token))
    {
        int r, g, b, intensity;
        Scan_1401DBD60(value, "%d %d %d %d", &r, &g, &b, &intensity);
        self->red = static_cast<float>(Pow_1411C4120(r / 255.f, 1.0 / 2.2f));
        self->green = static_cast<float>(Pow_1411C4120(g / 255.f, 1.0 / 2.2f));
        self->blue = static_cast<float>(Pow_1411C4120(b / 255.f, 1.0 / 2.2f));
        self->brightness = intensity / 255.f;
    }
}
