#include "tier0/platform.h"

namespace PathNormalize
{

extern "C" char g_PathBuf_16A184820[];

// Normalizes g_PathBuf in place: converts slashes to '\', collapses duplicates, and resolves ".." segments.
// @decomp va=0x140436280 symbol=NormalizePathGlobal_140436280 status=cleaned name=NormalizePathGlobal subsys=rendering
extern "C" char* NormalizePathGlobal_140436280()
{
    size_t out = 0;
    size_t in = 0;
    while (g_PathBuf_16A184820[in])
    {
        char c = g_PathBuf_16A184820[in];
        if (c == '\\' || c == '/')
        {
            if (g_PathBuf_16A184820[in + 1] == '.' && g_PathBuf_16A184820[in + 2] == '.' &&
                (g_PathBuf_16A184820[in + 3] == '\\' || g_PathBuf_16A184820[in + 3] == '/' || g_PathBuf_16A184820[in + 3] == '\0'))
            {
                if (out == 0)
                {
                    g_PathBuf_16A184820[0] = '\0';
                    return nullptr;
                }
                do
                {
                    --out;
                } while (out != 0 && g_PathBuf_16A184820[out] != '\\');
                in += 2;
            }
            else
            {
                g_PathBuf_16A184820[out++] = '\\';
                if (in != 0)
                {
                    while (g_PathBuf_16A184820[in + 1] == '\\' || g_PathBuf_16A184820[in + 1] == '/')
                        ++in;
                }
            }
        }
        else
        {
            g_PathBuf_16A184820[out++] = c;
        }
        ++in;
    }
    g_PathBuf_16A184820[out] = '\0';
    return g_PathBuf_16A184820;
}

} // namespace PathNormalize
