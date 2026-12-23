# clang-p2996 with fixes for libq

This is [Bloomberg's experimental Clang](https://github.com/bloomberg/clang-p2996) with C++26 reflection (P2996), plus
four fixes that [libq](https://github.com/PeterNeiss/libq) needs. Everything else is Bloomberg's work: their branch
`p2996` at `02428a83f`, with [their description](../P2996.md). It is a Clang 21, and as experimental as the original.

## The fixes

| Commit | What it changes |
|---|---|
| [aadeac858](https://github.com/PeterNeiss/clang-p2996/commit/aadeac858376) | `members_of` leaves out a variable whose `auto` type is not deduced yet. The compiler did not terminate when such a type depended on the members of its own namespace. |
| [7bc048cc0](https://github.com/PeterNeiss/clang-p2996/commit/7bc048cc0bba) | `members_of` lists the members of a reopened namespace in the order of their declaration. It started with the last block, and an empty last block hid all members. |
| [6ccd3099c](https://github.com/PeterNeiss/clang-p2996/commit/6ccd3099c7d6) | `template_arguments_of` gives the value of a pointer argument, not the object that it points to. ([#362](https://github.com/bloomberg/clang-p2996/pull/362) at Bloomberg's has a more thorough fix.) |
| [00b08b15b](https://github.com/PeterNeiss/clang-p2996/commit/00b08b15b6d6) | A lambda in the condition of an `if constexpr` within a generic lambda compiles again. This is [LLVM's fix](https://github.com/llvm/llvm-project/pull/149121) by Dan Katz, from Clang 22. |

Each comes with tests. The reflection tests of Clang and libc++ and Clang's C++ tests (`SemaCXX`, `SemaTemplate`, `CXX`)
give the same results as without the fixes.

## Use for libq

libq is a C++26 library for numbers whose range and step size are part of the type. It supports GCC 16. This compiler
serves to check it with a second one, on an experimental branch of libq that is not published. Released versions of libq
do not compile with it.

With that branch, 44 of libq's 46 examples compile and print the same as with GCC; the other two need parts of the
standard library that libc++ 21 does not have. The math functions store the same bits as with GCC for every input of all
59 certified input and output types that can be checked completely, up to 2³² inputs each.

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
