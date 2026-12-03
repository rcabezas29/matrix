# Vector spaces, matrices and linear maps

Before any exercise, it helps to know what the "objects" are. Linear algebra
studies three things:

- **scalars**: plain numbers, taken from a *field* $\mathbb{K}$ (usually $\mathbb{R}$);
- **vectors**: things you can add together and multiply by scalars;
- **linear maps**: functions between vectors that respect those two operations,
  which in finite dimension are written as **matrices**.

## Scalars: the field $\mathbb{K}$

A field is a set of numbers where you can add, subtract, multiply and divide
(except by 0), with the usual rules. $\mathbb{R}$ (real numbers), $\mathbb{Q}$
(fractions) and $\mathbb{C}$ (complex numbers) are fields. $\mathbb{Z}$
(integers) is not, because $1 / 2$ is not an integer.

The subject writes every signature with a generic `K` precisely so that the
same code works over $\mathbb{R}$ and over $\mathbb{C}$
(see [Complex vector spaces](Complex-Vector-Spaces.md)).

## Vectors

The concrete picture: a vector of $\mathbb{R}^n$ is a list of $n$ numbers,
written as a column:

```math
v = \begin{pmatrix} v_1 \\ v_2 \\ \vdots \\ v_n \end{pmatrix} \in \mathbb{R}^n
```

There are two complementary ways to *see* it:

- **as an arrow** starting at the origin and ending at the point
  $(v_1, \dots, v_n)$. Good for geometry: directions, lengths, angles;
- **as a list of measurements**, such as (height, weight, age) of a person, or
  the (red, green, blue) intensities of a pixel. Good for data: the "space" is
  abstract, but all the operations still make sense.

### The abstract definition

A **vector space** over $\mathbb{K}$ is any set $V$ with an addition
$u + v$ and a scalar multiplication $k \cdot v$ such that, for all
$u, v, w \in V$ and $a, b \in \mathbb{K}$:

| Rule | Formula |
|------|---------|
| addition is associative | $(u + v) + w = u + (v + w)$ |
| addition is commutative | $u + v = v + u$ |
| there is a zero vector | $v + 0 = v$ |
| every vector has an opposite | $v + (-v) = 0$ |
| scalars distribute over vectors | $a(u + v) = au + av$ |
| vectors distribute over scalars | $(a + b)v = av + bv$ |
| scalar multiplication is compatible | $a(bv) = (ab)v$ |
| 1 does nothing | $1 \cdot v = v$ |

This list matters because many things that are not "lists of numbers" satisfy
it, and so everything in this wiki applies to them too:

- **polynomials** of degree at most $n$ (add them, scale them);
- **functions** $f : \mathbb{R} \to \mathbb{R}$ (sound signals, for example);
- **matrices** of a given size (you can add and scale them, see
  [ex00](Add-Subtract-Scale.md));
- **images** of a given resolution (one number per pixel per channel).

## Basis and dimension

A **basis** is a set of vectors $b_1, \dots, b_n$ such that every vector can be
written in exactly one way as a [linear combination](Linear-Combination.md)

```math
v = x_1 b_1 + x_2 b_2 + \dots + x_n b_n .
```

The numbers $x_1, \dots, x_n$ are the **coordinates** of $v$ in that basis, and
$n$ (the number of vectors in any basis) is the **dimension** of the space.

The **standard basis** of $\mathbb{R}^n$ is $e_1 = (1, 0, \dots, 0)$,
$e_2 = (0, 1, 0, \dots, 0)$, …, $e_n = (0, \dots, 0, 1)$. With it, the
coordinates of a vector are just its entries.

## Matrices

A matrix of $\mathbb{K}^{m \times n}$ is a rectangular table with $m$ rows and
$n$ columns:

```math
A = \begin{pmatrix}
a_{11} & a_{12} & \cdots & a_{1n} \\
a_{21} & a_{22} & \cdots & a_{2n} \\
\vdots & \vdots & \ddots & \vdots \\
a_{m1} & a_{m2} & \cdots & a_{mn}
\end{pmatrix}
```

A column vector of $\mathbb{K}^n$ is just an $n \times 1$ matrix. (The library
uses exactly this idea: `ft::vector<T, N>` is a `ft::matrix<T, N, 1>`.)

## Linear maps

A function $f : \mathbb{K}^n \to \mathbb{K}^m$ is **linear** when it respects
addition and scaling:

```math
f(u + v) = f(u) + f(v), \qquad f(k \cdot v) = k \cdot f(v).
```

Geometrically, a linear map keeps the origin fixed, keeps straight lines
straight, and keeps parallel lines parallel and evenly spaced. Rotations,
reflections, stretches and shears are linear; translations are **not**
(they move the origin). See [Projection matrix](Projection-Matrix.md) for the
"homogeneous coordinates" trick that turns translations into linear maps anyway.

The key fact of the whole subject:

> **Every linear map $\mathbb{K}^n \to \mathbb{K}^m$ is "multiply by some
> $m \times n$ matrix", and every matrix defines a linear map.**
> The columns of the matrix are the images of the basis vectors
> $f(e_1), \dots, f(e_n)$.

So "matrix" and "linear map" are two views of the same thing. Matrix
multiplication is composition of maps, the determinant is how much the map
scales volume, the inverse is the map that undoes it, the rank is how many
dimensions survive. The rest of the wiki unpacks each of these.

## Where it is used

Almost everywhere numbers come in groups:

- **graphics and games**: positions, velocities, colors, normals are vectors;
  every camera move or object rotation is a matrix;
- **physics**: forces, fields, quantum states (complex vectors);
- **machine learning**: a data set is a matrix (one row per example), a neural
  network layer is a matrix multiplication followed by a non-linearity;
- **signal processing**: sounds and images are vectors, filters are linear maps.
