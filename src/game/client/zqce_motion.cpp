// Client UI: vector interpolation, easing curves, and opacity sampling helpers.
struct ClientVector { float x, y, z; };

// @decomp va=0x1406b4d20 symbol=ClientLinearVector status=cleaned subsys=client_entities
extern "C" ClientVector ClientLinearVector(const ClientVector& start, const ClientVector& delta, float time, float duration)
{
    float t = time / duration;
    return { t * delta.x + start.x, t * delta.y + start.y, t * delta.z + start.z };
}

// @decomp va=0x1406b5b00 symbol=ClientCubicEaseOut status=cleaned subsys=client_entities
extern "C" float ClientCubicEaseOut(float start, float delta, float time, float duration)
{
    float t = time / duration - 1.f;
    return (t*t*t + 1.f) * delta + start;
}

// @decomp va=0x1406b5b90 symbol=ClientEaseInBack status=cleaned subsys=client_entities
extern "C" float ClientEaseInBack(float start, float delta, float time, float duration)
{
    float t = time / duration;
    return t*t * (2.70158f*t - 1.70158f) * delta + start;
}


// @decomp va=0x140736ce0 symbol=ClientSampleOpacity status=cleaned subsys=client_entities
extern "C" float ClientSampleOpacity(void*, const unsigned char* state)
{
    float duration = *reinterpret_cast<const float*>(state + 0x38);
    float time = *reinterpret_cast<const float*>(state + 0x3c);
    float start = state[0x45], end = state[0x46];
    return start + (time / duration) * (end - start);
}

