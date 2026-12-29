#include "tier0/platform.h"
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: CInput::Shutdown_All, CInput::CAM_IsThirdPerson, CInput::ClearStates.
// ---------------------------------------------------------------------------

namespace
{
struct Key
{
    byte reserved[0x28];
    Key* next;
};

struct Input
{
    void* methods;
    byte mouseInitialized;
    byte mouseActive;
    byte reserved0[6];
    Key* keys;
    void* mouseState;
    byte reserved1[0xf8 - 0x20];
    void* commandBuffer;
    byte reserved2[0xe48 - 0x100];
    void* mouseDevice;
    void* cursorCapture;
};

struct ClientService
{
    struct Methods
    {
        void* reserved[33];
        void* (*GetContext)(ClientService*, int);
        void* reserved1[7];
        void (*ResetCursorState)(ClientService*);
    }* methods;
};

struct InputSystem
{
    struct Methods
    {
        void* reserved0[8];
        void* (*CaptureCursor)(InputSystem*);
        void* reserved1[3];
        void (*SetContext)(InputSystem*, void*, void*);
        void* reserved2;
        void (*SetCursorPosition)(InputSystem*, void*, int, int);
    }* methods;
};

struct IMemAlloc
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(IMemAlloc*, void*);
    }* methods;
};

struct Engine
{
    struct Methods
    {
        void* reserved0[16];
        void (*GetScreenSize)(Engine*, int*, int*);
        int (*GetScreenYOffset)(Engine*);
        void* reserved1[289];
        bool (*CanCenterCursor)(Engine*);
    }* methods;
};

extern "C" Engine* g_Engine_14D415040;
extern "C" InputSystem* g_InputSystem_14D40B350;
extern "C" ClientService* g_ClientService_14D40B380;
extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateMemAlloc_140462930();
extern "C" void SizedDelete_14117FCF0(void*, size_t);
}

// @decomp va=0x140706020 symbol=ShutdownClientInput status=cleaned name=CInput::Shutdown_All subsys=client_entities
extern "C" DECOMP_NOINLINE void ShutdownClientInput(Input* input)
{
    u64 zero;
    _addcarry_u64(0, 0, 0, &zero);
    const byte inactive = static_cast<byte>(zero);
    if (input->mouseActive != inactive && input->mouseInitialized != inactive)
    {
        auto* system = g_InputSystem_14D40B350;
        input->mouseActive = inactive;
        auto* methods = system->methods;
        auto* context = g_ClientService_14D40B380->methods->GetContext(g_ClientService_14D40B380, zero + 1);
        methods->SetContext(g_InputSystem_14D40B350, input->mouseDevice, context);
        input->mouseState = reinterpret_cast<void*>(static_cast<uintptr_t>(zero));
    }

    for (Key* key = input->keys; key;)
    {
        Key* next = key->next;
        SizedDelete_14117FCF0(key, sizeof(Key));
        key = next;
    }
    auto* allocator = g_pMemAlloc_14D40B538;
    input->keys = reinterpret_cast<Key*>(static_cast<uintptr_t>(zero));
    _ReadWriteBarrier();
    void* commands = input->commandBuffer;
    if (!allocator)
        g_pMemAlloc_14D40B538 = allocator = CreateMemAlloc_140462930();
    allocator->methods->Free(allocator, commands);
    input->commandBuffer = reinterpret_cast<void*>(static_cast<uintptr_t>(zero));
}



// @decomp va=0x1407064c0 symbol=CenterClientCursor status=cleaned name=CInput::CAM_IsThirdPerson subsys=client_entities
extern "C" DECOMP_NOINLINE void CenterClientCursor(Input* input)
{
    if (!g_Engine_14D415040->methods->CanCenterCursor(g_Engine_14D415040))
        return;

    int width, height;
    g_Engine_14D415040->methods->GetScreenSize(g_Engine_14D415040, &width, &height);
    const int x = width >> 1;
    const int y = height >> 1;
    const int offset = g_Engine_14D415040->methods->GetScreenYOffset(g_Engine_14D415040);
    unsigned cursorY;
    _addcarry_u32(0, offset, y, &cursorY);
    g_InputSystem_14D40B350->methods->SetCursorPosition(g_InputSystem_14D40B350, input->mouseDevice, x, static_cast<int>(cursorY));
    g_ClientService_14D40B380->methods->ResetCursorState(g_ClientService_14D40B380);
}


// @decomp va=0x140706430 symbol=RestoreClientMouse status=cleaned name=CInput::ClearStates subsys=client_entities
extern "C" DECOMP_NOINLINE void RestoreClientMouse(Input* input, bool keepCapture)
{
    if (input->mouseActive && input->mouseInitialized)
    {
        auto* system = g_InputSystem_14D40B350;
        input->mouseActive = 0;
        auto* methods = system->methods;
        auto* context = g_ClientService_14D40B380->methods->GetContext(g_ClientService_14D40B380, 1);
        methods->SetContext(g_InputSystem_14D40B350, input->mouseDevice, context);

        if (!keepCapture)
            input->cursorCapture = g_InputSystem_14D40B350->methods->CaptureCursor(g_InputSystem_14D40B350);
        u64 zero;
        _addcarry_u64(0, 0, 0, &zero);
        input->mouseState = reinterpret_cast<void*>(zero);
    }
}
