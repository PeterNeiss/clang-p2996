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
// Regression test: the type of a variable declared with a placeholder may
// depend on an enumeration of the namespace that the variable is declared in.
// The variable is no member then, since its type contains an undeduced
// placeholder ([meta.reflection.member.queries]). It was enumerated, and
// 'type_of' did not terminate on it.

#include <meta>

#include <cstddef>

namespace meta = std::meta;
constexpr auto ctx = meta::access_context::unchecked();

// (The parameter makes each call a computation of its own.)
template <int>
consteval std::size_t variables_of(meta::info ns) {
  std::size_t n = 0;
  for (meta::info m : meta::members_of(ns, ctx))
    if (meta::is_variable(m) && meta::type_of(m) != ^^void)
      ++n;
  return n;
}

template <std::size_t V>
struct Count {
  static constexpr std::size_t value = V;
};

namespace N {
inline constexpr int a = 1;
inline constexpr auto b = Count<variables_of<0>(^^N)>{};
inline constexpr const auto &c = b;
inline constexpr auto d = Count<variables_of<1>(^^N)>{};
}  // namespace N
static_assert(N::b.value == 1);
static_assert(N::d.value == 3);
static_assert(variables_of<2>(^^N) == 4);

// The same from a reopened namespace.
namespace N {
inline constexpr auto e = Count<variables_of<3>(^^N)>{};
}  // namespace N
static_assert(N::e.value == 4);
static_assert(variables_of<4>(^^N) == 5);

// Class template argument deduction leaves a placeholder too.
template <class T>
struct Box {
  T value;
};
namespace M {
inline constexpr Box b{Count<variables_of<5>(^^M)>{}};
}  // namespace M
static_assert(M::b.value.value == 0);
static_assert(variables_of<6>(^^M) == 1);

// A static data member of a class template specialization stays a member.
template <class T>
struct S {
  static constexpr auto x = sizeof(T);
};
static_assert(meta::static_data_members_of(^^S<int>, ctx).size() == 1);
static_assert(meta::type_of(meta::static_data_members_of(^^S<int>, ctx)[0]) ==
              ^^const std::size_t);

int main(int, char**) { return 0; }
