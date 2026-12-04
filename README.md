# matrix

A small, header-only C++ linear algebra library written for the 42 school
**"Enter the Matrix"** subject (an introduction to linear algebra).

It provides two class templates in the `ft` namespace:

- `ft::matrix<T, Rows, Cols>`: a dense `Rows × Cols` matrix over a scalar type `T`
- `ft::vector<T, Rows>`: a column vector, implemented as a `matrix<T, Rows, 1>`

and implements every mandatory operation of the subject (exercises 00 to 13):
vector space operations, linear combination, interpolation, dot product, norms,
cosine, cross product, matrix multiplication, trace, transpose, row-echelon
form, determinant, inverse and rank.

> **Want the maths rather than the code?** The [linear algebra wiki](docs/wiki/Home.md)
> explains every exercise with intuition, worked examples, figures and real-world uses.

---

## Table of contents

- [Design](#design)
- [Building and running](#building-and-running)
- [Quick start](#quick-start)
- [Core API](#core-api)
- [Exercises](#exercises)
  - [ex00 Add, subtract and scale](#ex00--add-subtract-and-scale)
  - [ex01 Linear combination](#ex01--linear-combination)
  - [ex02 Linear interpolation](#ex02--linear-interpolation)
  - [ex03 Dot product](#ex03--dot-product)
  - [ex04 Norm](#ex04--norm)
  - [ex05 Cosine](#ex05--cosine)
  - [ex06 Cross product](#ex06--cross-product)
  - [ex07 Linear map, matrix multiplication](#ex07--linear-map-matrix-multiplication)
  - [ex08 Trace](#ex08--trace)
  - [ex09 Transpose](#ex09--transpose)
  - [ex10 Row-echelon form](#ex10--row-echelon-form)
  - [ex11 Determinant](#ex11--determinant)
  - [ex12 Inverse](#ex12--inverse)
  - [ex13 Rank](#ex13--rank)
  - [ex14 Bonus: projection matrix](#ex14--bonus-projection-matrix)
  - [ex15 Bonus: complex vector spaces](#ex15--bonus-complex-vector-spaces)
- [Numerical notes](#numerical-notes)
- [Summary table](#summary-table)

---

## Design

### Header-only, compile-time dimensions

The library is just two headers:

| File         | Contents                                                                 |
|--------------|--------------------------------------------------------------------------|
| `matrix.hpp` | `ft::matrix`, the stream operator, the free `ft::lerp` overloads         |
| `vector.hpp` | `ft::vector` (includes `matrix.hpp`), `ft::linear_combination`, `ft::angle_cos` |

Dimensions are **template parameters**, so every size check happens at compile
time:

```cpp
ft::matrix<float, 2, 3> a;
ft::matrix<float, 3, 4> b;
auto c = a * b;               // ft::matrix<float, 2, 4>
// auto d = b * a;            // compile error: "Unable to multiply these matrices"
```

Operations that only make sense on square matrices (`trace`, `determinant`,
`inverse`) are removed with `std::enable_if` when `Rows != Cols`, and
`cross_product` only exists on 3-dimensional vectors. Calling them on the wrong
shape is a compile error rather than a runtime error.

Storage is a plain fixed-size array `T _m[Rows][Cols]` held by value, so a
matrix lives on the stack and copying it copies its values. There is no heap
allocation anywhere in the library.

### Vectors are column matrices

`ft::vector<T, N>` derives from `ft::matrix<T, N, 1>`. That means:

- every matrix operator (`+`, `-`, `*` by scalar, `==`, `<<` …) works on vectors too;
- multiplying a matrix by a vector is ordinary matrix multiplication
  (`matrix<T, M, N> * matrix<T, N, 1>` gives `matrix<T, M, 1>`);
- `v[i]` on a vector returns the i-th scalar directly, while `m[i][j]` on a
  matrix indexes row `i`, column `j`.

A `matrix<T, N, 1>` can be converted back to a `vector<T, N>` with the
converting constructor, which is how results of matrix operators are turned
into vectors again.

### Scalar type

`T` is generic. Everything is tested with `float`, and should work with
`double`. Because the code is written against a generic field `K`, as the
subject asks, it is also the starting point for the complex-number bonus
(see [ex15](#ex15--bonus-complex-vector-spaces)).

### Mathematical functions used

The subject restricts which `<cmath>` functions each exercise may use. The
library uses only:

- `std::fma` (fused multiply-add), only in the exercises that allow it;
- `std::sqrt` for the Euclidean norm (ex04 allows `pow`, and `sqrt(x)` is `pow(x, 0.5)`, kept as `sqrt` for readability);
- `std::max` for the infinity norm (ex04 allows `max`);
- `std::tan` for the field of view of the projection matrix (ex14 allows `tan`).

Absolute values come from a hand-written `abs_val` helper (`x < 0 ? -x : x`),
and the exercises that allow no functions (ex00 scaling, ex08, ex09, ex10, ex13)
use plain arithmetic only.

---

## Building and running

Requirements: a C++17 compiler (`g++` or `clang++`) and `make`.

```sh
make               # builds ./matrix (main.cpp + tests/)
./matrix           # runs the whole test suite
./matrix ex04 ex12 # runs only the listed exercises
./matrix regressions
./matrix bench     # runs only the complexity benchmark
./matrix -q        # prints only failing checks, the benchmark and the summary
./matrix --no-bench --no-color
make test          # builds and runs everything
make clean         # removes object and dependency files
make fclean        # also removes the binary
make re            # fclean + all
```

The Makefile compiles with `-Wall -Werror -Wextra -Wpedantic -Wshadow
-std=c++17 -g3 -fsanitize=address`, so the tests also run under
AddressSanitizer.

`main.cpp` is the test program the subject requires. It runs a self-contained
test suite (no external framework) found in `tests/`:

| File                    | Covers |
|-------------------------|--------|
| `tests/tester.hpp`      | Check helpers (`check_near`, `check_matrix`, `check_throws`, …) |
| `tests/ex00_02.cpp`     | ex00 to ex02 |
| `tests/ex03_06.cpp`     | ex03 to ex06 |
| `tests/ex07_09.cpp`     | ex07 to ex09 |
| `tests/ex10_13.cpp`     | ex10 to ex13 |
| `tests/ex14.cpp`        | ex14 (projection matrix bonus) |
| `tests/regressions.cpp` | One block per fixed bug (issues #1 to #6) |
| `tests/bench.cpp`       | Complexity benchmark of every operation |

Each exercise starts with the subject's examples, followed by extra cases
(non-square shapes, identities such as `A · A⁻¹ = I`, singular matrices).
Every check prints one line, a green `✔` with the computed value or a red `✘`
with the expected and actual values, grouped under one header per exercise. Each
exercise ends with its pass count and run time.

After the checks, a benchmark times every operation on inputs of doubling size
(vectors of 256 to 4096 coordinates, matrices of 4 × 4 to 64 × 64), fits the
growth exponent `k` of `time ~ nᵏ`, and compares it with the subject's limit
(for example `O(n³)` for the determinant). Only the growth is checked, since
absolute times depend on the machine and on the `-O0` + AddressSanitizer build.
A growth above the limit is shown as a yellow warning and does not change the
exit status; an operation that gets too slow skips its larger sizes.

The run ends with a summary table: pass count and time per exercise, a progress
bar, and the list of failing suites, if any. Colors are turned off when stdout
is not a terminal, when `NO_COLOR` is set, or with `--no-color`. Floating-point results are compared with a tolerance
(`1e-5` by default). The exit status is 0 when every check passes and 1
otherwise.

### Using the library in your own code

Copy `matrix.hpp` and `vector.hpp` into your project, put their directory on
the include path, and include `vector.hpp` (it pulls in `matrix.hpp`):

```sh
g++ -std=c++17 -I path/to/matrix my_program.cpp -o my_program
```

Note that `vector.hpp` includes `<matrix.hpp>` with angle brackets, so the
directory has to be passed with `-I`.

---

## Quick start

```cpp
#include "vector.hpp"

int main()
{
    ft::vector<float, 3> u = {1., 2., 3.};
    ft::vector<float, 3> v = {4., 5., 6.};

    std::cout << u + v;                 // [5] [7] [9]
    std::cout << u.dot_product(v) << '\n';   // 32
    std::cout << u.cross_product(v);    // [-3] [6] [-3]

    ft::matrix<float, 3, 3> m = {
        {2., 0., 0.},
        {0., 2., 0.},
        {0., 0., 2.}
    };
    std::cout << m * u;                 // [2] [4] [6]
    std::cout << m.determinant() << '\n';   // 8
    std::cout << m.inverse();           // 0.5 on the diagonal
}
```

---

## Core API

### `ft::matrix<T, Rows, Cols>`

| Member                                            | Description                                       |
|---------------------------------------------------|---------------------------------------------------|
| `matrix()`                                        | Zero matrix                                       |
| `matrix({{a, b}, {c, d}})`                        | Build from nested initializer lists, row by row   |
| `matrix(int *m)`                                  | Build from a flat array of `Rows * Cols` values in row-major order |
| `matrix(const matrix &)`, `operator=`             | Copy                                              |
| `m[i][j]`                                         | Element at row `i`, column `j`                    |
| `get_rows()`, `get_columns()`                     | Dimensions                                        |
| `size()`                                          | `std::pair<int, int>{Rows, Cols}`                 |
| `is_square()`                                     | `Rows == Cols`                                    |
| `get_values()`                                    | Read-only reference to the underlying `T[Rows][Cols]` array |
| `operator==`, `operator!=`                        | Element-wise equality / inequality                |
| `operator+`, `operator-` (matrix)                 | Element-wise sum / difference ([ex00](#ex00--add-subtract-and-scale)) |
| `operator+=`, `operator-=` (matrix)               | In-place sum / difference, return `*this` by reference |
| `operator*`, `operator/` (scalar)                 | Scale every element ([ex00](#ex00--add-subtract-and-scale)) |
| `operator*=`, `operator/=` (scalar)               | In-place scaling                                  |
| `operator+`, `operator-`, `+=`, `-=` (scalar)     | Add / subtract a constant to every element        |
| `operator*` (matrix)                              | Matrix product ([ex07](#ex07--linear-map-matrix-multiplication)) |
| `lerp(v, t)`                                      | Linear interpolation towards `v` ([ex02](#ex02--linear-interpolation)) |
| `trace()`                                         | [ex08](#ex08--trace), square only                 |
| `transpose()`                                     | [ex09](#ex09--transpose)                          |
| `row_echelon()`                                   | [ex10](#ex10--row-echelon-form)                   |
| `determinant()`                                   | [ex11](#ex11--determinant), square only           |
| `inverse()`                                       | [ex12](#ex12--inverse), square only               |
| `rank()`                                          | [ex13](#ex13--rank)                               |

`operator<<` prints one row per line, e.g. `[1 2 ]`.

### `ft::vector<T, N>`

Everything from `matrix<T, N, 1>`, plus:

| Member                          | Description                                         |
|---------------------------------|-----------------------------------------------------|
| `vector()`                      | Zero vector                                         |
| `vector({a, b, c})`             | Build from a flat initializer list                  |
| `vector(int *m)`                | Build from a flat array of `N` values               |
| `vector(const matrix<T, N, 1>&)`| Convert a column matrix into a vector               |
| `v[i]`                          | i-th coordinate                                     |
| `dot_product(v)`                | [ex03](#ex03--dot-product)                          |
| `norm_1()`, `norm()`, `norm_inf()` | [ex04](#ex04--norm)                              |
| `normalize()`                   | Divide the vector in place by its Euclidean norm    |
| `cross_product(v)`              | [ex06](#ex06--cross-product), `N == 3` only         |

### Free functions

| Function                                         | Exercise |
|--------------------------------------------------|----------|
| `ft::linear_combination<T, N>({u1, u2, …}, {a1, a2, …})` | [ex01](#ex01--linear-combination) |
| `ft::lerp(u, v, t)` (scalars and matrices/vectors) | [ex02](#ex02--linear-interpolation) |
| `ft::angle_cos(u, v)`                            | [ex05](#ex05--cosine) |
| `ft::projection(fov, ratio, near, far)`          | [ex14](#ex14--bonus-projection-matrix) |

---

## Exercises

In the complexity figures below, `n` is the number of coordinates of a vector,
or the number of rows/columns of an `n × n` matrix. For `m × n` matrices both
dimensions are named explicitly. The subject's limits are quoted next to the
library's actual behaviour.

### ex00 — Add, subtract and scale

**What it computes.** The three operations that define a vector space: the sum
of two vectors (or matrices) of the same shape, their difference, and the
product of a vector (or matrix) by a scalar.

**Math.** For `u, v ∈ Kⁿ` and `a ∈ K`:

```
(u + v)ᵢ = uᵢ + vᵢ
(u − v)ᵢ = uᵢ − vᵢ
(a·u)ᵢ   = a · uᵢ
```

and the same element-wise for matrices: `(A + B)ᵢⱼ = Aᵢⱼ + Bᵢⱼ`, etc.

**Signatures.**

```cpp
matrix  operator+(const matrix &other) const;   // add
matrix  operator-(const matrix &other) const;   // sub
matrix  operator*(const T &b) const;            // scl
matrix &operator+=(const matrix &other);        // in-place add
matrix &operator-=(const matrix &other);        // in-place sub
matrix &operator*=(const T &b);                 // in-place scl
```

Since `vector` derives from `matrix`, the same operators work on vectors. Sizes
are template parameters, so adding a 2-vector to a 3-vector does not compile.

**Complexity.** Time O(n) (one pass over the `n` elements), space O(n) for the
returned copy, O(1) extra for the in-place forms. Subject limit: O(n) / O(n).

**Example.**

```cpp
ft::vector<float, 2> u = {2., 3.};
ft::vector<float, 2> v = {5., 7.};
std::cout << u + v;   // [7] [10]
std::cout << u - v;   // [-3] [-4]
std::cout << u * 2;   // [4] [6]

ft::matrix<float, 2, 2> a = {{1., 2.}, {3., 4.}};
ft::matrix<float, 2, 2> b = {{7., 4.}, {-2., 2.}};
std::cout << a + b;   // [8 6] [1 6]
std::cout << a - b;   // [-6 -2] [5 2]
std::cout << a * 2;   // [2 4] [6 8]
```

### ex01 — Linear combination

**What it computes.** A weighted sum of vectors: given vectors `u₁ … uₖ` and
scalars `λ₁ … λₖ`, the vector `λ₁u₁ + λ₂u₂ + … + λₖuₖ`.

**Math.**

```
w = Σₖ λₖ · uₖ        so      wᵢ = Σₖ λₖ · (uₖ)ᵢ
```

Each term is accumulated with `std::fma(λₖ, (uₖ)ᵢ, wᵢ)`, so each step is a
single rounding.

**Signature.**

```cpp
template <typename T, int Rows>
ft::vector<T, Rows> ft::linear_combination(
    const std::initializer_list<ft::vector<T, Rows>> &u,
    std::initializer_list<T> coefs);
```

An `assert` checks that there are as many coefficients as vectors.

**Complexity.** Time O(k·n) for `k` vectors of dimension `n`, which is O(n) in
the subject's sense (linear in the total input size). Space O(n) for the result.

**Example.**

```cpp
ft::vector<float, 3> e1 = {1., 0., 0.};
ft::vector<float, 3> e2 = {0., 1., 0.};
ft::vector<float, 3> e3 = {0., 0., 1.};
std::cout << ft::linear_combination<float, 3>({e1, e2, e3}, {10., -2., 0.5});
// [10] [-2] [0.5]

ft::vector<float, 3> u = {1., 2., 3.};
ft::vector<float, 3> v = {0., 10., -100.};
std::cout << ft::linear_combination<float, 3>({u, v}, {10., -2.});
// [10] [0] [230]
```

### ex02 — Linear interpolation

**What it computes.** The point a fraction `t` of the way from `u` to `v`.
`t = 0` gives `u`, `t = 1` gives `v`, `t = 0.5` the midpoint.

**Math.**

```
lerp(u, v, t) = u + t · (v − u)        t ∈ [0, 1]
```

This works the same for scalars, vectors and matrices.

**Signatures.**

```cpp
// scalars (float, double, …)
template <typename T> T ft::lerp(const T &u, const T &v, const T &t);

// vectors and matrices
template <int Rows, int Cols, int R, int C, typename T>
ft::matrix<T, Rows, C> ft::lerp(const ft::matrix<T, Rows, Cols> &u,
                                const ft::matrix<T, R, C> &v, const T &t);

// member form
matrix matrix::lerp(const matrix &v, T t) const;
```

The scalar version is a single `std::fma(t, v - u, u)`. The matrix version
computes `(v − u) * t + u` element-wise. Pass `t` with the same type as the
elements (e.g. `0.3f` for `float` matrices) so template deduction succeeds.

**Complexity.** Time O(n), space O(n). Subject limit: O(n) / O(n).

**Example.**

```cpp
std::cout << ft::lerp(0., 1., 0.5);    // 0.5
std::cout << ft::lerp(21., 42., 0.3);  // 27.3

ft::vector<float, 2> u = {2., 1.};
ft::vector<float, 2> v = {4., 2.};
std::cout << ft::lerp(u, v, 0.3f);     // [2.6] [1.3]

ft::matrix<float, 2, 2> a = {{2., 1.}, {3., 4.}};
ft::matrix<float, 2, 2> b = {{20., 10.}, {30., 40.}};
std::cout << ft::lerp(a, b, 0.5f);     // [11 5.5] [16.5 22]
```

### ex03 — Dot product

**What it computes.** The scalar product of two vectors of the same dimension.
Geometrically, `u · v = ‖u‖ ‖v‖ cos θ`; it is zero when the vectors are
orthogonal.

**Math.**

```
u · v = Σᵢ uᵢ · vᵢ
```

Accumulated with `std::fma(uᵢ, vᵢ, sum)`.

**Signature.**

```cpp
T vector::dot_product(const vector &b) const;
```

**Complexity.** Time O(n), space O(1). Subject limit: O(n) / O(n).

**Example.**

```cpp
ft::vector<float, 2> u = {-1., 6.};
ft::vector<float, 2> v = {3., 2.};
std::cout << u.dot_product(v);   // 9

ft::vector<float, 2> a = {1., 1.};
std::cout << a.dot_product(a);   // 2
```

### ex04 — Norm

**What it computes.** Three ways of measuring the length of a vector.

**Math.**

```
‖u‖₁ = Σᵢ |uᵢ|                 (1-norm, "Manhattan" / taxicab norm)
‖u‖  = √(Σᵢ uᵢ²)               (2-norm, Euclidean norm)
‖u‖∞ = maxᵢ |uᵢ|               (infinity norm, supremum norm)
```

The 1-norm takes the absolute value of **each** coordinate before summing, so
`‖(−1, −2)‖₁ = 3`. The Euclidean norm accumulates the squares with `std::fma`
then takes the square root with `std::sqrt`. The infinity norm uses
`std::max`.

**Signatures.**

```cpp
T    vector::norm_1()   const;   // 1-norm
T    vector::norm()     const;   // Euclidean norm
T    vector::norm_inf() const;   // infinity norm
void vector::normalize();        // u ← u / ‖u‖ (helper, not in the subject)
```

`normalize()` computes the norm once and divides every coordinate by it, so the
result has Euclidean norm 1. It is used by the projection bonus.

**Complexity.** Time O(n), space O(1) for each norm. Subject limit: O(n) / O(n).

**Example.**

```cpp
ft::vector<float, 3> u = {0., 0., 0.};
ft::vector<float, 3> v = {1., 2., 3.};
ft::vector<float, 2> w = {-1., -2.};

std::cout << u.norm_1() << ", " << u.norm() << ", " << u.norm_inf(); // 0, 0, 0
std::cout << v.norm_1() << ", " << v.norm() << ", " << v.norm_inf(); // 6, 3.74166, 3
std::cout << w.norm_1() << ", " << w.norm() << ", " << w.norm_inf(); // 3, 2.23607, 2
```

### ex05 — Cosine

**What it computes.** The cosine of the angle between two vectors: 1 when they
point the same way, 0 when orthogonal, −1 when opposite.

**Math.** From the geometric definition of the dot product:

```
cos(u, v) = (u · v) / (‖u‖ · ‖v‖)
```

The result is undefined if either vector is zero (division by zero), which the
subject allows you not to handle.

**Signature.**

```cpp
template <typename T, int Rows>
float ft::angle_cos(const ft::vector<T, Rows> &a, const ft::vector<T, Rows> &b);
```

**Complexity.** One dot product and two norms: time O(n), space O(1). Subject
limit: O(n) / O(n).

**Example.**

```cpp
ft::vector<float, 2> a = {1., 0.}, b = {1., 0.};
std::cout << ft::angle_cos(a, b);   // 1

ft::vector<float, 2> c = {1., 0.}, d = {0., 1.};
std::cout << ft::angle_cos(c, d);   // 0

ft::vector<float, 2> e = {-1., 1.}, f = {1., -1.};
std::cout << ft::angle_cos(e, f);   // -1

ft::vector<float, 2> g = {2., 1.}, h = {4., 2.};
std::cout << ft::angle_cos(g, h);   // 1

ft::vector<float, 3> i = {1., 2., 3.}, j = {4., 5., 6.};
std::cout << ft::angle_cos(i, j);   // 0.974632
```

### ex06 — Cross product

**What it computes.** For two vectors of R³, the vector orthogonal to both,
whose length is the area of the parallelogram they span and whose direction
follows the right-hand rule. It is only defined in 3 dimensions.

**Math.**

```
u × v = ( u₂v₃ − u₃v₂,
          u₃v₁ − u₁v₃,
          u₁v₂ − u₂v₁ )
```

Each coordinate is one `std::fma` (one product plus one fused product).

**Signature.**

```cpp
// only available when Rows == 3
vector vector::cross_product(const vector &b);
```

Calling it on a vector of any other dimension does not compile.

**Complexity.** Constant: 6 multiplications, 3 subtractions. Subject limit: N/A.

**Example.**

```cpp
ft::vector<float, 3> u = {0., 0., 1.}, v = {1., 0., 0.};
std::cout << u.cross_product(v);   // [0] [1] [0]

ft::vector<float, 3> a = {1., 2., 3.}, b = {4., 5., 6.};
std::cout << a.cross_product(b);   // [-3] [6] [-3]

ft::vector<float, 3> c = {4., 2., -3.}, d = {-2., -5., 16.};
std::cout << c.cross_product(d);   // [17] [-58] [-16]
```

### ex07 — Linear map, matrix multiplication

**What it computes.** Applying a linear map (a matrix) to a vector, and
composing two linear maps (multiplying two matrices).

**Math.** For `A ∈ K^{m×n}`, `B ∈ K^{n×p}`, `u ∈ Kⁿ`:

```
(Au)ᵢ  = Σⱼ Aᵢⱼ · uⱼ                (result in K^m)
(AB)ᵢⱼ = Σₖ Aᵢₖ · Bₖⱼ               (result in K^{m×p})
```

The inner dimension must match; each sum is accumulated with `std::fma`.

**Signature.** One template covers both cases, because a vector is an `n × 1`
matrix:

```cpp
template <int C, int R>
matrix<T, Rows, C> matrix::operator*(const matrix<T, R, C> &other) const;
// static_assert(Cols == R, "Unable to multiply these matrices");
```

- `mul_vec`: `matrix<T, M, N> * vector<T, N>` → `matrix<T, M, 1>` (wrap it in
  `ft::vector<T, M>(...)` to get a vector back).
- `mul_mat`: `matrix<T, M, N> * matrix<T, N, P>` → `matrix<T, M, P>`.

A mismatched inner dimension is rejected at compile time.

**Complexity.**

- `mul_vec`: time O(nm), space O(m) for the result. Subject limit: O(nm) / O(nm).
- `mul_mat`: time O(nmp), space O(mp) for the result. Subject limit: O(nmp) /
  O(nm + mp + np).

**Example.**

```cpp
ft::matrix<float, 2, 2> a = {{2., -2.}, {-2., 2.}};
ft::vector<float, 2>    u = {4., 2.};
std::cout << a * u;   // [4] [-4]

ft::matrix<float, 2, 2> m = {{3., -5.}, {6., 8.}};
ft::matrix<float, 2, 2> n = {{2., 1.}, {4., 2.}};
std::cout << m * n;   // [-14 -7] [44 22]
```

### ex08 — Trace

**What it computes.** The sum of the diagonal of a square matrix. It equals the
sum of the eigenvalues, and `tr(AB) = tr(BA)`.

**Math.**

```
tr(A) = Σᵢ Aᵢᵢ
```

**Signature.**

```cpp
// only available when Rows == Cols
T matrix::trace() const;
```

**Complexity.** Time O(n) (one pass over the diagonal), space O(1). Subject
limit: O(n).

**Example.**

```cpp
ft::matrix<float, 2, 2> a = {{1., 0.}, {0., 1.}};
std::cout << a.trace();   // 2

ft::matrix<float, 3, 3> b = {{2., -5., 0.}, {4., 3., 7.}, {-2., 3., 4.}};
std::cout << b.trace();   // 9

ft::matrix<float, 3, 3> c = {{-2., -8., 4.}, {1., -23., 4.}, {0., 6., 4.}};
std::cout << c.trace();   // -21
```

### ex09 — Transpose

**What it computes.** The matrix mirrored along its main diagonal: rows become
columns. An `m × n` matrix becomes `n × m`.

**Math.**

```
(Aᵀ)ᵢⱼ = Aⱼᵢ
```

**Signature.**

```cpp
matrix<T, Cols, Rows> matrix::transpose() const;
```

The return type has swapped dimensions, so the shape is checked by the
compiler.

**Complexity.** Time O(nm) assignments, space O(nm) for the result. Subject
limit: O(nm) / O(nm).

**Example.**

```cpp
ft::matrix<float, 2, 3> a = {{1., 2., 3.}, {4., 5., 6.}};
std::cout << a.transpose();
// [1 4 ]
// [2 5 ]
// [3 6 ]
```

### ex10 — Row-echelon form

**What it computes.** The (reduced) row-echelon form of a matrix, obtained by
Gauss-Jordan elimination. It is the basis for solving linear systems and for
computing rank, determinant and inverse.

**Math.** A matrix is in reduced row-echelon form when:

1. every all-zero row is at the bottom;
2. the first non-zero entry of each row (its *pivot*) is 1 and is strictly to
   the right of the pivot of the row above;
3. each pivot is the only non-zero entry in its column.

The algorithm walks the columns left to right. For each column it picks the row
with the largest absolute value as pivot (partial pivoting, for numerical
stability), skips the column if that value is zero within tolerance, swaps the
pivot row up, divides it by the pivot so the pivot becomes 1, and subtracts a
multiple of it from every other row to clear the rest of the column. Only the
three elementary row operations are used, so the row space (and the rank) is
preserved.

**Signature.**

```cpp
matrix matrix::row_echelon() const;
```

Works on any `m × n` matrix and returns a new matrix of the same shape.

**Complexity.** For each of at most `min(m, n)` pivots, every row is updated
across every column: time O(m · n · min(m, n)), i.e. O(n³) for a square matrix.
Space O(n²) for the copy. Subject limit: O(n³) / O(n²).

**Example.**

```cpp
ft::matrix<float, 2, 2> a = {{1., 2.}, {3., 4.}};
std::cout << a.row_echelon();
// [1 0 ]
// [0 1 ]

ft::matrix<float, 2, 2> b = {{1., 2.}, {2., 4.}};
std::cout << b.row_echelon();
// [1 2 ]
// [0 0 ]

ft::matrix<float, 3, 5> c = {
    {8., 5., -2., 4., 28.},
    {4., 2.5, 20., 4., -4.},
    {8., 5., 1., 4., 17.}
};
std::cout << c.row_echelon();
// [1 0.625 0 0 -12.1667 ]
// [0 0 1 0 -3.66667 ]
// [0 0 0 1 29.5 ]
```

### ex11 — Determinant

**What it computes.** The determinant of a square matrix: the signed factor by
which the linear map scales volumes. It is zero exactly when the matrix is
singular (not invertible), and negative when the map flips orientation.

**Math.** The library uses Gaussian elimination with partial pivoting. A copy
of the matrix is reduced to upper triangular form `U` with two row operations:

- adding a multiple of one row to another, which leaves the determinant
  unchanged;
- swapping two rows, which flips its sign.

The determinant of a triangular matrix is the product of its diagonal, so

```
det(A) = (−1)ˢ · U₀₀ · U₁₁ · … · Uₙ₋₁,ₙ₋₁
```

where `s` is the number of row swaps. For each column, the row with the largest
absolute value at or below the diagonal is chosen as the pivot, which keeps the
multipliers at most 1 in magnitude and limits rounding error. If every candidate
is exactly zero, the column has no pivot, the matrix is singular, and the
function returns 0 straight away. Row updates use `std::fma`, the only math
function the subject allows for this exercise.

**Signature.**

```cpp
// only available when Rows == Cols
T matrix::determinant() const;
```

**Complexity.** O(n³) time: for each of the `n` columns, every row below the
pivot is updated across the remaining columns. O(n²) space: one copy of the
matrix. Both are within the subject's limits.

**Example.**

```cpp
ft::matrix<float, 2, 2> a = {{1., -1.}, {-1., 1.}};
std::cout << a.determinant();   // 0

ft::matrix<float, 3, 3> b = {{2., 0., 0.}, {0., 2., 0.}, {0., 0., 2.}};
std::cout << b.determinant();   // 8

ft::matrix<float, 3, 3> c = {{8., 5., -2.}, {4., 7., 20.}, {7., 6., 1.}};
std::cout << c.determinant();   // -174

ft::matrix<float, 4, 4> d = {
    {8., 5., -2., 4.},
    {4., 2.5, 20., 4.},
    {8., 5., 1., 4.},
    {28., -4., 17., 1.}
};
std::cout << d.determinant();   // 1032
```

### ex12 — Inverse

**What it computes.** The matrix `A⁻¹` such that `A · A⁻¹ = A⁻¹ · A = I`. It
exists only when `det(A) ≠ 0`.

**Math.** Gauss-Jordan elimination on the augmented matrix `[A | I]`:
every row operation that turns `A` into `I` is applied to `I` too, which turns
it into `A⁻¹`.

```
[A | I]  →  row operations  →  [I | A⁻¹]
```

For each column the row with the largest absolute pivot is swapped into place
(partial pivoting), the pivot row is divided by the pivot, and the column is
eliminated from every other row with `std::fma`.

**Signature.**

```cpp
// only available when Rows == Cols
matrix matrix::inverse() const;   // throws std::runtime_error if singular
```

If a pivot is zero (within the tolerance described in
[Numerical notes](#numerical-notes)) the matrix is singular and the function
throws `std::runtime_error("Matrix is singular and cannot be inverted")`. This
is the C++ equivalent of the subject's `Result<Matrix<K>>`.

**Complexity.** Time O(n³) (n pivots, each touching n rows of 2n entries),
space O(n²) for the working copy and the result. Subject limit: O(n³) / O(n²).

**Example.**

```cpp
ft::matrix<float, 3, 3> a = {{2., 0., 0.}, {0., 2., 0.}, {0., 0., 2.}};
std::cout << a.inverse();
// [0.5 0 0 ]
// [0 0.5 0 ]
// [0 0 0.5 ]

ft::matrix<float, 3, 3> b = {{8., 5., -2.}, {4., 7., 20.}, {7., 6., 1.}};
std::cout << b.inverse();
// [0.649425 0.0977011 -0.655172 ]
// [-0.781609 -0.126437 0.965517 ]
// [0.143678 0.0747126 -0.206897 ]

ft::matrix<float, 2, 2> s = {{1., 2.}, {2., 4.}};
try { s.inverse(); }
catch (const std::runtime_error &e) { std::cerr << e.what(); }
```

### ex13 — Rank

**What it computes.** The dimension of the image of the linear map, i.e. the
number of linearly independent rows (or columns).

**Math.** Reduce the matrix to row-echelon form; the rank is the number of
non-zero rows:

```
rank(A) = #{ i : row i of rref(A) is not all zeros }
```

A coefficient counts as non-zero when its absolute value is at least `1e-6`,
so rows that are zero up to rounding error are not counted.

**Signature.**

```cpp
int matrix::rank() const;
```

**Complexity.** Dominated by `row_echelon()`: time O(n³), plus an O(nm) scan.
Subject limit: O(n³).

**Example.**

```cpp
ft::matrix<float, 3, 3> a = {{1., 0., 0.}, {0., 1., 0.}, {0., 0., 1.}};
std::cout << a.rank();   // 3

ft::matrix<float, 3, 4> b = {{1., 2., 0., 0.}, {2., 4., 0., 0.}, {-1., 2., 1., 1.}};
std::cout << b.rank();   // 2

ft::matrix<float, 4, 3> c = {{8., 5., -2.}, {4., 7., 20.}, {7., 6., 1.}, {21., 18., 7.}};
std::cout << c.rank();   // 3
```

### ex14 — Bonus: projection matrix

**What it computes.** A 4 × 4 perspective projection matrix, the
"camera-to-screen" matrix `P` of the rendering pipeline `s = P · V · M · p`,
built from:

- `fov`: vertical field-of-view angle of the vision cone, in radians;
- `ratio`: window width / height;
- `near`, `far`: distances of the near and far clipping planes.

**Math.** With `f = 1 / tan(fov / 2)` and the subject's display conventions
(NDC in `[−1, 1]` for X and Y, `[0, 1]` for Z, right-handed camera looking down
−Z):

```
     ⎡ f/ratio  0        0                    0                  ⎤
P =  ⎢ 0        f        0                    0                  ⎥
     ⎢ 0        0        far / (near − far)   far·near / (near − far) ⎥
     ⎣ 0        0       −1                    0                  ⎦
```

The display program expects the matrix in **column-major** order, so
`ft::projection` returns `Pᵀ`: element `[i][j]` holds `P` at row `j`, column
`i`, and printing it row by row gives the 16 numbers column by column. To apply
it to a camera-space point yourself, use `projection(...).transpose() * p`.

**Signature.**

```cpp
ft::matrix<float, 4, 4> ft::projection(float fov, float ratio, float near, float far);
```

**Example.**

```cpp
// fov = 90° gives f = 1 / tan(45°) = 1
std::cout << ft::projection(M_PI / 2, 1., 1., 10.);
// [1 0 0 0 ]
// [0 1 0 0 ]
// [0 0 -1.11111 -1 ]
// [0 0 -1.11111 0 ]
```

The tests also check the matrix through its effect on points: the near plane
maps to depth 0 and the far plane to 1, the edges of the field of view map to
±1, and a point twice as far away appears half as big.

**Complexity.** Time O(1), space O(1). Allowed functions: `tan` and `fma`. No
complexity limit.

### ex15 — Bonus: complex vector spaces

> **Not implemented yet.**

**What it asks.** Redo every exercise with the scalar field `K = ℂ` instead of
`ℝ`.

**What it would take here.** The templates are already generic in `T`, so most
operations compile with `std::complex<float>` once the code avoids
real-only functions:

- `std::fma` and the `<` comparisons in `abs_val` and pivot selection are not defined for complex
  numbers in the same way; they need complex-aware replacements;
- the dot product becomes the Hermitian inner product `⟨u, v⟩ = Σ uᵢ · conj(vᵢ)`;
- norms return a real number (`|z| = √(z · conj(z))`);
- pivot selection compares magnitudes `|z|`, and "is zero" tests the magnitude;
- `angle_cos` is only meaningful for the real part of the inner product.

No complexity limit.

---

## Numerical notes

- **Fused multiply-add.** Wherever the subject allows it, products are
  accumulated with `std::fma(a, b, c)`, which computes `a·b + c` with a single
  rounding instead of two. This improves accuracy for dot products, matrix
  products and elimination steps.
- **Zero tolerance.** Floating-point elimination rarely produces exact zeros.
  Pivot selection, the singularity check in `inverse()` and the non-zero-row
  test in `rank()` treat any value with `|x| < 1e-6` as zero.
- **Equality.** `operator==` compares element by element with exact equality,
  and `operator!=` is its negation. Use a tolerance yourself when comparing
  computed floating-point results.
- **Partial pivoting.** `row_echelon()` and `inverse()` always pick the
  largest available pivot in absolute value, which keeps the multipliers at
  most 1 in magnitude and limits error growth.

---

## Summary table

| Ex | Operation              | API                                   | Time             | Subject limit (time / space) | Status |
|----|------------------------|---------------------------------------|------------------|------------------------------|--------|
| 00 | Add, subtract, scale   | `+`, `-`, `*` (scalar), `+=`, `-=`, `*=` | O(n)          | O(n) / O(n)                  | Done |
| 01 | Linear combination     | `ft::linear_combination`              | O(n)             | O(n) / O(n)                  | Done |
| 02 | Linear interpolation   | `ft::lerp`, `matrix::lerp`            | O(n)             | O(n) / O(n)                  | Done |
| 03 | Dot product            | `vector::dot_product`                 | O(n)             | O(n) / O(n)                  | Done |
| 04 | Norms                  | `norm_1`, `norm`, `norm_inf`          | O(n)             | O(n) / O(n)                  | Done |
| 05 | Cosine                 | `ft::angle_cos`                       | O(n)             | O(n) / O(n)                  | Done |
| 06 | Cross product          | `vector::cross_product`               | O(1)             | N/A                          | Done |
| 07 | Matrix × vector / matrix | `matrix::operator*`                 | O(nm) / O(nmp)   | O(nm) / O(nmp)               | Done |
| 08 | Trace                  | `matrix::trace`                       | O(n)             | O(n) / N/A                   | Done |
| 09 | Transpose              | `matrix::transpose`                   | O(nm)            | O(nm) / O(nm)                | Done |
| 10 | Row-echelon form       | `matrix::row_echelon`                 | O(n³)            | O(n³) / O(n²)                | Done |
| 11 | Determinant            | `matrix::determinant`                 | O(n³)            | O(n³) / O(n²)                | Done |
| 12 | Inverse                | `matrix::inverse`                     | O(n³)            | O(n³) / O(n²)                | Done |
| 13 | Rank                   | `matrix::rank`                        | O(n³)            | O(n³) / N/A                  | Done |
| 14 | Projection (bonus)     | `ft::projection`                      | O(1)             | N/A                          | Done |
| 15 | Complex numbers (bonus)| `T = std::complex<float>`             | —                | N/A                          | Not implemented |
