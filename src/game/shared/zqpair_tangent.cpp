// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

// Source Engine game/shared: zipline control point tangents.
namespace
{
struct Vector
{
    float x, y, z;
    FORCEINLINE Vector operator-(const Vector& v) const
    {
        return {x - v.x, y - v.y, z - v.z};
    }
    FORCEINLINE bool operator==(const Vector& v) const
    {
        return x == v.x && y == v.y && z == v.z;
    }
};
struct Node
{
    void** table;
    template <int offset, class T> FORCEINLINE T& At()
    {
        return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);
    }
    template <bool alternateLayout> FORCEINLINE Node* Config()
    {
        return reinterpret_cast<Node* (*)(Node*)>(table[(alternateLayout ? 0x270 : 0x570) / 8])(this);
    }
    template <bool alternateLayout> FORCEINLINE bool Curved()
    {
        return Config<alternateLayout>()->At<alternateLayout ? 0xb1c : 0xa0c, bool>();
    }
    template <bool alternateLayout> FORCEINLINE const Vector& Position()
    {
        return At<alternateLayout ? 0x554 : 0x158, Vector>();
    }
};
extern "C" Node* WeaponField_FindFirst(Node*);
extern "C" Node* Zipline_WalkChainA_Sv_140fea010(Node*);
extern "C" Node* WeaponField_FindSecond(Node*);
extern "C" Node* Zipline_WalkChainB_Sv_140fea100(Node*);
extern "C" bool FindCurve_140FE9800(const Vector&, const Vector&, const Vector&, const Vector&, Vector&,
                                    Vector&, float&, float&);
extern "C" Vector RotateAroundAxis_140FE95A0(Vector, const Vector&, float);
template <bool alternateLayout> static FORCEINLINE Node* Forward(Node* n)
{
    return (alternateLayout ? Zipline_WalkChainA_Sv_140fea010 : WeaponField_FindFirst)(n);
}
template <bool alternateLayout> static FORCEINLINE Node* Back(Node* n)
{
    return (alternateLayout ? Zipline_WalkChainB_Sv_140fea100 : WeaponField_FindSecond)(n);
}

static FORCEINLINE bool Curve(const Vector& a, const Vector& b, Vector following, Vector next, Vector& center,
                              Vector& axis, float& radius, float& angle)
{
    return FindCurve_140FE9800(a, b, next, following, center, axis, radius, angle);
}
template <bool alternateLayout, bool previous>
static FORCEINLINE void Resolve(Vector current, Vector prior, Node* next, Node* after, Vector& fallback)
{
    if (prior == current)
        return;
    Vector bend = current;
    Vector c = next->Position<alternateLayout>();
    Vector d = after->Position<alternateLayout>();
    Vector center, axis;
    float radius, angle;
    if (!Curve(prior, current, d, c, center, axis, radius, angle))
        return;
    // Rotate the radius through a quarter turn to get the tangent.
    Vector result = RotateAroundAxis_140FE95A0(bend - center, axis, 1.57079632679f);
    if (previous)
        result = RotateAroundAxis_140FE95A0(result, axis, angle);
    fallback = result;
}
template <bool alternateLayout, bool previous> static FORCEINLINE void Tangent(Node* n, Vector& fallback)
{
    if (!n || !n->Curved<alternateLayout>())
        return;
    Node* prior = n;
    if (Node* prev = Back<alternateLayout>(n))
        prior = prev;
    Node* next = Forward<alternateLayout>(n);
    if (!next)
        return;
    Node* following = Forward<alternateLayout>(next);
    Node* after = following ? following : next;
    Resolve<alternateLayout, previous>(n->Position<alternateLayout>(), prior->Position<alternateLayout>(),
                                       next, after, fallback);
}

} // namespace

// @decomp va=0x140a23740 symbol=Tangent_140A23740 status=cleaned name=ZiplineTangent_140A23740 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vector Tangent_140A23740(Node* n)
{
    constexpr bool alternateLayout = false;
    int mode;
    if (n->Curved<alternateLayout>())
        mode = 2;
    else
    {
        Node* prev = Back<alternateLayout>(n);
        if (prev && prev->Curved<alternateLayout>())
            mode = 1;
        else
            mode = n->Config<alternateLayout>()->At<alternateLayout ? 0xb18 : 0xa08, int>();
    }
    Node* prior = n;
    if (Node* prev = Back<alternateLayout>(n))
        prior = prev;
    Node* next = Forward<alternateLayout>(n);
    if (next)
    {
        Forward<alternateLayout>(next);
        Vector a = prior->Position<alternateLayout>();
        Vector b = n->Position<alternateLayout>();
        Vector c = next->Position<alternateLayout>();
        Vector result;
        if (mode == 1)
        {
            result = b - a;
            Tangent<alternateLayout, true>(Back<alternateLayout>(n), result);
        }
        else if (mode == 2)
        {
            result = c - b;
            Tangent<alternateLayout, false>(n, result);
        }
        else
            result = c - a;
        return result;
    }
    return {0, 0, 0};
}

// @decomp va=0x140fea1f0 symbol=Tangent_140FEA1F0 status=cleaned name=ZiplineTangent_140FEA1F0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vector Tangent_140FEA1F0(Node* n)
{
    constexpr bool alternateLayout = true;
    int mode;
    if (n->Curved<alternateLayout>())
        mode = 2;
    else
    {
        Node* prev = Back<alternateLayout>(n);
        if (prev && prev->Curved<alternateLayout>())
            mode = 1;
        else
            mode = n->Config<alternateLayout>()->At<alternateLayout ? 0xb18 : 0xa08, int>();
    }
    Node* prior = n;
    if (Node* prev = Back<alternateLayout>(n))
        prior = prev;
    Node* next = Forward<alternateLayout>(n);
    if (next)
    {
        Forward<alternateLayout>(next);
        Vector a = prior->Position<alternateLayout>();
        Vector b = n->Position<alternateLayout>();
        Vector c = next->Position<alternateLayout>();
        Vector result;
        if (mode == 1)
        {
            result = b - a;
            Tangent<alternateLayout, true>(Back<alternateLayout>(n), result);
        }
        else if (mode == 2)
        {
            result = c - b;
            Tangent<alternateLayout, false>(n, result);
        }
        else
            result = c - a;
        return result;
    }
    return {0, 0, 0};
}
