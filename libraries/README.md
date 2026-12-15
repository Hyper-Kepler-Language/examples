# libraries

An hkl package becomes a library that C calls when its `hkl.toml` says so:

```toml
[package]
name = "ledger"
library = "dynamic"     # or "static"
```

`hklc build ledger/lib.hkl --header` then makes `ledger.dll` (and `ledger.lib` to link
with) on Windows, `libledger.so` on Linux, `libledger.dylib` on macOS, and `ledger.h`.
Its exports are its `public extern "C"` functions with a body.

The examples here make libraries (exports), use them from C, hkl and Python (imports),
and wrap code of C for hkl (bindings).

| | What it shows |
|---|---|
| **Exports** | |
| `ledger/` | A dynamic library: an expense ledger. Whole numbers and floats, enums with numbers (`Category`, and `Status` for failures), a struct C sees (`Entry`), a handle C only holds (`Ledger *` from `ledger_new`, freed by `ledger_free`), text in as a pointer and a length (`ledger_add_text`) and out into the caller's buffer (`ledger_summary`), a result written through the caller's pointer (`ledger_get`), a callback (`ledger_each`), `as "name"`, and a module-level variable that the first call sets up (`currency`, from `LEDGER_CURRENCY`). |
| `checksum/` | A static library, with a file of C compiled into it through `[link] sources`. |
| **Imports** | |
| `from_c/use_ledger.c` | C linked with the dynamic library, through the header hklc writes. |
| `from_c/use_checksum.c` | C linked with the static library. |
| `linked/` | hkl linked with both when it is built: `[link] libraries` and `search` in `hkl.toml`, and an `extern "C" { }` block. |
| `plugins/` | `host.hkl` loads plugins while it runs, with `std::library`: `Library::open`, `find_function`, `find_data`, a library that is not there, and one that lacks what a plugin exports. `shout/` is a plugin written in hkl, `rot13.c` one written in C. |
| `python/use_ledger.py` | Python calls the dynamic library with `ctypes`, as it calls any library of C. Optional: the scripts skip it without Python. |
| **Bindings** | |
| `bindings/settings/` | A package that wraps `kv`, a small library of plain C in `native/`: safe types, errors as `T!E`, a handle freed when its owner dies, and values that keep the table borrowed while they view it. |
| `bindings/app/` | A program that uses `settings` without any `unsafe`. |
| `bindings/sorting.hkl` | `qsort` and `bsearch` of the C library, calling back into a comparison written in hkl. |

A library is for C and for whatever can call C. Between two packages of hkl, a
dependency is the way: see [`../packages`](../packages).

## Running them

Each script builds the libraries into `build/`, then the programs that use them, and
runs those. clang must be on the `PATH`.

```powershell
.\run.ps1                                  # Windows
.\run.ps1 -Hklc C:\hkl\hklc.exe            # another compiler
```

```sh
sh run.sh                                  # Linux
HKLC=~/hkl/hklc sh run.sh
```

Two things differ between the systems, and the scripts show both:

- The files: `ledger.dll` with `ledger.lib` on Windows, `libledger.so` on Linux;
  `checksum.lib` and `libchecksum.a` for the static library. A C program linked with a
  static library of hkl on Linux also needs `-lm -pthread -ldl`.
- Where a program finds a dynamic library when it runs: beside the program on Windows,
  on `LD_LIBRARY_PATH` on Linux. `run.sh` sets that to `build/`.

On macOS the dynamic libraries end in `.dylib` and the path is `DYLD_LIBRARY_PATH`;
the scripts are for Windows and Linux.
