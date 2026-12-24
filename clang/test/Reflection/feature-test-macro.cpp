// RUN: %clang_cc1 -std=c++26 -freflection -fsyntax-only -DEXPECTED=202506L -verify %s
// RUN: %clang_cc1 -std=c++26 -fsyntax-only -verify %s
// expected-no-diagnostics

#ifdef EXPECTED
static_assert(__cpp_impl_reflection == EXPECTED);
#elif defined(__cpp_impl_reflection)
#error "defined without -freflection"
#endif
