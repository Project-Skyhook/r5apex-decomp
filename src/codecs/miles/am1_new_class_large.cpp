// @decomp-ltcg
// Source Engine codecs/miles: Miles_NewClass implementation.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct Class;
struct State
{
    u8 reserved[0x4288];
    Class* head;
    u8 pad[0x1a0];
    int context;
};
struct Array
{
    int context;
    void* data;
    u64 size;
};
struct Class
{
    void** methods;
    u32 refs;
    void* weakRef;
    int context;
    u8 reserved[0xc];
    Class* next;
    Class* previous;
    State* state;
    RefCounted* members;
    Class* parent;
    Array defaults;
    Array methodsArray;
    Array metadata;
    Value attributes;
    void* typeTag;
    Value cached;
    void* releaseHook;
    bool locked;
    int numUserDataBytes;
};
static_assert(sizeof(Class) == 0xd0, "class size");
struct Heap;
struct Methods
{
    void* unused;
    Class* (*allocate)(Heap*, size_t);
};
struct Heap { Methods* methods; };

extern "C" Heap* Heap_14D40B538;
extern "C" Heap* GetHeap_140462930();
extern "C" u64 Bytes_14D4F3900[];
extern "C" u64 Total_14D4F38F8;
extern "C" void* ClassMethods_1415B6348[];
extern "C" void InitMetadata_140B241F0(Array*, int, Value*);
extern "C" void Miles_CopyPairs_141068890(Array*, const Array*);
extern "C" void Miles_CopyValues_1410675E0(Array*, const Array*);
extern "C" RefCounted* CloneTable_140B36FF0(RefCounted*);
extern "C" RefCounted* NewTable_140B1D370(State*, int, int);

static FORCEINLINE void InitializeClass(Class* result, Class* parent, State* state)
{
    const int context = state->context;
    Total_14D4F38F8 += sizeof(Class);
    Value empty;
    static_cast<volatile Value&>(empty).tag = 0x1000001;
    result->context = context;
    result->refs = 0;
    result->weakRef = nullptr;
    static_cast<volatile Class*>(result)->methods = ClassMethods_1415B6348;
    static_cast<volatile Class*>(result)->defaults.context = context;
    result->defaults.data = nullptr;
    result->defaults.size = 0;
    static_cast<volatile Class*>(result)->methodsArray.context = context;
    result->methodsArray.data = nullptr;
    result->methodsArray.size = 0;
    static_cast<volatile Class*>(result)->metadata.context = context;
    Array& metadata = result->metadata;
    metadata.data = nullptr;
    result->metadata.size = 0;
    result->attributes.tag = 0x1000001;
    result->attributes.object = nullptr;
    result->cached.tag = 0x1000001;
    result->cached.object = nullptr;
    result->parent = parent;
    result->typeTag = nullptr;
    result->releaseHook = nullptr;
    result->numUserDataBytes = 0;
    empty.object = nullptr;
    InitMetadata_140B241F0(&result->metadata, 19, &empty);

}
}

// @decomp va=0x1410611a0 symbol=Miles_NewClass_1410611A0 status=cleaned name=Miles_NewClass subsys=audio_and_miles
extern "C" DECOMP_NOINLINE Class* Miles_NewClass_1410611A0(State* state, Class* parent)
{
    Bytes_14D4F3900[state->context] += sizeof(Class);
    if (!Heap_14D40B538)
        Heap_14D40B538 = GetHeap_140462930();
    Class* result = Heap_14D40B538->methods->allocate(Heap_14D40B538, sizeof(Class));
    InitializeClass(result, parent, state);
    if (result->parent)
    {
        Miles_CopyPairs_141068890(&result->defaults, &parent->defaults);
        Miles_CopyPairs_141068890(&result->methodsArray, &parent->methodsArray);
        Miles_CopyValues_1410675E0(&result->metadata, &parent->metadata);
        ++result->parent->refs;
    }

    RefCounted* members = parent ? CloneTable_140B36FF0(parent->members)
                                 : NewTable_140B1D370(state, 0, state->context);
    result->members = members;
    _addcarry_u32(0, members->refs, 1, &members->refs);
    static_cast<volatile Class*>(result)->next = nullptr;
    result->locked = false;
    result->previous = nullptr;
    result->state = state;
    result->next = state->head;
    if (state->head)
        state->head->previous = result;
    state->head = result;
    return result;
}

