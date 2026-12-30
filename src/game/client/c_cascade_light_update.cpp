// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace CascadeLight
{
struct Vector { float x,y,z; };
struct Matrix
{
    struct Row
    {
        __m128 data;
        float &operator[](int i) { return data.m128_f32[i]; }
    };
    Row m[4];
    void Ortho(double left, double right, double bottom, double top, double nearZ, double farZ)
    {
        m[0][0] = float(2.0 / (right - left));
        m[0][1] = m[0][2] = 0;
        m[0][3] = float((right + left) / (left - right));
        m[1][0] = 0;
        m[1][1] = float(2.0 / (top - bottom));
        m[1][2] = 0;
        m[1][3] = float((bottom + top) / (bottom - top));
        m[2][0] = m[2][1] = 0;
        m[2][2] = float(1.0 / (nearZ - farZ));
        m[2][3] = float(nearZ / (nearZ - farZ));
        _mm_store_ps(m[3].data.m128_f32, _mm_setr_ps(0,0,0,1));
    }
};
struct Light
{
    byte pad[0xa00];
    Vector direction;
    byte pad2[9];
    bool enabled;
    byte pad3[0xb20-0xa16];
    Vector origin;
    float extent;
};
struct Materials
{
    struct Table
    {
        void *pad[61];
        void (*Enable)(Materials*,bool);
        void *pad2[75];
        void (*SetMatrix)(Materials*,const Matrix&);
    } *vt;
};
struct Shadows
{
    struct Table
    {
        void *pad[6];
        void (*SetMatrix)(Shadows*,const Matrix&);
    } *vt;
};
extern "C"
{
    extern Materials *g_Materials_14D40B378;
    extern Shadows *g_Shadows_14D415040;
    void VectorAngles_14042C5D0(const Vector&,Vector&);
    void ViewMatrix_1404323E0(Matrix&,const Vector&,const Vector&);
    void MatrixMultiply_1404329B0(const Matrix&,const Matrix&,Matrix&);
    int BaseUpdate_14061B960(Light*,int,float,float);
}

// @decomp va=0x140633680 symbol=UpdateLight_140633680 status=cleaned name=C_CascadeLight::vfunc_9 subsys=client_entities
extern "C" int UpdateLight_140633680(Light *self,int type,float start,float delta)
{
    {
        g_Materials_14D40B378->vt->Enable(g_Materials_14D40B378,self->enabled);
        Matrix result;
        float extent = self->extent;
        if (extent > 0)
        {
            Vector angles;
            VectorAngles_14042C5D0(self->direction,angles);
            Matrix view;
            Matrix* matrix = &view;
            u64 address;
            _addcarry_u64(0, reinterpret_cast<u64>(matrix), 0, &address);
            matrix = reinterpret_cast<Matrix*>(address);
            const Vector* origin = &self->origin;
            const Vector* direction = &angles;
            ViewMatrix_1404323E0(*matrix, *origin, *direction);
            Matrix projection;
            projection.Ortho(0,extent,-extent,0,1,extent);
            MatrixMultiply_1404329B0(projection,view,result);
        }
        else
        {
            _mm_store_ps(result.m[0].data.m128_f32, _mm_setr_ps(1,0,0,0));
            _mm_store_ps(result.m[1].data.m128_f32, _mm_setr_ps(0,1,0,0));
            _mm_store_ps(result.m[2].data.m128_f32, _mm_setr_ps(0,0,1,0));
            _mm_store_ps(result.m[3].data.m128_f32, _mm_setr_ps(0,0,0,1));
        }

        g_Materials_14D40B378->vt->SetMatrix(g_Materials_14D40B378,result);
        g_Shadows_14D415040->vt->SetMatrix(g_Shadows_14D415040,result);
    }
    return BaseUpdate_14061B960(self,type,start,delta);
}
}
