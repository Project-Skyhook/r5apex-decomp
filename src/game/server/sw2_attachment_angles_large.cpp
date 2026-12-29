// Server VScript binding for attachment angles.
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;
extern "C" void ScriptError_1408DDB70(const char*, ...);
struct Vector { float x, y, z; };
struct Matrix { float m[3][4]; };
extern const char g_AttachmentError_1413B2F08[];
extern "C" bool GetAttachment_140CC8140(void*, int, Matrix*);
extern "C" void MatrixAngles_14042AAA0(const Matrix*, Vector*);

// @decomp va=0x140d247a0 symbol=SQ_AttachmentAngles_140D247A0 status=cleaned name=SQ_AttachmentAngles subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_AttachmentAngles_140D247A0(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    Value& arg = vm->args[1];
    int index = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    static Matrix transform;
    static Vector value;
    if (!GetAttachment_140CC8140(entity, index, &transform))
        ScriptError_1408DDB70(g_AttachmentError_1413B2F08, index);
    MatrixAngles_14042AAA0(&transform, &value);
    Value result;
    result.type = 0x40000;
    float* data = reinterpret_cast<float*>(&result);
    data[1] = value.x;
    data[2] = value.y;
    data[3] = value.z;
    return Push(vm, result);
}
