// Source Engine engine: Host_MemoryReport implementation.
#include "tier0/platform.h"

namespace
{
struct Report
{
    void* file;
    bool console;
    bool verbose;
};
struct FileSystem
{
    struct Methods
    {
        void* slots[15];
        void (*Flush)(FileSystem*, int, int);
    }* methods;
};
extern "C" FileSystem* g_FileSystem_14D40B368;
extern "C" s64 Time_1411BBD44(s64*);
extern "C" const char* ReportPath_140436340();
extern "C" void Format_140362950(char*, const char*, ...);
extern "C" void* Open_1411B2A54(const char*, const char*);
extern "C" int Close_1411B2AE4(void*);
extern "C" void Print_14045E9A0(Report*, const char*, ...);
extern "C" void MemoryReport_14045EBD0(Report*);
extern "C" int HunkUsed_1402702D0();

static FORCEINLINE void BeginReport(Report* report, const char* map)
{
    report->console = report->verbose = true;
    if (map)
    {
        char name[260];
        Format_140362950(name, "%smem_%s_%08x.txt", ReportPath_140436340(), map, unsigned(Time_1411BBD44(nullptr)));
        report->file = Open_1411B2A54(name, "w");
        Print_14045E9A0(report, !report->file ? "Sys_Mem_Report_Begin: Couldn't open \"%s\" for write!\n"
            : "Sys_Mem_Report_Begin: Also writing report to \"%s\"\n", name);
    }
    else
        report->file = nullptr;
}
}

// @decomp va=0x14023d010 symbol=Host_MemoryReport_14023D010 status=cleaned name=Host_MemoryReport subsys=engine_core
extern "C" DECOMP_NOINLINE void Host_MemoryReport_14023D010(const char* map)
{
    if (!map || !*map)
        map = "nomap";
    Report report;
    BeginReport(&report, map);
    MemoryReport_14045EBD0(&report);
    Print_14045E9A0(&report, "\nHunk Memory Used: %d\n", HunkUsed_1402702D0());
    if (report.file)
    {
        Close_1411B2AE4(report.file);
        report.file = nullptr;
    }
    g_FileSystem_14D40B368->methods->Flush(g_FileSystem_14D40B368, 0, 0);
}
