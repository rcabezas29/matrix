# ex12: Inverse

The inverse of a square matrix $A$ is the matrix $A^{-1}$ that **undoes** it:
apply $A$, then $A^{-1}$, and every vector is back where it started.

![A map and its inverse](images/ex12-inverse.svg)

## Definition

$A^{-1}$ is the unique matrix such that

```math
A^{-1} A = A A^{-1} = I_n .
```

It exists only when $A$ is square and $\det A \ne 0$. Such a matrix is called
**invertible** (or *non-singular*). If $\det A = 0$, $A$ squashes space into a
lower dimension (see [Determinant](Determinant.md)) and many points land on
the same image, so there is no way to know where to send them back.

Solving a system becomes "multiplying by the inverse":
$Ax = b \iff x = A^{-1} b$.

## How to compute it

### 2 × 2: a formula

```math
\begin{pmatrix} a & b \\ c & d \end{pmatrix}^{-1}
= \frac{1}{ad - bc} \begin{pmatrix} d & -b \\ -c & a \end{pmatrix}.
```

Swap the diagonal, negate the other two, divide by the determinant. For
example

```math
\begin{pmatrix} 4 & 7 \\ 2 & 6 \end{pmatrix}^{-1}
= \frac{1}{24 - 14} \begin{pmatrix} 6 & -7 \\ -2 & 4 \end{pmatrix}
= \begin{pmatrix} 0.6 & -0.7 \\ -0.2 & 0.4 \end{pmatrix}.
```

### Any size: Gauss–Jordan on $[A \mid I]$

Write $A$ and the identity side by side and run
[row reduction](Row-Echelon-Form.md) on the whole thing. When the left half
becomes $I$, the right half is $A^{-1}$:

```math
[\,A \mid I\,] \;\xrightarrow{\text{row operations}}\; [\,I \mid A^{-1}\,].
```

Why it works: each row operation is a multiplication on the left by some
matrix $E_k$. If $E_k \cdots E_1 A = I$, then $E_k \cdots E_1 = A^{-1}$, and
applying the same operations to $I$ builds exactly that product. If a column
has no pivot along the way, $A$ is singular and has no inverse. Cost: $O(n^3)$.

### Adjugate formula

$A^{-1} = \frac{1}{\det A} \operatorname{adj}(A)$, where the adjugate is the
transpose of the matrix of cofactors. Elegant, and the 2 × 2 formula is a
special case, but too slow for large matrices.

## Worked examples (from the subject)

```math
\begin{pmatrix} 1 & 0 & 0 \\ 0 & 1 & 0 \\ 0 & 0 & 1 \end{pmatrix}^{-1} = \begin{pmatrix} 1 & 0 & 0 \\ 0 & 1 & 0 \\ 0 & 0 & 1 \end{pmatrix},
\qquad
\begin{pmatrix} 2 & 0 & 0 \\ 0 & 2 & 0 \\ 0 & 0 & 2 \end{pmatrix}^{-1} = \begin{pmatrix} 0.5 & 0 & 0 \\ 0 & 0.5 & 0 \\ 0 & 0 & 0.5 \end{pmatrix}
```

```math
\begin{pmatrix} 8 & 5 & -2 \\ 4 & 7 & 20 \\ 7 & 6 & 1 \end{pmatrix}^{-1}
\approx \begin{pmatrix} 0.649425 & 0.097701 & -0.655172 \\ -0.781609 & -0.126437 & 0.965517 \\ 0.143678 & 0.074713 & -0.206897 \end{pmatrix}
```

(Its determinant is $-174$, and indeed every entry is a multiple of $1/174$:
$0.649425 = 113/174$.)

## Properties

- $(A^{-1})^{-1} = A$.
- $(AB)^{-1} = B^{-1} A^{-1}$: undo in the **reverse order** (to undo "put on
  socks, then shoes", take off the shoes first).
- $(A^T)^{-1} = (A^{-1})^T$ and $\det(A^{-1}) = 1 / \det A$.
- For a **rotation** (orthogonal) matrix, $A^{-1} = A^T$: no computation needed.
- For a diagonal matrix, invert each diagonal entry.

> [!TIP]
> In numerical code you rarely compute $A^{-1}$ just to solve $Ax = b$.
> Elimination on $[A \mid b]$ (or an LU decomposition) is cheaper and more
> accurate. Compute the inverse when you really need the matrix itself, like a
> camera's view matrix.

## Where it is used

- **Graphics**: the view matrix is the inverse of the camera's placement in the
  world; converting a mouse click on screen back into a 3D ray ("picking")
  uses the inverse of the projection × view matrix; normals are transformed by
  the inverse-transpose of the model matrix.
- **Robotics**: inverse kinematics and switching between coordinate frames
  (world frame ↔ robot frame ↔ camera frame).
- **Cryptography**: the Hill cipher encrypts blocks of letters with a matrix
  (mod 26) and decrypts with its inverse.
- **Statistics**: the least-squares solution $(X^T X)^{-1} X^T y$; the inverse
  covariance matrix in the Mahalanobis distance and Gaussian distributions.
- **Economics**: the Leontief inverse $(I - A)^{-1}$ gives the total production
  needed to meet a final demand.
- **Control and signal processing**: Kalman filters invert small covariance
  matrices at every step to fuse sensor readings (GPS, phone motion sensors).
