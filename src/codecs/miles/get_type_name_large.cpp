// Source Engine vscript (codecs/miles): maps script object type tags to type name strings.
// @decomp va=0x1410665d0 symbol=Miles_GetTypeName_1410665D0 status=cleaned name=Miles_GetTypeName subsys=audio_and_miles
extern "C" __declspec(noinline) const char* Miles_GetTypeName_1410665D0(int type)
{
    switch (type)
    {
    case 0x00000800: return "userpointer";
    case 0x01000001: return "null";
    case 0x01000008: return "bool";
    case 0x05000002: return "int";
    case 0x05000004: return "float";
    case 0x08000010: return "string";
    case 0x08000040: return "array";
    case 0x08000100: return "closure";
    case 0x08000200: return "nativeclosure";
    case 0x08001000: return "thread";
    case 0x08004000: return "class";
    case 0x08010000: return "weakref";
    case 0x0a000020: return "table";
    case 0x0a000080: return "userdata";
    case 0x0a008000: return "instance";
    case 0x0a400000: return "entity";
    default: return "unknown";
    }
}
