// RUN: %clang_cc1 -std=c++20 -fsyntax-only -verify %s
// expected-no-diagnostics

struct Point { int x, y; };
template <const Point *P> constexpr int sum = P->x + P->y;
template <Point P> constexpr const Point *address = &P;
template <Point P> constexpr int nested = sum<&P>;

static_assert(sum<address<Point{3, 4}>> == 7);
static_assert(nested<Point{3, 4}> == 7);
