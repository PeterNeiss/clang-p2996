//===----------------------------------------------------------------------===//
//
// Copyright 2024 Bloomberg Finance L.P.
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

// UNSUPPORTED: c++03 || c++11 || c++14 || c++17 || c++20
// ADDITIONAL_COMPILE_FLAGS: -freflection
// ADDITIONAL_COMPILE_FLAGS: -Wno-unneeded-internal-declaration

// <experimental/reflection>
//
// [reflection]

#include <meta>


constexpr auto ctx = std::meta::access_context::unchecked();

                                // =============
                                // static_arrays
                                // =============

namespace static_arrays {
constexpr auto empty = std::define_static_array(std::vector<int>{});
static_assert(empty.size() == 0);

constexpr auto ints = std::define_static_array(std::vector{1, 3, 5});
static_assert(ints.size() == 3);
static_assert(ints[0] == 1 && ints[1] == 3 && ints[2] == 5);

struct Cls {
  int k;

  consteval Cls(int v) : k(v) {}
  consteval Cls(const Cls &rhs) : k(rhs.k + 1) {}
};
constexpr auto objs = std::define_static_array(std::vector<Cls>{1, 3, 5});
static_assert(objs.size() == 3);
static_assert(objs[0].k == 4 && objs[1].k == 6 && objs[2].k == 8);

constexpr auto infos = std::define_static_array(
                                              nonstatic_data_members_of(^^Cls,
                                                                        ctx));
static_assert(infos.size() == 1);
static_assert(infos[0] == ^^Cls::k);
}  // namespace static_arrays

                              // ==============
                              // static_objects
                              // ==============

namespace static_objects {
struct Point {
  int x, y;
  bool operator==(const Point&) const = default;
};
constexpr const Point *p = std::define_static_object(Point{1, 2});
static_assert(*p == Point{1, 2});
static_assert(p == std::define_static_object(Point{1, 2}));

constexpr const int *i = std::define_static_object(3);
static_assert(*i == 3);

template <const Point *P> constexpr int sum = P->x + P->y;
static_assert(sum<std::define_static_object(Point{3, 4})> == 7);
}  // namespace static_objects

                               // ==============
                               // static_strings
                               // ==============

namespace static_strings {
// Ensure 'define_static_string("literal")' can be used as a template argument.
template <auto S> consteval auto fn() { return S[0]; }
static_assert(fn<std::define_static_string("literal")>() == 'l');

}  // namespace static_strings

namespace empty_array {
// when an array is empty, the reflection type should be const std::array<T, 0> initialized with {}
constexpr auto reflect_empty_array = type_of(std::meta::reflect_constant_array(std::initializer_list<int>{}));
static_assert(is_object_type(reflect_empty_array));
static_assert(is_class_type(reflect_empty_array));
static_assert(reflect_empty_array == ^^const std::array<int, 0>);
} // namespace empty_array

int main() { }
