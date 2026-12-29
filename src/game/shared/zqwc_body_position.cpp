// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include <intrin.h>
#include "tier0/platform.h"
namespace BodyPosition
{
template<class T> FORCEINLINE T& Field(byte* p,size_t n)
{
    return *reinterpret_cast<T*>(p+n);
}
struct Vector { float x,y,z; };
struct Matrix { float m[3][4]; };

static DECOMP_NOINLINE void Invalidate_140A816D0(byte* geom)
{
    byte* body = Field<byte*>(geom,0x70);
    if (body)
        Field<byte*>(body,0x38) = nullptr;
    while (byte* space = Field<byte*>(geom,0x30))
    {
        if ((Field<int>(geom,0x38)&0x41)==0x41)
            break;
        Field<int>(geom,0x38) |= 0x43;
        byte*& next = Field<byte*>(geom,0x20);
        byte**& prev = Field<byte**>(geom,0x28);
        if (next)
            Field<byte**>(next,0x28) = prev;
        *prev = next;
        byte*& first = Field<byte*>(space,0x2e98);
        next = first;
        prev = &first;
        if (first)
            Field<byte**>(first,0x28) = &next;
        first = geom;
        geom = space;
    }
    Field<int>(geom,0x38) |= 0x43;
}

static DECOMP_NOINLINE void Multiply_140A6FCF0(Matrix& out,const Matrix& a,const Matrix& b)
{
    for (int row = 0; row < 3; ++row)
    {
        float x = a.m[row][0], y = a.m[row][1], z = a.m[row][2];
        out.m[row][0] = x*b.m[0][0]+y*b.m[1][0]+z*b.m[2][0];
        out.m[row][1] = x*b.m[0][1]+y*b.m[1][1]+z*b.m[2][1];
        out.m[row][2] = x*b.m[0][2]+y*b.m[1][2]+z*b.m[2][2];
    }
}

FORCEINLINE void CopyPosition(byte* geom)
{
    Field<Vector*>(geom,0x88)->x = Field<Vector*>(geom,0x80)->x;
    Field<Vector*>(geom,0x88)->y = Field<Vector*>(geom,0x80)->y;
    Field<Vector*>(geom,0x88)->z = Field<Vector*>(geom,0x80)->z;
}

FORCEINLINE float Dot(const float* m,const Vector& v)
{
    return m[0]*v.x+m[1]*v.y+m[2]*v.z;
}

static DECOMP_NOINLINE void Transform_140A6FE90(byte* geom)
{
    byte* body = Field<byte*>(geom,0x70);
    if (!body || !Field<int>(body,0x50))
        CopyPosition(geom);
    byte*& offset = Field<byte*>(geom,0xc0);
    const Matrix& mat = *Field<Matrix*>(offset,0x90);
    Matrix m;
    m.m[0][0] = mat.m[0][0];
    m.m[0][1] = mat.m[0][1];
    m.m[0][2] = mat.m[0][2];
    m.m[1][0] = mat.m[1][0];
    m.m[1][1] = mat.m[1][1];
    m.m[1][2] = mat.m[1][2];
    m.m[2][0] = mat.m[2][0];
    m.m[2][1] = mat.m[2][1];
    m.m[2][2] = mat.m[2][2];

    const Vector& src = Field<Vector>(offset,0x80);
    Vector v = {src.x,src.y,src.z};
    _ReadWriteBarrier();
    Field<Vector*>(geom,0x80)->x = Dot(m.m[0],v)+Field<Vector*>(offset,0x98)->x;
    Field<Vector*>(geom,0x80)->y = Dot(m.m[1],v)+Field<Vector*>(offset,0x98)->y;
    Field<Vector*>(geom,0x80)->z = Dot(m.m[2],v)+Field<Vector*>(offset,0x98)->z;
    Multiply_140A6FCF0(*Field<Matrix*>(geom,0x78),*Field<Matrix*>(offset,0x90),Field<Matrix>(offset,0x50));
}

// @decomp va=0x140aa6020 symbol=SetBodyPosition_140AA6020 status=cleaned name=SetBodyPosition subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetBodyPosition_140AA6020(byte* body,float x,float y,float z,bool reset,bool update)
{
    Vector& position = Field<Vector>(body,0x90);
    position.x = x;
    position.y = y;
    position.z = z;
    Field<int>(body,0x50) = 0;
    if (reset)
        Field<float>(body,0xec) = 1.f;
    Vector& previous = Field<Vector>(body,0xa0);
    previous.x = x;
    previous.y = y;
    previous.z = z;
    if (update)
    {
        for (unsigned i=0; i<Field<unsigned>(body,0xd8); ++i)
        {
            byte* geom = Field<byte**>(body,0xd0)[i];
            Invalidate_140A816D0(geom);
            if (Field<byte*>(geom,0xc0))
            {
                Transform_140A6FE90(geom);
                CopyPosition(geom);
                const Vector& p = *Field<Vector*>(geom,0x80);
                float zPos = p.z;
                float yPos = p.y;
                Field<float>(geom,0x90) = p.x;
                Field<float>(geom,0x94) = yPos;
                Field<float>(geom,0x98) = zPos;
            }
            if (Field<int>(geom,0x10)==4)
            {
                const Vector& v = Field<Vector>(geom,0x2e90);
                float offx = v.x;
                const Matrix& m = *Field<Matrix*>(geom,0x78);
                const Vector& p = *Field<Vector*>(geom,0x80);
                Vector& center = Field<Vector>(geom,0x2e9c);
                center.x = m.m[0][0]*offx+m.m[0][1]*v.y+m.m[0][2]*v.z+p.x;
                center.y = m.m[1][0]*v.x+m.m[1][1]*v.y+m.m[1][2]*v.z+p.y;
                center.z = m.m[2][0]*v.x+m.m[2][1]*v.y+m.m[2][2]*v.z+p.z;
                const Vector tmp = {center.x,center.y,center.z};
                Field<float>(geom,0x90) = tmp.x;
                Field<float>(geom,0x94) = tmp.y;
                Field<float>(geom,0x98) = tmp.z;
            }
        }
    }
}
}


