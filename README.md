### Introduction

Compact Encoding Detection(CED for short) is a library written in C++ that
scans given raw bytes and detect the most likely text encoding.

Basic usage:

```
#include "compact_enc_det/compact_enc_det.h"

const char* text = "Input text";
bool is_reliable;
int bytes_consumed;

Encoding encoding = CompactEncDet::DetectEncoding(
        text, strlen(text),
        nullptr, nullptr, nullptr,
        UNKNOWN_ENCODING,
        UNKNOWN_LANGUAGE,
        CompactEncDet::WEB_CORPUS,
        false,
        &bytes_consumed,
        &is_reliable);

```

### How to build

You need [CMake](https://cmake.org/) to build the package. After unzipping
the source code , run `autogen.sh` to build everything automatically.
The script also downloads [Google Test](https://github.com/google/googletest)
framework needed to build the unittest.

```
$ cd compact_enc_det
$ ./autogen.sh
...
$ bin/ced_unittest
```

On Windows, run `cmake .` to download the test framework, and generate
project files for Visual Studio.

```
D:\packages\compact_enc_det> cmake .
```

### Building the Windows DLL (ced.dll)

`CMakeLists_dll.txt` builds `ced.dll`, a shared library exposing the C API
shim in `compact_enc_det/ced_c_api.h` (`ced_detect_encoding`), so callers
that can't link C++ can use `LoadLibrary`/`GetProcAddress` instead.

Requirements: CMake, Ninja, and MSVC (Visual Studio Build Tools/Community).

Because CMake requires the source directory to contain a file literally
named `CMakeLists.txt`, copy `CMakeLists_dll.txt` into its own directory
first (any scratch directory works — it doesn't need to be inside this
repo):

```
mkdir C:\path\to\dll_src
copy CMakeLists_dll.txt C:\path\to\dll_src\CMakeLists.txt
```

Then, from a **x64 Native Tools Command Prompt for VS** (or after running
`vcvars64.bat`), configure and build with Ninja in Release mode:

```
cmake -S C:\path\to\dll_src -B build_dll_x64 -G Ninja ^
    -DCMAKE_BUILD_TYPE=Release ^
    -DCED_ROOT=C:\path\to\compact_enc_det

cmake --build build_dll_x64 --config Release
```

`-DCED_ROOT` should point at this repository's root (the directory
containing `compact_enc_det/` and `util/`); it defaults to one directory
above `CMakeLists_dll.txt` if omitted.

Output, under `build_dll_x64\`:

- `ced.dll` — the 64-bit release DLL
- `ced.lib` — import library for linking against the DLL
- `ced_export.h` — generated export-macro header (needed alongside
  `compact_enc_det.h` etc. by C++ consumers)

To install the DLL and headers to a prefix directory:

```
cmake --install build_dll_x64 --prefix C:\path\to\install
```

To verify the exported symbol (requires `dumpbin`, from the same VS
developer command prompt):

```
dumpbin /EXPORTS build_dll_x64\ced.dll
```

which should list `ced_detect_encoding` among the exports.

### 3rd party bindings for other languages

- **[sonicdoe/ced](https://github.com/sonicdoe/ced)** Node.js module
- **[cloudaper/compact_enc_det](https://github.com/cloudaper/compact_enc_det)** Ruby gem

Have you created bindings for another language? Open a PR and add it to the list!
