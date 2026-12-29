#include <intrin.h>
#include "tier0/platform.h"

#include <cstdarg>
#include <cstring>

// ============================================================================
// Source Engine FileSystem (CBaseFileSystem, CStdioFile, CWin32ReadOnlyFile,
// CFileSystem_Stdio, CZip)
// ============================================================================

extern "C" int crt_fclose(void* f);
extern "C" int crt_fseeki64(void* f, int64 offset, int origin);
extern "C" int64 crt_ftelli64(void* f);
extern "C" int crt_feof(void* f);
extern "C" int crt_ferror(void* f);
extern "C" int crt_fflush(void* f);
extern "C" char* crt_fgets(char* buf, int maxCount, void* f);
extern "C" size_t crt_fread(void* dst, size_t elemSize, size_t count, void* f);
extern "C" size_t crt_fwrite(const void* src, size_t elemSize, size_t count, void* f);
extern "C" int crt_setvbuf(void* f, char* buf, int mode, size_t size);
extern "C" int crt_fileno(void* f);
extern "C" int crt_setmode(int fd, int mode);
extern "C" int crt_stat64i32(const char* path, void* st);
extern "C" uint64* crt_local_stdio_printf_options();
extern "C" int crt_stdio_common_vfprintf(uint64 options, void* f, const char* fmt, void* locale, va_list args);
extern "C" int32 crt_ftell(void* f);
extern "C" char* crt_strchr(const char* s, int c);
extern "C" char* crt_strlwr(char* s);
extern "C" char* crt_strncpy(char* dst, const char* src, size_t n);
extern "C" const char* crt_strstr(const char* s, const char* sub);

extern "C" void Error(const char* fmt, ...);
extern "C" int Q_snprintf(char* dst, int maxLen, const char* fmt, ...);
extern "C" const char* Q_stristr(const char* s, const char* sub);
extern "C" void CUtlBuffer_Put(void* buf, const void* src, int size);
extern "C" int CBaseFileSystem_ReadEx(void* self, void* pOutput, int64 sizeDest, int64 size, void* file);
extern "C" void CZipFile_SaveToStream(void* zipFile, void* stream);
extern "C" void CZipFile_Reset(void* zipFile);
extern "C" bool CZipFile_ParseFromDisk(void* zipFile, const char* path);
extern "C" bool CZipFile_ParseFromBuffer(void* zipFile, void* buf, int size);
extern "C" int CBaseFileSystem_GetMountedVPKHandle_Call(void* self, const char* path);
extern "C" void CBaseFileSystem_RemoveVPKByPath(void* self, const char* path);
extern "C" bool FileCache_Load(const char* path, void* outBuf);
extern "C" void VPK_SplitPath(const char* inPath, char* dir, char* name, char* ext);
extern "C" void* VPK_LookupEntry(void* self, const char* fullName);

extern "C" __declspec(dllimport) int FindNextFileA(void* hFind, void* lpFindData);
extern "C" __declspec(dllimport) void* FindFirstFileExA(const char* lpFileName, int fInfoLevelId, void* lpFindFileData, int fSearchOp, void* lpSearchFilter, uint32 dwAdditionalFlags);
extern "C" __declspec(dllimport) int CloseHandle(void* hObject);
extern "C" __declspec(dllimport) int WriteFile(void* hFile, const void* lpBuf, uint32 nBytes, uint32* lpWritten, void* lpOverlapped);
extern "C" __declspec(dllimport) uint32 SetFilePointer(void* hFile, int32 lDistLow, int32* lpDistHigh, uint32 dwMoveMethod);
extern "C" __declspec(dllimport) uint32 GetLastError();

extern "C" void* g_CBufferStream_vftable;
extern "C" void* g_CFileStream_vftable;
extern "C" void operator_delete_sized(void* ptr, size_t size);
extern "C" void* g_CStdFilesystemFile_vftable;

extern "C" bool g_bFileCacheEnabled;

struct VTableHolder
{
    void* vtable;
};

// ============================================================================
// Interfaces & Structures
// ============================================================================

class CStdFilesystemFile
{
public:
    virtual ~CStdFilesystemFile() = 0; // +0x00
    virtual void v1() = 0;             // +0x08
    virtual void FS_fclose() = 0;      // +0x10
    virtual void v3() = 0;             // +0x18
    virtual void v4() = 0;             // +0x20
    virtual int  FS_feof() = 0;        // +0x28
    virtual int64 FS_fread(void* dst, int64 destSize, int64 size) = 0; // +0x30
};

struct CStdioFile
{
    void* vtable;  // +0x00
    void* m_pFile; // +0x08
};

struct CWin32ReadOnlyFile
{
    CStdFilesystemFile* AsBase() { return reinterpret_cast<CStdFilesystemFile*>(this); }
    void* vtable;        // +0x00
    int64 m_nPos;        // +0x08
    int64 m_nSize;       // +0x10
    void* m_hFileUnbuf;  // +0x18
    void* m_hFileBuf;    // +0x20
};

struct CUtlBufferView
{
    uint8 m_pad00[0x20];
    int64 m_Put; // +0x20
};

struct CBufferStream
{
    void*           vtable;   // +0x00
    CUtlBufferView* m_pBuf;   // +0x08
};

struct CFileStream
{
    void* vtable;   // +0x00
    void* m_pFile;  // +0x08
    void* m_hFile;  // +0x10
};

struct VPKMountEntry
{
    uint8 m_pad00[5];
    char  m_szPath[1]; // +0x05
};

struct CBaseFileSystemState
{
    uint8           m_pad00[0x248];
    void*           m_pVPKDir;        // +0x248
    uint8           m_pad250[0x48];
    VPKMountEntry** m_pMountedVPKs;   // +0x298
    uint8           m_pad2A0[0x10];
    int32           m_nMountedVPKs;   // +0x2B0

    DECOMP_NOINLINE struct VPKFileHandle LoadFromVPK(const char* path);
    DECOMP_NOINLINE struct VPKFileHandle OpenVPKEntry(int entryIdx);
};

struct VPKEntryInfo
{
    uint8 m_pad00[0x1C];
    int32 m_nEntryIdx; // +0x1C
};

struct VPKFileHandle
{
    int32 m_nIndex;      // +0x00
    uint8 m_pad04[0x3C];
    bool  m_bFound;      // +0x40
    uint8 m_pad41[0x07];
};
static_assert(sizeof(VPKFileHandle) == 0x48, "VPKFileHandle size");

// Member function declaration is on CBaseFileSystemState

// ============================================================================
// Matched Functions
// ============================================================================

// @decomp va=0x14038be20 symbol=CBaseFileSystem_Warning status=cleaned name=CBaseFileSystem__Warning subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CBaseFileSystem_Warning(void* self, int level, const char* fmt, ...)
{
}

// @decomp va=0x14038e470 symbol=CStdioFile_FS_fclose status=cleaned name=CStdioFile::FS_fclose subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int CStdioFile_FS_fclose(CStdioFile* self)
{
    return crt_fclose(self->m_pFile);
}

// @decomp va=0x14038e480 symbol=CStdioFile_FS_fseek status=cleaned name=CStdioFile::FS_fseek subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int CStdioFile_FS_fseek(CStdioFile* self, int64 pos, int seekType)
{
    return crt_fseeki64(self->m_pFile, pos, seekType);
}

// @decomp va=0x14038e490 symbol=CStdioFile_FS_ftell status=cleaned name=CStdioFile::FS_ftell subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int64 CStdioFile_FS_ftell(CStdioFile* self)
{
    return crt_ftelli64(self->m_pFile);
}

// @decomp va=0x14038e4a0 symbol=CStdioFile_FS_feof status=cleaned name=CStdioFile::FS_feof subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int CStdioFile_FS_feof(CStdioFile* self)
{
    return crt_feof(self->m_pFile);
}

// @decomp va=0x14038e600 symbol=CStdioFile_FS_ferror status=cleaned name=CStdioFile::FS_ferror subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int CStdioFile_FS_ferror(CStdioFile* self)
{
    return crt_ferror(self->m_pFile);
}

// @decomp va=0x14038e610 symbol=CStdioFile_FS_fflush status=cleaned name=CStdioFile::FS_fflush subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int CStdioFile_FS_fflush(CStdioFile* self)
{
    return crt_fflush(self->m_pFile);
}

// @decomp va=0x14038f3a0 symbol=CBufferStream_Put status=cleaned name=CBufferStream::Put subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CBufferStream_Put(CBufferStream* self, const void* mem, int size)
{
    CUtlBuffer_Put(self->m_pBuf, mem, size);
}

// @decomp va=0x14038f3b0 symbol=CBufferStream_Tell status=cleaned name=CBufferStream::Tell subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int64 CBufferStream_Tell(const CBufferStream* self)
{
    return self->m_pBuf->m_Put;
}

// @decomp va=0x14038eba0 symbol=CWin32ReadOnlyFile_FS_feof status=cleaned name=CWin32ReadOnlyFile::FS_feof subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int CWin32ReadOnlyFile_FS_feof(const CWin32ReadOnlyFile* self)
{
    return self->m_nPos >= self->m_nSize;
}

// @decomp va=0x14038e620 symbol=CStdioFile_FS_fgets status=cleaned name=CStdioFile::FS_fgets subsys=files_and_rpak
extern "C" DECOMP_NOINLINE char* CStdioFile_FS_fgets(CStdioFile* self, char* dest, int64 destSize)
{
    return crt_fgets(dest, (int)destSize, self->m_pFile);
}

// @decomp va=0x14038dbe0 symbol=CWin32ReadOnlyFile_FS_setmode status=cleaned name=CWin32ReadOnlyFile::FS_setmode subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CWin32ReadOnlyFile_FS_setmode(CWin32ReadOnlyFile* self, int mode)
{
    Error("Can't set mode, open a second file in right mode\n");
    return false;
}

// @decomp va=0x14038e4b0 symbol=CStdioFile_FS_fread status=cleaned name=CStdioFile::FS_fread subsys=files_and_rpak
extern "C" DECOMP_NOINLINE size_t CStdioFile_FS_fread(CStdioFile* self, void* dest, size_t destSize, size_t size)
{
    return crt_fread(dest, 1, size, self->m_pFile);
}

// @decomp va=0x140387a70 symbol=CBaseFileSystem_Read status=cleaned name=CBaseFileSystem::Read subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int CBaseFileSystem_Read(uint8* self, void* pOutput, int64 size, void* file)
{
    return CBaseFileSystem_ReadEx(self - 8, pOutput, size, size, file);
}

// @decomp va=0x14038e3e0 symbol=CFileSystem_Stdio_FS_FindNextFile status=cleaned name=CFileSystem_Stdio::FS_FindNextFile subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CFileSystem_Stdio_FS_FindNextFile(void* self, void* findHandle, void* findData)
{
    return FindNextFileA(findHandle, findData) != 0;
}

// @decomp va=0x14038e0f0 symbol=CFileSystem_Stdio_FS_fclose status=cleaned name=CFileSystem_Stdio::FS_fclose subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CFileSystem_Stdio_FS_fclose(void* self, CStdFilesystemFile* file)
{
    file->FS_fclose();
    delete file;
}

// @decomp va=0x14038eb60 symbol=CWin32ReadOnlyFile_FS_fseek status=cleaned name=CWin32ReadOnlyFile::FS_fseek subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CWin32ReadOnlyFile_FS_fseek(CWin32ReadOnlyFile* self, int64 pos, int seekType)
{
    switch (seekType)
    {
    case 0:
        self->m_nPos = pos;
        break;
    case 1:
        self->m_nPos += pos;
        break;
    case 2:
        self->m_nPos = self->m_nSize - pos;
        break;
    }
}

// @decomp va=0x1403925d0 symbol=CZip_SaveToBuffer status=cleaned name=CZip::SaveToBuffer subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CZip_SaveToBuffer(uint8* self, CUtlBufferView* outBuf)
{
    CBufferStream stream;
    stream.vtable = &g_CBufferStream_vftable;
    stream.m_pBuf = outBuf;
    CZipFile_SaveToStream(self + 8, &stream);
}

// @decomp va=0x14038e440 symbol=CStdioFile_FS_setbufsize status=cleaned name=CStdioFile::FS_setbufsize subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int CStdioFile_FS_setbufsize(CStdioFile* self, size_t nBytes)
{
    return crt_setvbuf(self->m_pFile, NULL, (nBytes == 0) ? 4 : 0, nBytes ? 0x8000 : 0);
}

// @decomp va=0x14038db80 symbol=CStdFilesystemFile_ScalarDeletingDtor status=cleaned name=CStdFilesystemFile::`scalar_deleting_destructor' subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CStdFilesystemFile_ScalarDeletingDtor(VTableHolder* self, uint32 flags)
{
    self->vtable = &g_CStdFilesystemFile_vftable;
    if (flags & 1)
        operator_delete_sized(self, 0x08);
    return self;
}

// @decomp va=0x14038dbb0 symbol=CStdioFile_VectorDeletingDtor status=cleaned name=CStdioFile::`vector_deleting_destructor' subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CStdioFile_VectorDeletingDtor(VTableHolder* self, uint32 flags)
{
    self->vtable = &g_CStdFilesystemFile_vftable;
    if (flags & 1)
        operator_delete_sized(self, 0x18);
    return self;
}

// @decomp va=0x1403926c0 symbol=CZip_ParseFromDisk status=cleaned name=CZip::ParseFromDisk subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CZip_ParseFromDisk(uint8* self, const char* filename)
{
    CZipFile_Reset(self + 8);
    return CZipFile_ParseFromDisk(self + 8, filename);
}

// @decomp va=0x140392600 symbol=CZip_SaveToDisk_File status=cleaned name=CZip::SaveToDisk subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CZip_SaveToDisk_File(uint8* self, void* file)
{
    CFileStream stream;
    stream.vtable = &g_CFileStream_vftable;
    stream.m_pFile = file;
    stream.m_hFile = (void*)(intptr_t)-1;
    CZipFile_SaveToStream(self + 8, &stream);
}

// @decomp va=0x140392640 symbol=CZip_SaveToDisk_Handle status=cleaned name=CZip::SaveToDisk subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CZip_SaveToDisk_Handle(uint8* self, void* hFile)
{
    CFileStream stream;
    stream.vtable = &g_CFileStream_vftable;
    stream.m_pFile = NULL;
    stream.m_hFile = hFile;
    CZipFile_SaveToStream(self + 8, &stream);
}

// @decomp va=0x14038e570 symbol=CStdioFile_FS_setmode status=cleaned name=CStdioFile::FS_setmode subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CStdioFile_FS_setmode(CStdioFile* self, int mode)
{
    int fd = crt_fileno(self->m_pFile);
    return crt_setmode(fd, (mode == 0) ? 0x8000 : 0x4000) != -1;
}

// @decomp va=0x14038eb20 symbol=CWin32ReadOnlyFile_FS_fclose status=cleaned name=CWin32ReadOnlyFile::FS_fclose subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CWin32ReadOnlyFile_FS_fclose(CWin32ReadOnlyFile* self)
{
    if (self->m_hFileUnbuf != (void*)(intptr_t)-1)
        CloseHandle(self->m_hFileUnbuf);
    if (self->m_hFileBuf != (void*)(intptr_t)-1)
        CloseHandle(self->m_hFileBuf);
}

// @decomp va=0x140392680 symbol=CZip_ParseFromBuffer status=cleaned name=CZip::ParseFromBuffer subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CZip_ParseFromBuffer(uint8* self, void* buffer, int bufferSize)
{
    CZipFile_Reset(self + 8);
    return CZipFile_ParseFromBuffer(self + 8, buffer, bufferSize);
}

// @decomp va=0x14038f3c0 symbol=CFileStream_Put status=cleaned name=CFileStream::Put subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CFileStream_Put(CFileStream* self, const void* mem, size_t size)
{
    if (self->m_pFile)
    {
        crt_fwrite(mem, size, 1, self->m_pFile);
    }
    else
    {
        uint32 bytesWritten;
        WriteFile(self->m_hFile, mem, (uint32)size, &bytesWritten, NULL);
    }
}

// @decomp va=0x14038e5b0 symbol=CStdioFile_FS_vfprintf status=cleaned name=CStdioFile::FS_vfprintf subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int64 CStdioFile_FS_vfprintf(CStdioFile* self, const char* fmt, va_list list)
{
    return crt_stdio_common_vfprintf(*crt_local_stdio_printf_options(), self->m_pFile, fmt, NULL, list);
}

// @decomp va=0x140384210 symbol=CBaseFileSystem_UnmountVPKFile status=cleaned name=CBaseFileSystem__UnmountVPKFile subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CBaseFileSystem_UnmountVPKFile(CBaseFileSystemState* self, const char* vpkPath)
{
    const char* ext = crt_strstr(vpkPath, ".bsp");
    if (!ext || ext == vpkPath)
        return;
    int handle = CBaseFileSystem_GetMountedVPKHandle_Call(self, vpkPath);
    if (handle >= 0)
    {
        CBaseFileSystem_RemoveVPKByPath(self, self->m_pMountedVPKs[handle]->m_szPath);
    }
}

// @decomp va=0x14037fe90 symbol=CBaseFileSystem_LoadFromCache status=cleaned name=CBaseFileSystem__LoadFromCache subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CBaseFileSystem_LoadFromCache(void* self, const char* path, void* outBuf)
{
    if (!g_bFileCacheEnabled)
        return false;

    char cleanPath[260];
    if (path && path[0] == '/' && path[1] == '/')
    {
        path += 2;
        char* dst = cleanPath;
        while (*path && *path != '\\' && *path != '/' && (dst - cleanPath) < 259)
        {
            *dst++ = *path;
            ++path;
        }
        _ReadWriteBarrier();
        *dst = 0;
        if (*path)
            path++;
    }

    crt_strncpy(cleanPath, path, sizeof(cleanPath));
    cleanPath[259] = '\0';

    for (char* p = cleanPath; *p; ++p)
    {
        if (*p == '/' || *p == '\\')
            *p = '\\';
    }
    crt_strlwr(cleanPath);
    return FileCache_Load(cleanPath, outBuf);
}

// @decomp va=0x140395440 symbol=?LoadFromVPK@CBaseFileSystemState@@QEAA?AUVPKFileHandle@@PEBD@Z status=cleaned name=CBaseFileSystem__LoadFromVPK subsys=files_and_rpak
DECOMP_NOINLINE VPKFileHandle CBaseFileSystemState::LoadFromVPK(const char* path)
{
    char ext[260];
    char name[260];
    char dir[260];
    char fullPath[260];

    VPK_SplitPath(path, dir, name, ext);
    Q_snprintf(fullPath, sizeof(fullPath), "%s/%s.%s", dir, name, ext);

    VPKFileHandle result;
    result.m_nIndex = -1;
    result.m_bFound = false;

    if (this->m_pVPKDir)
    {
        VPKEntryInfo* entry = (VPKEntryInfo*)VPK_LookupEntry(this, fullPath);
        if (entry)
        {
            result = this->OpenVPKEntry(entry->m_nEntryIdx);
        }
    }
    return result;
}
