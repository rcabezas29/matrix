# ex09: Transpose

The transpose **flips a matrix over its main diagonal**: rows become columns
and columns become rows.

![Transpose turns columns into rows](images/ex09-transpose.svg)

## Definition

For $A \in \mathbb{K}^{m \times n}$, the transpose $A^T \in \mathbb{K}^{n \times m}$ is

```math
(A^T)_{ij} = a_{ji}.
```

```math
\begin{pmatrix} a & b & c \\ d & e & f \end{pmatrix}^T = \begin{pmatrix} a & d \\ b & e \\ c & f \end{pmatrix}.
```

The diagonal stays in place; everything else is mirrored across it. Cost: one
copy per entry, $O(mn)$.

The transpose of a column vector is a **row vector**, which is how the
[dot product](Dot-Product.md) is written as a matrix product:

```math
u \cdot v = u^T v = \begin{pmatrix} u_1 & \cdots & u_n \end{pmatrix} \begin{pmatrix} v_1 \\ \vdots \\ v_n \end{pmatrix}.
```

## Worked examples

```math
\begin{pmatrix} 1 & 2 \\ 3 & 4 \end{pmatrix}^T = \begin{pmatrix} 1 & 3 \\ 2 & 4 \end{pmatrix},
\qquad
\begin{pmatrix} 1 & 2 & 3 \\ 4 & 5 & 6 \end{pmatrix}^T = \begin{pmatrix} 1 & 4 \\ 2 & 5 \\ 3 & 6 \end{pmatrix}.
```

## Properties

- $(A^T)^T = A$.
- $(A + B)^T = A^T + B^T$ and $(kA)^T = k A^T$.
- $(AB)^T = B^T A^T$: the order **reverses** (like taking off socks and shoes).
- $\det(A^T) = \det(A)$ and $\operatorname{rank}(A^T) = \operatorname{rank}(A)$:
  a matrix has as many independent rows as independent columns.
- $(A^{-1})^T = (A^T)^{-1}$.
- **The key geometric fact**: $(Au) \cdot v = u \cdot (A^T v)$. The transpose
  is the map that "moves $A$ to the other side" of a dot product.

## Special matrices defined with the transpose

| Name | Condition | Geometric meaning |
|------|-----------|-------------------|
| **Symmetric** | $A^T = A$ | stretches along perpendicular axes (it has an orthogonal basis of eigenvectors) |
| **Skew-symmetric** | $A^T = -A$ | infinitesimal rotations; $u \times v$ is a skew-symmetric matrix times $v$ |
| **Orthogonal** | $A^T A = I$, so $A^{-1} = A^T$ | rotations and reflections: they preserve lengths and angles |

The last line is very practical: inverting a rotation matrix costs nothing,
you just transpose it.

Also, $A^T A$ is always symmetric, and is the matrix behind least squares and
covariance (below).

## Row-major and column-major

Computers store a 2D table in 1D memory either row after row (**row-major**,
C/C++ arrays) or column after column (**column-major**, OpenGL, Fortran,
MATLAB). Reading row-major data as column-major gives you the transpose. That
is exactly the trap the subject warns about in
[ex14](Projection-Matrix.md): the display program expects column-major order.

## Where it is used

- **Statistics**: if $X$ holds one data point per row (centered), the
  covariance matrix is $\frac{1}{n-1} X^T X$.
- **Least squares / linear regression**: the best-fit coefficients solve the
  *normal equations* $X^T X \beta = X^T y$.
- **Graphics**: inverting rotation matrices; transforming normals with the
  inverse-transpose of the model matrix so they stay perpendicular to
  surfaces after a non-uniform scale.
- **Neural networks**: backpropagation through a layer $y = Wx$ sends gradients
  back with $W^T$.
- **Graphs**: transposing an adjacency matrix reverses every edge of a directed
  graph.
