<img src="https://raw.githubusercontent.com/Hyper-Kepler-Language/hkl/main/icon/hkl.svg" alt="hkl" width="96">

# examples

Programs in [hkl](https://github.com/Hyper-Kepler-Language/hkl), from `hello.hkl` to a
web server. Each file is a program of its own (`hklc run hello.hkl`); a directory with
an `hkl.toml` is a package, run through its `main.hkl`.

[`libraries/`](libraries) makes libraries that C calls, and uses them from C, hkl and
Python; it has scripts of its own to build and run it.

In hkl this is the submodule `examples/`, and its tests check that the compiler
accepts every program here.
