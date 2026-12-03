# ex10: Row-echelon form

Row-echelon form is what **Gaussian elimination** produces: a matrix shaped
like a staircase, from which you can read solutions of linear systems, the
[rank](Rank.md), the [determinant](Determinant.md) and the [inverse](Inverse.md).
It is the workhorse algorithm of linear algebra.

![The staircase shape of reduced row-echelon form](images/ex10-row-echelon.svg)

## Definitions

A matrix is in **row-echelon form** (REF) when:

1. all zero rows are at the bottom;
2. the first non-zero entry of each row, its **pivot**, is strictly to the
   right of the pivot of the row above.

That gives the staircase (orange line above). It is in **reduced row-echelon
form** (RREF) if, in addition:

3. every pivot is $1$;
4. each pivot is the only non-zero entry in its column.

The REF of a matrix is not unique, but its **RREF is unique**. The subject's
expected outputs are reduced row-echelon forms.

## The three row operations

Each is reversible and doesn't change the solutions of $Ax = b$ (see
[Systems of linear equations](Systems-of-Linear-Equations.md)):

| Operation | Notation | Effect on the determinant |
|-----------|----------|---------------------------|
| swap two rows | $R_i \leftrightarrow R_j$ | multiplies it by $-1$ |
| scale a row by $k \ne 0$ | $R_i \leftarrow k R_i$ | multiplies it by $k$ |
| add a multiple of another row | $R_i \leftarrow R_i + k R_j$ | no change |

## The algorithm (Gauss–Jordan)

```text
pivot_row = 0
for each column c, left to right:
    find a row r >= pivot_row with a non-zero entry in column c
    if none: continue to the next column (no pivot here)
    swap row r and row pivot_row
    divide row pivot_row by its entry in column c        -> pivot becomes 1
    for every other row i:
        row i -= (row i's entry in column c) * row pivot_row   -> zeros above and below
    pivot_row += 1
```

In floating point, choose as pivot the entry with the **largest absolute
value** in the column (*partial pivoting*), and treat tiny values as zero.
Dividing by a tiny pivot amplifies rounding errors.

Cost: for an $m \times n$ matrix, $O(m \cdot n \cdot \min(m, n))$, i.e. $O(n^3)$
for a square matrix.

## Worked example, step by step

The system from the interlude, as an augmented matrix:

```math
\left(\begin{array}{ccc|c} 2 & 1 & -1 & 8 \\ -3 & -1 & 2 & -11 \\ -2 & 1 & 2 & -3 \end{array}\right)
\xrightarrow[\substack{R_2 \leftarrow R_2 + 3R_1 \\ R_3 \leftarrow R_3 + 2R_1}]{R_1 \leftarrow R_1 / 2}
\left(\begin{array}{ccc|c} 1 & 0.5 & -0.5 & 4 \\ 0 & 0.5 & 0.5 & 1 \\ 0 & 2 & 1 & 5 \end{array}\right)
```

```math
\xrightarrow[\substack{R_1 \leftarrow R_1 - 0.5R_2 \\ R_3 \leftarrow R_3 - 2R_2}]{R_2 \leftarrow 2R_2}
\left(\begin{array}{ccc|c} 1 & 0 & -1 & 3 \\ 0 & 1 & 1 & 2 \\ 0 & 0 & -1 & 1 \end{array}\right)
\xrightarrow[\substack{R_1 \leftarrow R_1 + R_3 \\ R_2 \leftarrow R_2 - R_3}]{R_3 \leftarrow -R_3}
\left(\begin{array}{ccc|c} 1 & 0 & 0 & 2 \\ 0 & 1 & 0 & 3 \\ 0 & 0 & 1 & -1 \end{array}\right)
```

The solution can be read directly: $x = 2$, $y = 3$, $z = -1$.

## More examples (from the subject)

```math
\begin{pmatrix} 1 & 0 & 0 \\ 0 & 1 & 0 \\ 0 & 0 & 1 \end{pmatrix} \to \begin{pmatrix} 1 & 0 & 0 \\ 0 & 1 & 0 \\ 0 & 0 & 1 \end{pmatrix},
\qquad
\begin{pmatrix} 1 & 2 \\ 3 & 4 \end{pmatrix} \to \begin{pmatrix} 1 & 0 \\ 0 & 1 \end{pmatrix},
\qquad
\begin{pmatrix} 1 & 2 \\ 2 & 4 \end{pmatrix} \to \begin{pmatrix} 1 & 2 \\ 0 & 0 \end{pmatrix}.
```

The last one has a zero row: the second row was twice the first, so it carried
no new information (rank 1).

```math
\begin{pmatrix} 8 & 5 & -2 & 4 & 28 \\ 4 & 2.5 & 20 & 4 & -4 \\ 8 & 5 & 1 & 4 & 17 \end{pmatrix}
\to
\begin{pmatrix} 1 & 0.625 & 0 & 0 & -12.1666667 \\ 0 & 0 & 1 & 0 & -3.6666667 \\ 0 & 0 & 0 & 1 & 29.5 \end{pmatrix}
```

Here column 2 has no pivot (it is $0.625 \times$ column 1): if this were a
system, the second unknown would be a **free variable**.

## What you can read from the result

- **Solutions of $Ax = b$**: row-reduce $[A \mid b]$; a row
  $(0 \cdots 0 \mid c)$ with $c \ne 0$ means no solution; columns without pivot
  are free variables (infinitely many solutions); otherwise exactly one.
- **[Rank](Rank.md)**: the number of pivots (non-zero rows).
- **[Determinant](Determinant.md)**: product of the pivots of the
  (non-reduced) REF, times $-1$ per row swap.
- **[Inverse](Inverse.md)**: row-reduce $[A \mid I]$ into $[I \mid A^{-1}]$.
- **Basis of the column space**: the columns of the *original* matrix where the
  pivots are.

## Where it is used

- Every **linear solver** for small dense systems is a form of Gaussian
  elimination; in practice it is packaged as the **LU decomposition**
  $PA = LU$ (LAPACK's `getrf`, NumPy's `linalg.solve`).
- **Computer algebra systems**, **circuit simulators** (SPICE), **structural
  analysis**.
- **Error-correcting codes and cryptography**: the same algorithm over finite
  fields decodes Hamming codes, breaks weak ciphers (Hill cipher) and solves the
  linear systems of QR-code Reed–Solomon decoding.
- **Chemistry**: balancing reactions by finding the null space of a
  composition matrix.
