# ex01: Linear combination

A linear combination is the only thing you can build with the two operations of
[ex00](Add-Subtract-Scale.md): **scale some vectors, then add them up**.

![A linear combination on the lattice spanned by two vectors](images/ex01-linear-combination.svg)

## Intuition

Think of the vectors $u_1, \dots, u_k$ as **ingredients** and the scalars
$\lambda_1, \dots, \lambda_k$ as a **recipe**: "take 2 of $u_1$ and 1.5 of
$u_2$". In the picture, walking 2 steps along $u_1$ and then 1.5 steps along
$u_2$ lands on the green vector.

Changing the recipe moves the result around. The set of **all** vectors you can
reach with some recipe is called the **span** of the ingredients:

- the span of one non-zero vector is a line through the origin;
- the span of two non-parallel vectors in $\mathbb{R}^2$ is the whole plane
  (the grid in the picture extends forever);
- the span of two vectors in $\mathbb{R}^3$ is a plane, unless they are parallel.

## Definition

Given vectors $u_1, \dots, u_k \in \mathbb{K}^n$ and scalars
$\lambda_1, \dots, \lambda_k \in \mathbb{K}$:

```math
\lambda_1 u_1 + \lambda_2 u_2 + \dots + \lambda_k u_k = \sum_{i=1}^{k} \lambda_i u_i .
```

Coordinate $j$ of the result is $\sum_i \lambda_i (u_i)_j$, a sum of products.
That is why the subject allows the **fused multiply-add** (`fma`) here: it
computes $a \cdot b + c$ in one step with a single rounding, which is both faster
and more precise.

## Worked examples

With the standard basis, the coefficients are simply the coordinates:

```math
10\,e_1 - 2\,e_2 + 0.5\,e_3
= 10 \begin{pmatrix} 1 \\ 0 \\ 0 \end{pmatrix} - 2 \begin{pmatrix} 0 \\ 1 \\ 0 \end{pmatrix} + 0.5 \begin{pmatrix} 0 \\ 0 \\ 1 \end{pmatrix}
= \begin{pmatrix} 10 \\ -2 \\ 0.5 \end{pmatrix}.
```

With other vectors:

```math
10 \begin{pmatrix} 1 \\ 2 \\ 3 \end{pmatrix} - 2 \begin{pmatrix} 0 \\ 10 \\ -100 \end{pmatrix}
= \begin{pmatrix} 10 \\ 20 \\ 30 \end{pmatrix} + \begin{pmatrix} 0 \\ -20 \\ 200 \end{pmatrix}
= \begin{pmatrix} 10 \\ 0 \\ 230 \end{pmatrix}.
```

## Key ideas that come from it

### Linear independence

Vectors are **linearly independent** if the only recipe that gives the zero
vector is "all coefficients zero":

```math
\lambda_1 u_1 + \dots + \lambda_k u_k = 0 \implies \lambda_1 = \dots = \lambda_k = 0 .
```

Otherwise one of them is a combination of the others and is "redundant": it
adds nothing to the span. For example $(1, 2)$ and $(2, 4)$ are dependent,
because $2 \cdot (1, 2) - 1 \cdot (2, 4) = 0$.

### Basis and coordinates

A set of independent vectors that spans the whole space is a **basis**. Then
every vector has **exactly one** recipe, and that recipe is its list of
coordinates. Changing basis means writing the same vector with a different
recipe.

### Matrix times vector

Multiplying a matrix by a vector *is* a linear combination of the matrix's
columns, with the vector's entries as coefficients:

```math
\begin{pmatrix} 1 & 0 \\ 2 & 10 \\ 3 & -100 \end{pmatrix} \begin{pmatrix} 10 \\ -2 \end{pmatrix}
= 10 \begin{pmatrix} 1 \\ 2 \\ 3 \end{pmatrix} - 2 \begin{pmatrix} 0 \\ 10 \\ -100 \end{pmatrix}.
```

This is the bridge to [ex07](Matrix-Multiplication.md).

## Where it is used

- **Color mixing**: every color on your screen is
  $r \cdot \text{red} + g \cdot \text{green} + b \cdot \text{blue}$.
- **Recipes and diets**: "how many grams of each food give these nutrient
  totals?" is solving for the coefficients of a linear combination.
- **Animation (blend shapes)**: a character's face is
  $\text{neutral} + 0.7 \cdot \text{smile} + 0.2 \cdot \text{blink}$, each
  shape being a vector of vertex positions.
- **Machine learning**: a linear model predicts
  $y = w_1 x_1 + \dots + w_n x_n$; a neuron computes a linear combination of
  its inputs before its activation function.
- **Finance**: a portfolio's return is the linear combination of the assets'
  returns weighted by how much you hold of each.
