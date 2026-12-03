# ex03: Dot product

The dot product (or **inner product**) takes two vectors and returns **one
number** that says how much they point in the same direction. It is the
operation that brings *geometry* (lengths and angles) into linear algebra.

![Dot product as a projection](images/ex03-dot-product.svg)

## Definition

Algebraic form, for $u, v \in \mathbb{R}^n$:

```math
u \cdot v = \langle u, v \rangle = \sum_{i=1}^{n} u_i v_i = u_1 v_1 + u_2 v_2 + \dots + u_n v_n .
```

Geometric form, where $\theta$ is the angle between the two arrows:

```math
u \cdot v = \lVert u \rVert \, \lVert v \rVert \cos\theta .
```

The two definitions always agree (this follows from the law of cosines). The
first is how you *compute* it; the second is how you *understand* it.

In matrix notation, with column vectors, $u \cdot v = u^T v$ (a $1 \times n$
row times an $n \times 1$ column, see [ex09](Transpose.md)).

## Intuition: shadows

Shine a light perpendicular to $v$. The **shadow** that $u$ casts on the line
of $v$ has signed length $\lVert u \rVert \cos\theta$ (the green segment in the
picture). The dot product is that shadow's length times the length of $v$.

So the **sign** tells you the rough direction:

![Sign of the dot product](images/ex03-dot-sign.svg)

| $u \cdot v$ | Angle | Meaning |
|-------------|-------|---------|
| $> 0$ | $\theta < 90°$ | they point roughly the same way |
| $= 0$ | $\theta = 90°$ | they are **orthogonal** (perpendicular) |
| $< 0$ | $\theta > 90°$ | they point roughly in opposite ways |

## Worked examples

```math
\begin{pmatrix} 0 \\ 0 \end{pmatrix} \cdot \begin{pmatrix} 1 \\ 1 \end{pmatrix} = 0,
\qquad
\begin{pmatrix} 1 \\ 1 \end{pmatrix} \cdot \begin{pmatrix} 1 \\ 1 \end{pmatrix} = 1 + 1 = 2,
\qquad
\begin{pmatrix} -1 \\ 6 \end{pmatrix} \cdot \begin{pmatrix} 3 \\ 2 \end{pmatrix} = -3 + 12 = 9 .
```

Orthogonality check: $(1, 2) \cdot (2, -1) = 2 - 2 = 0$, so these two vectors
are perpendicular.

## Properties

- **Symmetric**: $u \cdot v = v \cdot u$.
- **Linear** in each argument: $(au + bw) \cdot v = a(u \cdot v) + b(w \cdot v)$.
- **Positive**: $v \cdot v = \lVert v \rVert_2^2 \ge 0$, and it is $0$ only for $v = 0$.
  This is how the Euclidean [norm](Norms.md) is defined.
- **Cauchy–Schwarz inequality**: $\lvert u \cdot v \rvert \le \lVert u \rVert \, \lVert v \rVert$.
  It guarantees the [cosine](Cosine.md) stays in $[-1, 1]$.
- **Projection**: the component of $u$ along $v$ is
  ```math
  \operatorname{proj}_v(u) = \frac{u \cdot v}{v \cdot v}\, v .
  ```
- Cost: $n$ multiplications and $n - 1$ additions, so $O(n)$ (a chain of
  `fma`s).

> [!NOTE]
> Over complex numbers the definition needs a conjugate,
> $\langle u, v \rangle = \sum u_i \overline{v_i}$, otherwise $v \cdot v$ could be
> negative or complex. See [Complex vector spaces](Complex-Vector-Spaces.md).

## Where it is used

- **Lighting in 3D graphics** (Lambert shading): the brightness of a surface is
  $\max(0, n \cdot \ell)$ where $n$ is the surface normal and $\ell$ the
  direction to the light. Faces turned toward the light are bright, faces turned
  away are dark.
- **Back-face culling and "is it in front of me?"**: in a game, an enemy is in
  front of the player if $\text{forward} \cdot (\text{enemy} - \text{player}) > 0$.
- **Physics**: work $= F \cdot d$ (force times displacement, only the component
  along the motion counts).
- **Search and recommendation**: documents, songs and users are turned into
  vectors (embeddings); the dot product measures how relevant one is to another.
- **Neural networks**: every neuron computes a dot product $w \cdot x + b$;
  "attention" in transformers is a big table of dot products between queries
  and keys.
- **Statistics**: covariance and correlation are dot products of centered data.
- **Signal processing**: correlating a signal with a pattern (matched filters,
  Fourier coefficients) is a dot product.
