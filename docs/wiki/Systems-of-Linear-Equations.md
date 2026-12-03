# Interlude: systems of linear equations

The subject pauses before ex10 to explain *why* row-echelon form matters. The
answer: it is how you solve systems of linear equations, and the
[determinant](Determinant.md), [inverse](Inverse.md) and [rank](Rank.md) all
fall out of the same computation.

## From equations to a matrix

A system of $m$ linear equations in $n$ unknowns,

```math
\begin{cases}
\phantom{-}2x + \phantom{2}y - \phantom{2}z = \phantom{-}8 \\
-3x - \phantom{2}y + 2z = -11 \\
-2x + \phantom{2}y + 2z = -3
\end{cases}
```

is the single matrix equation $Ax = b$:

```math
\underbrace{\begin{pmatrix} 2 & 1 & -1 \\ -3 & -1 & 2 \\ -2 & 1 & 2 \end{pmatrix}}_{A}
\underbrace{\begin{pmatrix} x \\ y \\ z \end{pmatrix}}_{x}
= \underbrace{\begin{pmatrix} 8 \\ -11 \\ -3 \end{pmatrix}}_{b}.
```

Two readings of the same question:

- **rows**: each equation is a line (in 2D) or a plane (in 3D); the solutions
  are the points on **all** of them at once;
- **columns**: which [linear combination](Linear-Combination.md) of the
  columns of $A$ gives $b$? Is $b$ in their span?

## Three possible outcomes

![One, none or infinitely many solutions](images/interlude-systems.svg)

Every linear system has **exactly one** solution, **no** solution, or
**infinitely many**. Never "exactly two". (If $x$ and $y$ are both solutions,
so is every point on the line through them.)

| Outcome | Rows picture | What [ex10](Row-Echelon-Form.md) shows |
|---------|--------------|----------------------------|
| one solution | lines cross at one point | a pivot in every column |
| no solution | parallel lines | a row $0 = c$ with $c \ne 0$ |
| infinitely many | the same line twice | a column without pivot: a free variable |

For a square $A$, "exactly one solution for every $b$" is the same as
"$\det A \ne 0$", "$A$ is invertible" and "$\operatorname{rank} A = n$".

## Solving: elimination

You are allowed three moves, which never change the set of solutions:

1. **swap** two equations;
2. **multiply** an equation by a non-zero number;
3. **add** a multiple of one equation to another.

Applied to the **augmented matrix** $[A \mid b]$ in a systematic way, they turn
the system into a "staircase" (row-echelon form) that you can read from the
bottom up. For the system above:

```math
\left(\begin{array}{ccc|c} 2 & 1 & -1 & 8 \\ -3 & -1 & 2 & -11 \\ -2 & 1 & 2 & -3 \end{array}\right)
\;\longrightarrow\;
\left(\begin{array}{ccc|c} 1 & 0 & 0 & 2 \\ 0 & 1 & 0 & 3 \\ 0 & 0 & 1 & -1 \end{array}\right)
```

so $x = 2$, $y = 3$, $z = -1$. The details are on the next page,
[Row-echelon form](Row-Echelon-Form.md).

## Where it is used

- **Circuits**: Kirchhoff's laws give one linear equation per loop and node.
- **Structural engineering**: forces in a bridge's beams at equilibrium.
- **Chemistry**: balancing reaction equations.
- **Economics**: equilibrium prices and input-output models.
- **Computer graphics**: intersecting a ray with a plane or a triangle.
- **Data fitting**: finding the polynomial through given points, or the best
  approximate solution when there are more equations than unknowns (least
  squares, see [Transpose](Transpose.md)).
- **Simulation**: physics engines and finite-element solvers solve huge sparse
  linear systems at every time step.
