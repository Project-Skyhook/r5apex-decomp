// Client entities: initializes a client entity instance and assigns its vtables.
extern "C" void BaseEntityInit_1406161B0(void*);
extern "C" void* g_ClientEntity_14D4D9660;
extern "C" void* g_vtable_14144C030[];
extern "C" void* g_vtable_141446278[];
extern "C" void* g_vtable_141448FD8[];
extern "C" void* g_vtable_1414490A0[];
extern "C" void* g_vtable_14144C9D8[];

// @decomp va=0x14082ae80 symbol=ClientEntityInit_14082AE80 status=cleaned subsys=client_entities
extern "C" void* ClientEntityInit_14082AE80(void** __restrict self)
{
    BaseEntityInit_1406161B0(self);

    self[0] = g_vtable_14144C030;
    self[2] = g_vtable_141446278;
    self[3] = g_vtable_141448FD8;
    self[4] = g_vtable_1414490A0;
    self[5] = g_vtable_14144C9D8;

    g_ClientEntity_14D4D9660 = self;
    return self;
}


