#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Parameter
{
    u16 id, offset;
    u8 type;
    signed char flags;
};
struct Parent
{
    struct Methods
    {
        void* reserved[5];
        int (*Width)(Parent*);
        int (*Height)(Parent*);
        void* pad[5];
        void (*AddRef)(Parent*);
        void (*Release)(Parent*);
    }* methods;
};
struct MaterialSystem
{
    struct Methods
    {
        void* reserved[103];
        Parent* (*Find)(MaterialSystem*, const char*, bool, int, bool, void*);
    }* methods;
};
struct Material
{
    struct Methods
    {
        const char* (*Name)(Material*);
    }* methods;
    Parent* parent;
    byte unused[8];
    float x, y, width, height, sizeX, sizeY;
    byte pad[16];
    Parameter* parameters;
    u8* data[2];
    u16 count;
};
extern "C" u16 Lookup_1403DB220(const char*);
extern "C" const u8 g_Compatible_14130A0D0[10][10];
extern "C" const char* Convert_1403DD040(Parameter*, byte*);
extern "C" int g_Missing_1696A9FBC;
extern "C" MaterialSystem g_Materials_1635A6540;
extern "C" void Error_140464C60(const char*, ...);
extern "C" int Scan_1401DBD60(const char*, const char*, ...);

static FORCEINLINE short Find(Material* self, const char* name, bool required = false)
{
    u16 id = Lookup_1403DB220(name);
    if (id != 0xffff)
    {
        for (size_t i = 0; i < self->count; ++i)
        {
            Parameter& parameter = self->parameters[i];
            if (parameter.id != id)
                continue;
            if (g_Compatible_14130A0D0[7][self->parameters[i].type])
                return short(i);
            return -1;
        }
    }
    if (required)
        ++g_Missing_1696A9FBC;
    return -1;
}

static FORCEINLINE const char* String(Material* self, short index)
{
    Parameter* parameter = &self->parameters[index];
    byte* data = self->data[0] + parameter->offset;
    if (parameter->type == 7)
        return *reinterpret_cast<const char**>(data);
    return Convert_1403DD040(parameter, data);
}
}

// @decomp va=0x1403b6090 symbol=SubRect_Load_1403B6090 status=cleaned name=SubRect_Load subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void SubRect_Load_1403B6090(Material* selfInput, bool complain)
{
    u64 selfBits;
    _addcarry_u64(0, reinterpret_cast<u64>(selfInput), 0, &selfBits);
    Material* self = reinterpret_cast<Material*>(selfBits);
    short index = Find(self, "$Material", true);
    if (index == -1)
    {
        Error_140464C60("subrect material %s didn't specify \"$Material\"!\n", self->methods->Name(self));
        return;
    }
    const char* name = String(self, index);
    self = reinterpret_cast<Material*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self))));
    if (self->parent)
        self->parent->methods->Release(self->parent);
    self->parent = g_Materials_1635A6540.methods->Find(&g_Materials_1635A6540, name, complain, 7, true, nullptr);
    self->parent->methods->AddRef(self->parent);

    short pos = Find(self, "$Pos");
    if (pos != -1)
        Scan_1401DBD60(String(self, pos), "%f %f", &self->x, &self->y);
    short size = Find(self, "$Size");
    if (size != -1)
        Scan_1401DBD60(String(self, size), "%f %f", &self->sizeX, &self->sizeY);

    float scaleX = 1.0f / self->parent->methods->Width(self->parent);
    float scaleY = 1.0f / self->parent->methods->Height(self->parent);
    self->x = (self->x + 1.0f) * scaleX;
    self->y = (self->y + 1.0f) * scaleY;
    self->width = (self->sizeX - 2.0f) * scaleX;
    self->height = (self->sizeY - 2.0f) * scaleY;
}
