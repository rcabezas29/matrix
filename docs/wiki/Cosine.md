# ex05: Cosine

The cosine of the angle between two vectors tells you **how aligned** they are,
ignoring how long they are. It is the [dot product](Dot-Product.md) of the two
vectors after both are normalized to length 1.

![cos θ as a function of the angle](images/ex05-cosine.svg)

## Definition

From the geometric form of the dot product,
$u \cdot v = \lVert u \rVert \lVert v \rVert \cos\theta$, so for non-zero $u, v$:

```math
\cos(u, v) = \frac{u \cdot v}{\lVert u \rVert_2 \, \lVert v \rVert_2} .
```

It is undefined if either vector is zero (a zero vector has no direction).

By the Cauchy–Schwarz inequality the result is always in $[-1, 1]$, and the
angle itself is $\theta = \arccos(\cos(u, v)) \in [0°, 180°]$.

## Reading the value

| $\cos(u, v)$ | Angle | Meaning |
|--------------|-------|---------|
| $1$ | $0°$ | same direction (one is a positive multiple of the other) |
| $\approx 0.7$ | $45°$ | fairly aligned |
| $0$ | $90°$ | orthogonal, "unrelated" |
| $-1$ | $180°$ | exactly opposite directions |

## Worked examples

```math
\cos\!\left(\begin{pmatrix} 1 \\ 0 \end{pmatrix}, \begin{pmatrix} 1 \\ 0 \end{pmatrix}\right) = 1,
\qquad
\cos\!\left(\begin{pmatrix} 1 \\ 0 \end{pmatrix}, \begin{pmatrix} 0 \\ 1 \end{pmatrix}\right) = 0,
\qquad
\cos\!\left(\begin{pmatrix} -1 \\ 1 \end{pmatrix}, \begin{pmatrix} 1 \\ -1 \end{pmatrix}\right) = -1 .
```

Length doesn't matter, only direction:

```math
\cos\!\left(\begin{pmatrix} 2 \\ 1 \end{pmatrix}, \begin{pmatrix} 4 \\ 2 \end{pmatrix}\right) = \frac{8 + 2}{\sqrt{5}\,\sqrt{20}} = \frac{10}{10} = 1 .
```

A 3D example:

```math
\cos\!\left(\begin{pmatrix} 1 \\ 2 \\ 3 \end{pmatrix}, \begin{pmatrix} 4 \\ 5 \\ 6 \end{pmatrix}\right)
= \frac{4 + 10 + 18}{\sqrt{14}\,\sqrt{77}} = \frac{32}{\sqrt{1078}} \approx 0.974632 .
```

## Properties

- **Scale invariant**: $\cos(a u, b v) = \cos(u, v)$ for $a, b > 0$; flipping
  one sign flips the result.
- **Symmetric**: $\cos(u, v) = \cos(v, u)$.
- The **cosine distance** $1 - \cos(u, v)$ is often used as a dissimilarity
  score (it is 0 for identical directions, 2 for opposite ones).

## Where it is used

- **Text and semantic search**: documents become vectors of word counts or
  embeddings. A long article and a short summary about the same topic have very
  different lengths but similar directions, so cosine similarity ranks them as
  close. This is the default similarity in most vector databases and
  retrieval-augmented generation (RAG) systems.
- **Recommendation systems**: "users who liked similar things" compares users'
  rating vectors by cosine.
- **Face and voice recognition**: two embeddings with cosine above a threshold
  are declared the same person.
- **Graphics**: the angle between a surface normal and the light or the viewer
  drives shading (Lambert, Phong, Fresnel effects); "field of view" checks
  compare $\cos\theta$ with $\cos(\text{fov} / 2)$ without ever calling
  `acos`.
- **Physics**: the component of a force along a slope is
  $\lVert F \rVert \cos\theta$.
