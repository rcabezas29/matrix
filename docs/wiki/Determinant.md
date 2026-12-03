# ex11: Determinant

The determinant of a square matrix is **the factor by which the linear map
scales area (in 2D) or volume (in 3D and above)**, with a sign that says
whether it flips orientation.

![Determinants as area scaling](images/ex11-determinant.svg)

In each picture the dashed square is the unit square and the yellow shape is
where the matrix sends it. Its area is $\lvert \det A \rvert$.

## Reading the value

| $\det A$ | What the map does |
|----------|-------------------|
| $> 1$ | expands area/volume |
| between $0$ and $1$ | shrinks it |
| $< 0$ | also **flips orientation** (like a mirror: counter-clockwise becomes clockwise) |
| $= 0$ | **squashes space** into a lower dimension (a plane onto a line, space onto a plane). Information is lost, so the map **cannot be undone**: $A$ is not invertible |

## Formulas

### 2 × 2

```math
\det \begin{pmatrix} a & b \\ c & d \end{pmatrix} = ad - bc .
```

(This is the area of the parallelogram spanned by the columns $(a, c)$ and
$(b, d)$, with a sign.)

### 3 × 3 (rule of Sarrus / first-row expansion)

```math
\det \begin{pmatrix} a & b & c \\ d & e & f \\ g & h & i \end{pmatrix}
= a(ei - fh) - b(di - fg) + c(dh - eg).
```

It is the signed volume of the box built on the three columns, and equals the
scalar triple product $(c_1 \times c_2) \cdot c_3$ of the
[cross product](Cross-Product.md) page.

### Any size: cofactor (Laplace) expansion

```math
\det A = \sum_{j=1}^{n} (-1)^{1+j}\, a_{1j}\, \det(A_{1j}),
```

where $A_{1j}$ is $A$ without row 1 and column $j$. Clean, but the cost grows
like $n!$, so it is only practical up to about $4 \times 4$.

### Any size, fast: elimination

Bring $A$ to (non-reduced) [row-echelon form](Row-Echelon-Form.md) using only
"add a multiple of a row" (no change) and row swaps (sign flip). The result is
triangular, and the determinant of a triangular matrix is the **product of its
diagonal**:

```math
\det A = (-1)^{\#\text{swaps}} \cdot u_{11} u_{22} \cdots u_{nn}. \qquad O(n^3).
```

## Worked examples

```math
\det\begin{pmatrix} 1 & -1 \\ -1 & 1 \end{pmatrix} = 1 - 1 = 0
\quad \text{(columns are opposite: everything lands on one line)},
```

```math
\det\begin{pmatrix} 2 & 0 & 0 \\ 0 & 2 & 0 \\ 0 & 0 & 2 \end{pmatrix} = 8
\quad \text{(doubling every side multiplies volume by } 2^3\text{)},
```

```math
\det\begin{pmatrix} 8 & 5 & -2 \\ 4 & 7 & 20 \\ 7 & 6 & 1 \end{pmatrix}
= 8(7 - 120) - 5(4 - 140) + (-2)(24 - 49) = -904 + 680 + 50 = -174,
```

```math
\det\begin{pmatrix} 8 & 5 & -2 & 4 \\ 4 & 2.5 & 20 & 4 \\ 8 & 5 & 1 & 4 \\ 28 & -4 & 17 & 1 \end{pmatrix} = 1032 .
```

## Properties

- $\det I = 1$.
- **Multiplicative**: $\det(AB) = \det A \cdot \det B$. Scaling volume by
  $\det B$ then by $\det A$ scales it by the product.
- $\det(A^{-1}) = 1 / \det A$ and $\det(A^T) = \det A$.
- $\det(kA) = k^n \det A$ for an $n \times n$ matrix (careful: not $k \det A$).
- Swapping two rows (or columns) flips the sign; a repeated or zero row gives 0.
- $\det A \ne 0 \iff A$ is invertible $\iff$ its columns are linearly
  independent $\iff \operatorname{rank} A = n$.
- $\det A$ is the **product of the eigenvalues** (while the [trace](Trace.md)
  is their sum).

## Where it is used

- **Invertibility test**: before solving $Ax = b$ or inverting, check that
  $\det A$ is not (close to) zero.
- **Geometry**: area of a triangle $\frac{1}{2}\lvert\det(B - A, C - A)\rvert$,
  orientation tests (is a polygon clockwise? is a point left of a line?),
  volume of a tetrahedron.
- **Change of variables in integrals**: the Jacobian determinant tells how a
  coordinate change stretches area; it is why polar coordinates have the factor
  $r$ in $r\,dr\,d\theta$.
- **Graphics**: a model matrix with negative determinant mirrors the mesh, so
  the engine must flip the triangle winding order to keep back-face culling
  correct.
- **Eigenvalues**: they are the roots of $\det(A - \lambda I) = 0$.
- **Cramer's rule**: an explicit (but slow) formula for solutions of small
  linear systems as ratios of determinants.
