#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

extern "C" void* Move_14119E100(void*, const void*, size_t);

static FORCEINLINE s64 CaptureLength(s64 value)
{
    u64 bits;
    _addcarry_u64(0, static_cast<u64>(value), 0, &bits);
    return static_cast<s64>(bits);
}

// @decomp va=0x140512070 size=247 status=cleaned subsys=vgui_and_input symbol=SplitVGuiPath_140512070
extern "C" DECOMP_NOINLINE bool SplitVGuiPath_140512070(const char* path, char* outDir, char* outFile)
{
    const s64 len = CaptureLength(static_cast<s64>(strlen(path)));
    if (len <= 0)
        return false;

    s64 split = -1;
    for (s64 i = len - 1; i >= 0; --i)
    {
        if (path[i] == '\\')
            break;
        split = i;
    }
    if (split == -1)
        return false;

    s64 pathLen = static_cast<s64>(strlen(path));
    s64 dirLen = (pathLen + 1 <= split + 1) ? pathLen : split;
    Move_14119E100(outDir, path, static_cast<size_t>(dirLen));
    outDir[dirLen] = '\0';

    const char* filePart = path + split;
    s64 rem = len - split;
    s64 fileLen = static_cast<s64>(strlen(filePart));
    const s64 lengthBound = CaptureLength(rem + 1);
    const s64 fileBound = CaptureLength(fileLen + 1);
    s64 copyLen = fileBound <= lengthBound ? fileLen : rem;
    Move_14119E100(outFile, filePart, static_cast<size_t>(copyLen));
    outFile[copyLen] = '\0';
    return true;
}
