# ex07: Linear maps and matrix multiplication

This is the most important page of the wiki. **A matrix is a function that
moves space**, and multiplying matrices is **doing one move after another**.

## A matrix is a linear map

Take a [linear map](Vector-Spaces.md#linear-maps) $f$ of the plane. Because
$f$ respects addition and scaling, knowing where it sends the two basis vectors
$e_1 = (1, 0)$ and $e_2 = (0, 1)$ is enough to know where it sends **every**
vector:

```math
f\begin{pmatrix} x \\ y \end{pmatrix} = f(x\,e_1 + y\,e_2) = x\,f(e_1) + y\,f(e_2).
```

So we store $f(e_1)$ and $f(e_2)$ as the **columns** of a matrix, and that
matrix *is* the map. Watch what four simple matrices do to the grid and to the
unit square (yellow):

![Four linear maps acting on the grid](images/ex07-linear-maps.svg)

Reading a matrix: **column $j$ = where the $j$-th basis vector lands**. The
rotation matrix $`\begin{pmatrix} 0 & -1 \\ 1 & 0 \end{pmatrix}`$ sends $e_1$ to
$(0, 1)$ and $e_2$ to $(-1, 0)$: a quarter turn counter-clockwise.

## Matrix × vector

For $A \in \mathbb{K}^{m \times n}$ and $v \in \mathbb{K}^n$, the result
$Av \in \mathbb{K}^m$ has entries

```math
(Av)_i = \sum_{j=1}^{n} a_{ij} v_j .
```

Two equivalent ways to see it:

- **by rows**: entry $i$ is the [dot product](Dot-Product.md) of row $i$ of
  $A$ with $v$;
- **by columns**: $Av$ is the [linear combination](Linear-Combination.md) of
  the columns of $A$ with coefficients $v_1, \dots, v_n$, exactly the formula
  above for $f(x, y)$.

The sizes must fit: an $m \times n$ matrix eats vectors of size $n$ and
returns vectors of size $m$.

### Examples

```math
\begin{pmatrix} 2 & 0 \\ 0 & 2 \end{pmatrix} \begin{pmatrix} 4 \\ 2 \end{pmatrix} = \begin{pmatrix} 8 \\ 4 \end{pmatrix}
\quad \text{(scale by 2)},
\qquad
\begin{pmatrix} 2 & -2 \\ -2 & 2 \end{pmatrix} \begin{pmatrix} 4 \\ 2 \end{pmatrix} = \begin{pmatrix} 8 - 4 \\ -8 + 4 \end{pmatrix} = \begin{pmatrix} 4 \\ -4 \end{pmatrix}.
```

## Matrix × matrix

If $B$ is a map $\mathbb{K}^p \to \mathbb{K}^n$ and $A$ a map
$\mathbb{K}^n \to \mathbb{K}^m$, then "first $B$, then $A$" is a map
$\mathbb{K}^p \to \mathbb{K}^m$ whose matrix is the product $AB$:

```math
(AB)\,v = A\,(B\,v), \qquad (AB)_{ij} = \sum_{k=1}^{n} a_{ik}\, b_{kj} .
```

Entry $(i, j)$ is **row $i$ of $A$ · column $j$ of $B$**:

![Row times column](images/ex07-matmul.svg)

The inner sizes must match ($m \times \mathbf{n}$ times $\mathbf{n} \times p$)
and the result has the outer sizes ($m \times p$).

### Example

```math
\begin{pmatrix} 3 & -5 \\ 6 & 8 \end{pmatrix} \begin{pmatrix} 2 & 1 \\ 4 & 2 \end{pmatrix}
= \begin{pmatrix} 3 \cdot 2 + (-5) \cdot 4 & 3 \cdot 1 + (-5) \cdot 2 \\ 6 \cdot 2 + 8 \cdot 4 & 6 \cdot 1 + 8 \cdot 2 \end{pmatrix}
= \begin{pmatrix} -14 & -7 \\ 44 & 22 \end{pmatrix}.
```

## Properties

- **Associative**: $(AB)C = A(BC)$. Composing three moves gives the same result
  however you group them. This is why a whole chain of transformations can be
  pre-multiplied into a single matrix.
- **Distributive**: $A(B + C) = AB + AC$.
- **Not commutative**: in general $AB \ne BA$. Rotating then stretching is not
  the same as stretching then rotating. Try it with the rotation and stretch
  matrices above.
- **Identity**: $I_n$ (ones on the diagonal) is the "do nothing" map:
  $AI = IA = A$.
- Interaction with other operations: $(AB)^T = B^T A^T$,
  $(AB)^{-1} = B^{-1} A^{-1}$, $\det(AB) = \det A \cdot \det B$.
- **Cost**: matrix × vector is $O(mn)$, matrix × matrix is $O(mnp)$, so
  $O(n^3)$ for square matrices. (Clever algorithms such as Strassen's do
  slightly better, but the naive one is what the subject asks for.)

## Where it is used

- **3D graphics**: every vertex of every model goes through
  $s = P \cdot V \cdot M \cdot p$ (model, view, [projection](Projection-Matrix.md)),
  millions of times per frame. GPUs are, at heart, matrix-multiplication
  machines.
- **Robotics**: the position of a robot arm's hand is the product of one
  transform per joint ("forward kinematics").
- **Neural networks**: a dense layer is $y = \sigma(Wx + b)$; training and
  running large language models is dominated by huge matrix products.
- **Markov chains**: if $P$ holds transition probabilities, $P^k v$ is the
  probability distribution after $k$ steps (PageRank is built on this).
- **Systems of equations**: $Ax = b$ is a compact way to write $m$ linear
  equations in $n$ unknowns (see
  [Systems of linear equations](Systems-of-Linear-Equations.md)).
- **Image processing**: color-space conversions (RGB to YUV), rotations and
  resizes of images.
- **Economics**: Leontief input-output models of how industries consume each
  other's products.
