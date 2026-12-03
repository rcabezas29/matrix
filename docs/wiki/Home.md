# Enter the Matrix: the maths behind the library

This wiki explains the **linear algebra** behind every function of the project,
not the C++ implementation. Each page follows the same shape:

1. **Intuition**: what the operation *means*, usually with a picture.
2. **Definition**: the precise formula.
3. **Worked examples**: numbers you can check by hand (most of them are the
   subject's own test cases).
4. **Properties**: the rules that make the operation useful.
5. **Where it is used**: real-world uses in graphics, physics, data science…

> [!TIP]
> If you only have an hour, watch 3Blue1Brown's
> [*Essence of linear algebra*](https://www.3blue1brown.com/topics/linear-algebra)
> series first (the subject recommends it too) and then come back here. Most
> pictures in this wiki follow the same "vectors are arrows, matrices move
> space" point of view.

## Map of the wiki

The pages are in the order of the subject's exercises. Each one builds on the
previous ones.

```mermaid
flowchart LR
    VS[Vector spaces] --> E00[ex00 Add, subtract, scale]
    E00 --> E01[ex01 Linear combination]
    E01 --> E02[ex02 Linear interpolation]
    E00 --> E03[ex03 Dot product]
    E03 --> E04[ex04 Norms]
    E04 --> E05[ex05 Cosine]
    E03 --> E06[ex06 Cross product]
    E01 --> E07[ex07 Matrix multiplication]
    E07 --> E08[ex08 Trace]
    E07 --> E09[ex09 Transpose]
    E07 --> SYS[Systems of equations]
    SYS --> E10[ex10 Row-echelon form]
    E10 --> E11[ex11 Determinant]
    E10 --> E12[ex12 Inverse]
    E10 --> E13[ex13 Rank]
    E07 --> E14[ex14 Projection matrix]
    E03 --> E15[ex15 Complex vector spaces]
```

| # | Page | One-line idea |
|---|------|---------------|
| | [Vector spaces](Vector-Spaces.md) | The playground: vectors, scalars, matrices and linear maps |
| ex00 | [Add, subtract and scale](Add-Subtract-Scale.md) | Move arrows tip to tail, stretch them |
| ex01 | [Linear combination](Linear-Combination.md) | Build any vector from a few "ingredients" |
| ex02 | [Linear interpolation](Linear-Interpolation.md) | Slide smoothly from one value to another |
| ex03 | [Dot product](Dot-Product.md) | How much two vectors point the same way |
| ex04 | [Norms](Norms.md) | Three ways to measure a vector's length |
| ex05 | [Cosine](Cosine.md) | The angle between two vectors, as a number in $[-1, 1]$ |
| ex06 | [Cross product](Cross-Product.md) | A vector perpendicular to two others, sized by their area |
| ex07 | [Linear maps and matrix multiplication](Matrix-Multiplication.md) | Matrices are functions that move space |
| ex08 | [Trace](Trace.md) | Sum of the diagonal, and what it secretly measures |
| ex09 | [Transpose](Transpose.md) | Swap rows and columns |
| | [Systems of linear equations](Systems-of-Linear-Equations.md) | Why we want row-echelon form at all |
| ex10 | [Row-echelon form](Row-Echelon-Form.md) | Gaussian elimination, the workhorse algorithm |
| ex11 | [Determinant](Determinant.md) | How much a matrix scales area or volume |
| ex12 | [Inverse](Inverse.md) | Undo a linear map |
| ex13 | [Rank](Rank.md) | How many dimensions survive a linear map |
| ex14 | [Projection matrix](Projection-Matrix.md) | Turn a 3D scene into a 2D picture |
| ex15 | [Complex vector spaces](Complex-Vector-Spaces.md) | Same algebra, with complex numbers as scalars |

## Notation used everywhere

| Symbol | Meaning |
|--------|---------|
| $\mathbb{K}$ | the field of scalars: $\mathbb{R}$ (real numbers) for ex00 to ex14, $\mathbb{C}$ for ex15 |
| $u, v, w$ | vectors, always written as **columns** |
| $a, b, k, t, \lambda$ | scalars (plain numbers) |
| $A, B, M$ | matrices; $a_{ij}$ is the entry in row $i$, column $j$ |
| $\mathbb{K}^n$ | vectors with $n$ coordinates |
| $\mathbb{K}^{m \times n}$ | matrices with $m$ rows and $n$ columns |
| $e_1, \dots, e_n$ | the standard basis: $e_i$ has a 1 in position $i$ and 0 elsewhere |
| $I_n$ | the $n \times n$ identity matrix |
| $A^T$, $A^{-1}$ | transpose and inverse of $A$ |
| $\lVert v \rVert$ | norm (length) of $v$ |

## Further reading

- 3Blue1Brown, [*Essence of linear algebra*](https://www.3blue1brown.com/topics/linear-algebra) (videos, very visual).
- Gilbert Strang, [*MIT 18.06 Linear Algebra*](https://ocw.mit.edu/courses/18-06-linear-algebra-spring-2010/) (free lectures and notes).
- Sheldon Axler, [*Linear Algebra Done Right*](https://linear.axler.net/) (free PDF, more abstract).
- Jim Hefferon, [*Linear Algebra*](https://hefferon.net/linearalgebra/) (free textbook with many exercises).
