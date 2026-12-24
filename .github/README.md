# clang-p2996 with fixes for libq

This is [Bloomberg's experimental Clang](https://github.com/bloomberg/clang-p2996) with C++26 reflection (P2996), plus
the fixes and the parts of C++26 that [libq](https://github.com/PeterNeiss/libq) needs. Everything else is Bloomberg's
work: their branch `p2996` at `02428a83f`, with [their description](../P2996.md). It is a Clang 21, and as experimental
as the original.

## The fixes

| Commit | What it changes |
|---|---|
| [aadeac858](https://github.com/PeterNeiss/clang-p2996/commit/aadeac858376) | `members_of` leaves out a variable whose `auto` type is not deduced yet. The compiler did not terminate when such a type depended on the members of its own namespace. |
| [7bc048cc0](https://github.com/PeterNeiss/clang-p2996/commit/7bc048cc0bba) | `members_of` lists the members of a reopened namespace in the order of their declaration. It started with the last block, and an empty last block hid all members. |
| [6ccd3099c](https://github.com/PeterNeiss/clang-p2996/commit/6ccd3099c7d6) | `template_arguments_of` gives the value of a pointer argument, not the object that it points to. ([#362](https://github.com/bloomberg/clang-p2996/pull/362) at Bloomberg's has a more thorough fix.) |
| [00b08b15b](https://github.com/PeterNeiss/clang-p2996/commit/00b08b15b6d6) | A lambda in the condition of an `if constexpr` within a generic lambda compiles again. This is [LLVM's fix](https://github.com/llvm/llvm-project/pull/149121) by Dan Katz, from Clang 22. |
| [1d68f615f](https://github.com/PeterNeiss/clang-p2996/commit/1d68f615fdcf) | `decltype` of a variable template declared `auto` in a class template deduces its type. This is [LLVM's fix](https://github.com/llvm/llvm-project/pull/161231) by Corentin Jabot, from Clang 22. |
| [4e6e1aa4d](https://github.com/PeterNeiss/clang-p2996/commit/4e6e1aa4d64f) | Taking the address of a template parameter object no longer stops a compiler built with assertions. LLVM's current sources have the same change. |

## Added parts of C++26

| Commit | What it adds |
|---|---|
| [a3a94d89d](https://github.com/PeterNeiss/clang-p2996/commit/a3a94d89dad2) | The feature-test macro `__cpp_impl_reflection` (202506L) under `-freflection`. |
| [ab3f95b3a](https://github.com/PeterNeiss/clang-p2996/commit/ab3f95b3ac10) | `__builtin_fma`, `__builtin_sqrt` and `__builtin_log` in constant expressions. |
| [f943c6c1d](https://github.com/PeterNeiss/clang-p2996/commit/f943c6c1d9ed) | `std::meta::has_parent` and `std::define_static_object`. |
| [899b9d3c1](https://github.com/PeterNeiss/clang-p2996/commit/899b9d3c181a) | `std::constant_wrapper` with `std::cw`, and `std::views::cartesian_product`: LLVM's own, by Hui, Yihan Wang and PaulXiCao. |

Each comes with tests. The reflection tests of Clang and libc++ and Clang's C++ tests (`Sema`, `SemaCXX`, `SemaTemplate`,
`CXX`, `AST`) show no new failure.

## Use for libq

libq is a C++26 library for numbers whose range and step size are part of the type. It is developed with GCC 16; this
compiler checks it with a second one, and with a second standard library.
[Building with Clang](https://github.com/PeterNeiss/libq/blob/main/docs/advanced/clang.md) in libq's documentation has the
options. libq 0.15.0 and older do not compile with it.

## Prebuilt

The [releases](https://github.com/PeterNeiss/clang-p2996/releases) hold a build for x86-64 Linux with glibc 2.38 and
GCC 13.2's libstdc++ or newer, such as Ubuntu 24.04. Unpack it anywhere.

## Build

```sh
git clone --filter=blob:none -b p2996-fixes https://github.com/PeterNeiss/clang-p2996.git
cd clang-p2996
cmake -S llvm -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DLLVM_TARGETS_TO_BUILD=X86 \
  -DLLVM_ENABLE_PROJECTS=clang -DLLVM_ENABLE_RUNTIMES="libcxx;libcxxabi;libunwind" \
  -DLLVM_PARALLEL_LINK_JOBS=1 -DCLANG_DEFAULT_CXX_STDLIB=libc++
ninja -C build clang runtimes

L=$PWD/build/lib/x86_64-unknown-linux-gnu
build/bin/clang++ -std=c++26 -freflection hello.cpp -L$L -Wl,-rpath,$L
```

It takes about 5 GB of disk space.
