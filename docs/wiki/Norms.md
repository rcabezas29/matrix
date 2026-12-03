# ex04: Norms

A norm measures the **size** (length) of a vector. There is more than one
reasonable way to do it, and the subject asks for the three most common ones.

![Three norms of the same vector](images/ex04-three-norms.svg)

## Definitions

For $v \in \mathbb{R}^n$:

| Name | Formula | Picture |
|------|---------|---------|
| 1-norm (taxicab, Manhattan) | $\lVert v \rVert_1 = \sum_i \lvert v_i \rvert$ | distance walked on a grid of streets |
| 2-norm (Euclidean) | $\lVert v \rVert_2 = \sqrt{\sum_i v_i^2} = \sqrt{v \cdot v}$ | straight-line distance, "as the crow flies" |
| ∞-norm (supremum, max, Chebyshev) | $\lVert v \rVert_\infty = \max_i \lvert v_i \rvert$ | the largest single coordinate |

All three are special cases of the **$p$-norm**
$\lVert v \rVert_p = \left( \sum_i \lvert v_i \rvert^p \right)^{1/p}$ with
$p = 1$, $p = 2$ and the limit $p \to \infty$.

The **distance** between two points is the norm of their difference:
$d(u, v) = \lVert u - v \rVert$.

## Worked examples

For $v = (4, 3)$ (picture above): $\lVert v \rVert_1 = 7$,
$\lVert v \rVert_2 = \sqrt{16 + 9} = 5$, $\lVert v \rVert_\infty = 4$.

The subject's examples:

| $v$ | $\lVert v \rVert_1$ | $\lVert v \rVert_2$ | $\lVert v \rVert_\infty$ |
|-----|-----|-----|-----|
| $(0, 0, 0)$ | 0 | 0 | 0 |
| $(1, 2, 3)$ | 6 | $\sqrt{14} \approx 3.7417$ | 3 |
| $(-1, -2)$ | 3 | $\sqrt{5} \approx 2.2361$ | 2 |

## What the "unit circle" looks like

The set of vectors of norm 1 is a circle only for the 2-norm. For the other two
it is a square:

![Unit balls of the 1, 2 and infinity norms](images/ex04-unit-balls.svg)

For any vector, $\lVert v \rVert_\infty \le \lVert v \rVert_2 \le \lVert v \rVert_1$,
which is why the diamond is inside the circle, which is inside the square.

## Properties every norm has

1. **Positive**: $\lVert v \rVert \ge 0$, and $\lVert v \rVert = 0$ only for $v = 0$.
2. **Homogeneous**: $\lVert k\,v \rVert = \lvert k \rvert \, \lVert v \rVert$
   (double the vector, double the length).
3. **Triangle inequality**: $\lVert u + v \rVert \le \lVert u \rVert + \lVert v \rVert$
   (a detour is never shorter than the direct path).

Any function with these three properties is a norm, and in finite dimension all
norms are "equivalent": if a sequence of vectors goes to zero in one norm, it
goes to zero in all of them.

**Normalizing** a vector means dividing it by its norm, $\hat v = v / \lVert v \rVert$,
which keeps its direction and gives it length 1. Directions in 3D graphics
(normals, light directions, camera axes) are almost always normalized.

## Where it is used

- **Distance in games and robotics**: the 2-norm for real distances, the
  1-norm for grid movement (a rook-like unit on a tile map), the ∞-norm for
  king moves in chess (8 neighbours at distance 1).
- **Machine learning**:
  - loss functions: mean absolute error is a 1-norm, mean squared error a
    squared 2-norm;
  - regularization: **L2** (ridge) keeps all weights small, **L1** (lasso)
    pushes many weights to exactly zero, which selects features. The pointy
    corners of the diamond above are the geometric reason.
- **Nearest-neighbour search**: "find the closest stored vector" with one of
  these distances (k-NN classifiers, image search, recommendation).
- **Numerical analysis**: measuring the error of an approximation; the ∞-norm
  gives the worst-case error, useful for tolerances.
- **Signal processing and audio**: RMS volume is a scaled 2-norm; peak level is
  an ∞-norm.
