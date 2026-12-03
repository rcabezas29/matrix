# ex13: Rank

The rank of a matrix is **the number of dimensions that survive the linear
map**: the dimension of the space of all outputs $\{Ax\}$.

![Rank 3, 2 and 1 maps applied to a cloud of points](images/ex13-rank.svg)

The same cloud of 3D points, sent through three different 3 × 3 matrices: a
rank-3 matrix keeps it a 3D cloud, a rank-2 matrix flattens it onto a plane, a
rank-1 matrix collapses it onto a line.

## Equivalent definitions

All of these give the same number $\operatorname{rank}(A)$:

- the dimension of the **image** (column space) of $A$;
- the maximum number of **linearly independent columns**;
- the maximum number of **linearly independent rows** (so
  $\operatorname{rank} A = \operatorname{rank} A^T$, which is not obvious!);
- the number of **pivots** (non-zero rows) in its
  [row-echelon form](Row-Echelon-Form.md). This is how you compute it, in
  $O(n^3)$.

For an $m \times n$ matrix, $\operatorname{rank} A \le \min(m, n)$. If equality
holds the matrix has **full rank**; otherwise it is **rank-deficient**.

## Rank–nullity theorem

What does not survive goes into the **kernel** (null space)
$\ker A = \{x : Ax = 0\}$, the directions that are crushed to zero. The
dimensions add up:

```math
\operatorname{rank}(A) + \dim \ker(A) = n \quad (\text{number of columns}).
```

In the rank-2 picture, one direction (the kernel) is crushed and two survive:
$2 + 1 = 3$.

## Worked examples (from the subject)

```math
\operatorname{rank}\begin{pmatrix} 1 & 0 & 0 \\ 0 & 1 & 0 \\ 0 & 0 & 1 \end{pmatrix} = 3,
\qquad
\operatorname{rank}\begin{pmatrix} 1 & 2 & 0 & 0 \\ 2 & 4 & 0 & 0 \\ -1 & 2 & 1 & 1 \end{pmatrix} = 2,
\qquad
\operatorname{rank}\begin{pmatrix} 8 & 5 & -2 \\ 4 & 7 & 20 \\ 7 & 6 & 1 \\ 21 & 18 & 7 \end{pmatrix} = 3.
```

In the middle one, row 2 is twice row 1, so only two rows are independent.
In the last one there are four rows but only three columns, so the rank is at
most 3, and it reaches it.

## Rank and linear systems

For $Ax = b$ with $A$ of size $m \times n$
(see [Systems of linear equations](Systems-of-Linear-Equations.md)):

- a solution exists $\iff \operatorname{rank}(A) = \operatorname{rank}([A \mid b])$
  ($b$ is in the column space);
- if it exists, it is unique $\iff \operatorname{rank}(A) = n$ (no free variables);
- a square matrix is invertible $\iff \operatorname{rank}(A) = n \iff \det A \ne 0$.

## Properties

- $\operatorname{rank}(AB) \le \min(\operatorname{rank} A, \operatorname{rank} B)$:
  a chain of maps can never recover dimensions lost along the way.
- Multiplying by an invertible matrix doesn't change the rank.
- $\operatorname{rank}(A^T A) = \operatorname{rank}(A)$.
- A matrix of rank $r$ can be written as a sum of $r$ "outer products"
  $u_i v_i^T$, and no fewer.

## Where it is used

- **Data compression and denoising**: the SVD finds the best low-rank
  approximation of a matrix. An image or a data table that is "approximately
  rank 20" can be stored with far fewer numbers (this is the idea behind PCA
  and latent semantic analysis).
- **Recommendation systems**: the Netflix-prize style "matrix factorization"
  assumes the user × movie rating matrix has low rank (a few hidden tastes).
- **Fine-tuning large AI models (LoRA)**: instead of updating a huge weight
  matrix, you learn a low-rank update $W + UV^T$, which is much cheaper.
- **Control theory**: a system is controllable/observable iff certain matrices
  have full rank.
- **Computer vision**: the fundamental matrix linking two camera views has rank
  2; multi-view 3D reconstruction relies on rank constraints.
- **Detecting redundancy**: in a data set, rank deficiency means some features
  are exact combinations of others (multicollinearity in regression).
