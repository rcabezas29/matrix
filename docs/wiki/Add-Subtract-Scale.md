# ex00: Add, subtract and scale

The two operations that *define* a vector space. Everything else in linear
algebra is built from them.

![Vector addition, subtraction and scaling](images/ex00-add-sub-scale.svg)

## Intuition

- **Addition** $u + v$: walk along $u$, then along $v$. Where you end up is
  $u + v$. Doing it in the other order gives the same point, which is why the
  two paths form a **parallelogram** (left picture).
- **Subtraction** $u - v$: the arrow that goes *from the tip of $v$ to the tip
  of $u$*. It answers "how do I get from $v$ to $u$?" (middle picture).
- **Scaling** $k \cdot u$: stretch the arrow by a factor $k$. If $k > 1$ it
  gets longer, if $0 < k < 1$ shorter, if $k < 0$ it flips direction, and
  $0 \cdot u$ is the zero vector (right picture).

## Definition

Everything happens **coordinate by coordinate**. For $u, v \in \mathbb{K}^n$
and $k \in \mathbb{K}$:

```math
u + v = \begin{pmatrix} u_1 + v_1 \\ \vdots \\ u_n + v_n \end{pmatrix},
\qquad
u - v = \begin{pmatrix} u_1 - v_1 \\ \vdots \\ u_n - v_n \end{pmatrix},
\qquad
k\,u = \begin{pmatrix} k\,u_1 \\ \vdots \\ k\,u_n \end{pmatrix}.
```

Matrices work exactly the same way, entry by entry:
$(A + B)_{ij} = a_{ij} + b_{ij}$ and $(kA)_{ij} = k\,a_{ij}$.
Both operands must have the **same size**: adding a vector of $\mathbb{R}^2$
to a vector of $\mathbb{R}^3$ makes no sense.

## Worked examples

Vectors:

```math
\begin{pmatrix} 2 \\ 3 \end{pmatrix} + \begin{pmatrix} 5 \\ 7 \end{pmatrix} = \begin{pmatrix} 7 \\ 10 \end{pmatrix},
\qquad
\begin{pmatrix} 2 \\ 3 \end{pmatrix} - \begin{pmatrix} 5 \\ 7 \end{pmatrix} = \begin{pmatrix} -3 \\ -4 \end{pmatrix},
\qquad
2 \begin{pmatrix} 2 \\ 3 \end{pmatrix} = \begin{pmatrix} 4 \\ 6 \end{pmatrix}.
```

Matrices (the subject's example):

```math
\begin{pmatrix} 1 & 2 \\ 3 & 4 \end{pmatrix} + \begin{pmatrix} 7 & 4 \\ -2 & 2 \end{pmatrix} = \begin{pmatrix} 8 & 6 \\ 1 & 6 \end{pmatrix},
\qquad
\begin{pmatrix} 1 & 2 \\ 3 & 4 \end{pmatrix} - \begin{pmatrix} 7 & 4 \\ -2 & 2 \end{pmatrix} = \begin{pmatrix} -6 & -2 \\ 5 & 2 \end{pmatrix},
\qquad
2 \begin{pmatrix} 1 & 2 \\ 3 & 4 \end{pmatrix} = \begin{pmatrix} 2 & 4 \\ 6 & 8 \end{pmatrix}.
```

## Properties

- $u + v = v + u$ and $(u + v) + w = u + (v + w)$: order and grouping don't matter.
- $u - v = u + (-1)\,v$: subtraction is just addition of a scaled vector.
- $k(u + v) = ku + kv$ and $(a + b)u = au + bu$: scaling distributes.
- Cost: one operation per coordinate, so $O(n)$ for vectors and $O(mn)$ for
  $m \times n$ matrices. You cannot do better, since every entry must be touched.

## Where it is used

- **Physics and games**: new position = position + velocity × time step
  (`pos = pos + dt * vel`). Forces acting on a body add up as vectors.
- **Displacement**: $u - v$ is the vector from point $v$ to point $u$. A
  turret aims at an enemy using `enemy_pos - turret_pos`.
- **Colors**: brightening an image is scaling every RGB vector; blending two
  layers is adding them.
- **Data**: subtracting the mean vector from every data point ("centering") is
  the first step of most statistics and machine-learning pipelines.
- **Gradient descent**: $w \leftarrow w - \eta \, \nabla L(w)$ is one
  subtraction and one scaling, repeated millions of times when training a
  neural network.
