# r5apex.exe Matching Decompilation

Matching C++ decompilation project and interactive treemap progress dashboard for **Apex Legends Season 3 (`game/r5apex.exe`)**.

- **Repository**: https://github.com/Project-Skyhook/r5apex-decomp
- **Live Progress Map (GitHub Pages)**: https://project-skyhook.github.io/r5apex-decomp/

> Automatically deployed to GitHub Pages via [.github/workflows/pages.yml](.github/workflows/pages.yml) whenever `dashboard/` (including `dashboard/data/progress.json`) is pushed to `main`.

## Target Binary Fingerprint

- **Binary**: `game/r5apex.exe` (x86-64 Windows PE, ImageBase `0x140000000`)
- **Code section**: `.text` `0x1000` – `0x1295200` (~19.48 MB)
- **Original compiler**: **MSVC 14.13 (VS 2017 15.6, build `26131`, Linker `14.13`)**
- **Function catalog**: Extracted from `.pdata` (merging chained `UNWIND_INFO` entries into root functions), `.pdata` gap leaf recovery, PE exports, IAT thunks, MSVC x64 RTTI vtables, `.CRT$XC*` / `.CRT$XI*` startup initializers, `atexit` destructors, and `skyhook-sdk` signatures.

## Folder Layout

```
decomp/
├── decomp.json                  # Project config & default MSVC flags
├── config/
│   ├── subsystems.json          # Subsystem address ranges & classification rules
│   ├── functions.json           # Generated master function catalog
│   └── overrides.json           # Persistent manual names / subsystem / status overrides
├── src/
│   ├── common/decomp_types.h    # Common types & @decomp annotation reference
│   └── _template.cpp.example    # Starter template for new C++ units
├── build/                       # Compiled .obj outputs & match_results.json
├── tools/
│   ├── extract_functions.py     # Rebuild config/functions.json from r5apex.exe
│   ├── verify_match.py          # Compile src/**/*.cpp & verify byte-for-byte match
│   ├── diff_func.py             # CLI disassembler for any VA / RVA / function name
│   ├── export_dashboard_data.py # Build compact dashboard/data/progress.json
│   ├── serve_dashboard.py       # Local server + live /api/disasm & /api/override
│   └── selftest.py              # End-to-end toolchain & COFF matcher smoke test
└── dashboard/                   # Interactive Canvas2D treemap progress web app
```

## Quick Start

### 1. Launch the Interactive Treemap Dashboard

```powershell
python decomp/tools/serve_dashboard.py
```

Then open **http://127.0.0.1:8765/** in your browser:
- **Matched C++** mode shows byte-for-byte matching progress across all 19 subsystems (Green = Cleaned up, Blue = Matched / still to clean up, Purple = Library & filler, Orange = SDK or linker, Gray = Not matched yet).
- **Symbols Map** mode highlights all 23,000+ pre-identified functions (PE exports, `skyhook-sdk` signatures, RTTI vtable methods, CRT startup/thunks).
- Click any **subsystem header (`↗`)** to zoom into that subsystem; click **Take Me Back** (or press `Esc`) to return.
- Click any **function rectangle** to open the live Capstone x86-64 disassembler, copy its `@decomp` stub, or save a rename/reclassification directly into `config/overrides.json`.

### 2. Inspect a Function from the CLI

```powershell
python decomp/tools/diff_func.py 0x140462930
python decomp/tools/diff_func.py Host_Init
```

### 3. Add a Matching C++ Unit and Verify Byte-for-Byte

Create a file under `decomp/src/<subsystem>/<unit>.cpp`:

```cpp
#include "decomp_types.h"

// @decomp va=0x140462930 symbol=CreateGlobalMemAlloc status=cleaned name=CreateGlobalMemAlloc subsys=engine_core
extern "C" DECOMP_NOINLINE void* CreateGlobalMemAlloc()
{
    ...
}
```

Then run:

```powershell
python decomp/tools/verify_match.py --verbose
```

This compiles every unit with MSVC x64 (`/Gy`), extracts the exact function bytes and COFF relocations from the `.obj`, compares byte-for-byte against `game/r5apex.exe`, prints side-by-side ASM diffs for any mismatches, and updates `dashboard/data/progress.json`.

## Exact Compiler Note (MSVC 14.13)

`verify_match.py` automatically searches in this order:
1. `--cl <path>` or `DECOMP_CL` environment variable
2. `decomp/toolchain/**/Hostx64/x64/cl.exe` (drop MSVC `14.13.26128` / `14.13.26131` here for portable exact matching)
3. Any installed Visual Studio `v141` (`14.1x`) toolset
4. Latest installed Visual Studio x64 toolset (fallback)

For strict byte-for-byte codegen parity across complex functions, installing the **VS 2017 v141 C++ build tools** (or placing exact `14.13.26128` under `decomp/toolchain/msvc-14.13/`) is recommended.
