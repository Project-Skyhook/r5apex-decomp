#include "game/server/entity_handle_lookup.h"
#include <intrin.h>

namespace
{
struct Entity;
struct Position
{
    float x;
    float y;
    float z;
};
struct Methods
{
    void* reserved[0x250 / sizeof(void*)];
    Entity* (*playbackEntity)(Entity*);
    void* padding[(0x560 - 0x258) / sizeof(void*)];
    void (*position)(Entity*, Position*);
};
struct Entity
{
    Methods* methods;
    byte reserved[0x11e8];
    u32 audioOwner;
};
struct SoundDefinition;
struct __declspec(align(16)) StopParameters
{
    void** methods;
    u16 flags;
    byte reserved[6];
    __m128i controls;
    u64 capacity;
    u32 count;
    byte padding[4];
    u16 channels;
    byte gap[6];
    bool invalid;
};
extern "C" void* StopParametersMethods_1415B3F68[];
extern "C" void Warning_1408DDB70(const char*);
extern "C" SoundDefinition* FindSoundDefinition_14103E210(const char*, u64*, float*);
extern "C" void InitStopParameters_14103E3D0(StopParameters*, const Position*, SoundDefinition*);
extern "C" void StopEvent_14103DA70(u64, Entity*, float, StopParameters*);
extern "C" void ReleaseStopParameters_140E012D0(StopParameters*);
}

// @decomp va=0x141041ee0 symbol=Miles_StopSoundOnEntity_141041EE0 status=cleaned name=Miles_StopSoundOnEntity subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_StopSoundOnEntity_141041EE0(Entity* entity, const char* sound)
{
    if (!entity)
    {
        Warning_1408DDB70("StopSoundOnEntity - null entity");
        return;
    }

    Entity* source = entity;
    Entity* playback = entity->methods->playbackEntity(entity);
    if (playback && playback->audioOwner != 0xffffffff)
    {
        const u32 owner = playback->audioOwner;
        const auto& slot = ServerHandles::g_EntInfoList_14241F1A8[static_cast<u16>(owner)];
        if (slot.serial == owner >> 16 && slot.entity)
            source = reinterpret_cast<Entity*>(slot.entity);
    }

    Position position;
    source->methods->position(source, &position);

    struct
    {
        StopParameters parameters;
        u64 event;
        float duration;
    } output;
    StopParameters& parameters = output.parameters;
    parameters.capacity = 0;
    parameters.flags = 0;
    parameters.count = 0;
    parameters.channels = 0;
    parameters.methods = StopParametersMethods_1415B3F68;
    parameters.controls = _mm_setzero_si128();
    output.duration = _mm_cvtss_f32(_mm_castsi128_ps(parameters.controls));
    SoundDefinition* definitionInput = FindSoundDefinition_14103E210(sound, &output.event, &output.duration);
    const u64 definitionBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(definitionInput)));
    SoundDefinition* definition = reinterpret_cast<SoundDefinition*>(definitionBits);
    InitStopParameters_14103E3D0(reinterpret_cast<StopParameters*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(&parameters)))), &position, definition);
    if (!parameters.invalid)
        StopEvent_14103DA70(output.event, entity, output.duration, &parameters);
    ReleaseStopParameters_140E012D0(&parameters);
}
