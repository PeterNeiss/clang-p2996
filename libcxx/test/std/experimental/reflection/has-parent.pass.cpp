//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

// UNSUPPORTED: c++03 || c++11 || c++14 || c++17 || c++20
// ADDITIONAL_COMPILE_FLAGS: -freflection

// <experimental/reflection>
//
// [reflection]
//
// consteval bool has_parent(info r);

#include <meta>

using std::meta::has_parent;

extern "C" void c_function();
extern "C" int c_variable;
int global;

namespace NS {
struct Base {};
struct S : Base {
  int member;
  void function();
  enum class E { A };
  template <class T> struct Nested {};
};
enum U { B };
using Alias = int;
template <class T> constexpr int variable_template = 1;
} // namespace NS

// The global namespace, C language linkage, types that are neither classes nor
// enumerations.
static_assert(!has_parent(^^::));
static_assert(!has_parent(^^c_function));
static_assert(!has_parent(^^c_variable));
static_assert(!has_parent(^^int));
static_assert(!has_parent(^^NS::S*));
static_assert(!has_parent(^^int[3]));

// Values.
static_assert(!has_parent(std::meta::reflect_constant(3)));

// Entities and direct base class relationships.
static_assert(has_parent(^^global) && parent_of(^^global) == ^^::);
static_assert(has_parent(^^NS));
static_assert(has_parent(^^NS::S));
static_assert(has_parent(^^NS::S::member));
static_assert(has_parent(^^NS::S::function));
static_assert(has_parent(^^NS::S::E));
static_assert(has_parent(^^NS::S::E::A));
static_assert(has_parent(^^NS::S::Nested));
static_assert(has_parent(^^NS::S::Nested<int>));
static_assert(has_parent(^^NS::B));
static_assert(has_parent(^^NS::Alias));
static_assert(has_parent(^^NS::variable_template));
static_assert(has_parent(^^NS::variable_template<int>));
static_assert(has_parent(bases_of(^^NS::S, std::meta::access_context::unchecked())[0]));

int main(int, char**) { return 0; }
