// RUN: %clang_cc1 -std=c++17 -fsyntax-only -verify %s

constexpr double Inf = __builtin_inf();
constexpr double NaN = __builtin_nan("");

// One rounding: the product 1 + 2^-51 + 2^-104 is exact before the sum.
constexpr double X = 1 + 0x1p-52;
static_assert(__builtin_fma(X, X, -1 - 0x1p-51) == 0x1p-104, "");
static_assert(X * X - 1 - 0x1p-51 == 0, "");
static_assert(__builtin_fma(2.0, 3.0, 4.0) == 10, "");
static_assert(__builtin_fmaf(2.0f, 3.0f, 4.0f) == 10, "");
constexpr double FmaOverflow = __builtin_fma(0x1p1023, 2.0, 0.0); // expected-error {{must be initialized by a constant expression}}

static_assert(__builtin_sqrt(2.0) == 0x1.6a09e667f3bcdp+0, "");
static_assert(__builtin_sqrt(0x1p-1074) == 0x1p-537, "");
static_assert(__builtin_sqrt(0.0) == 0, "");
static_assert(1 / __builtin_copysign(1.0, __builtin_sqrt(-0.0)) == -1, "");
static_assert(__builtin_sqrt(Inf) == Inf, "");
constexpr double SqrtNegative = __builtin_sqrt(-1.0); // expected-error {{must be initialized by a constant expression}}
constexpr double SqrtNaN = __builtin_sqrt(NaN);       // expected-error {{must be initialized by a constant expression}}

static_assert(__builtin_log(1.0) == 0, "");
static_assert(__builtin_log(2.0) > 0.693147180559945 && __builtin_log(2.0) < 0.693147180559946, "");
static_assert(__builtin_log(Inf) == Inf, "");
constexpr double LogZero = __builtin_log(0.0);      // expected-error {{must be initialized by a constant expression}}
constexpr double LogNegative = __builtin_log(-1.0); // expected-error {{must be initialized by a constant expression}}
