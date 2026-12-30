#include "game/shared/entity_key.h"

namespace
{
struct EntityData { const char* text; };
struct Entity { byte pad[0xa80]; void* model; int index; };
struct Models
{
    struct Methods { void* pad[28]; void* (*GetModel)(Models*, int); }* methods;
};
extern "C" Models* g_Models_14D413E20;
extern "C" int Scan_1401DBD60(const char*, const char*, ...);
extern "C" void* Resolve_1402EC0C0(void*, bool);
}

// Brush entities require a model key.
// @decomp va=0x1406da5f0 symbol=ReadBrushModel_1406DA5F0 status=cleaned name=ReadBrushModel subsys=client_entities
extern "C" DECOMP_NOINLINE void ReadBrushModel_1406DA5F0(Entity* self, EntityData* data)
{
    char value[2048];
    char token[2048];
    EntityKey::GetKey(data->text, "model", value, token);
    Scan_1401DBD60(value, "*%d", &self->index);
    self->model = Resolve_1402EC0C0(g_Models_14D413E20->methods->GetModel(g_Models_14D413E20, self->index), true);
}
