# ex02: Linear interpolation

"Lerp" answers the question: **what is the value $t$ of the way from $u$ to
$v$?** At $t = 0$ you are at $u$, at $t = 1$ you are at $v$, at $t = 0.5$
exactly halfway.

![Linear interpolation along a segment and as a function of t](images/ex02-lerp.svg)

## Definition

For $t \in [0, 1]$:

```math
\operatorname{lerp}(u, v, t) = (1 - t)\,u + t\,v = u + t\,(v - u).
```

Both forms are equal. The second one reads "start at $u$ and walk a fraction
$t$ of the way along the displacement $v - u$" (see
[ex00](Add-Subtract-Scale.md)), and it is a natural fit for a fused multiply-add:
`fma(t, v - u, u)`.

It works for any objects you can add and scale: numbers, vectors, matrices,
colors.

> [!NOTE]
> The two forms behave a little differently in floating point. $(1-t)u + tv$
> returns exactly $v$ at $t = 1$; $u + t(v - u)$ may be off by one rounding
> error at $t = 1$ but is monotonic. Good implementations pick one deliberately.

## Worked examples

```math
\operatorname{lerp}(0, 1, 0.5) = 0.5, \qquad
\operatorname{lerp}(21, 42, 0.3) = 21 + 0.3 \times 21 = 27.3
```

```math
\operatorname{lerp}\!\left(\begin{pmatrix} 2 \\ 1 \end{pmatrix}, \begin{pmatrix} 4 \\ 2 \end{pmatrix}, 0.3\right)
= \begin{pmatrix} 2 \\ 1 \end{pmatrix} + 0.3 \begin{pmatrix} 2 \\ 1 \end{pmatrix}
= \begin{pmatrix} 2.6 \\ 1.3 \end{pmatrix}
```

```math
\operatorname{lerp}\!\left(\begin{pmatrix} 2 & 1 \\ 3 & 4 \end{pmatrix}, \begin{pmatrix} 20 & 10 \\ 30 & 40 \end{pmatrix}, 0.5\right)
= \begin{pmatrix} 11 & 5.5 \\ 16.5 & 22 \end{pmatrix}
```

## Properties

- It is a [linear combination](Linear-Combination.md) whose two coefficients
  $(1 - t)$ and $t$ **add up to 1**. Combinations with that property are called
  **affine** combinations; they don't depend on where the origin is, which is
  why lerp makes sense for *points*, not only for vectors.
- For $t \in [0, 1]$ the result lies on the **segment** between $u$ and $v$.
  For $t < 0$ or $t > 1$ you **extrapolate** along the same line.
- As a function of $t$ it moves at **constant speed** (the straight blue line in
  the right-hand plot). Feeding it an eased $t$, such as
  $\operatorname{smoothstep}(t) = 3t^2 - 2t^3$, gives a motion that starts and
  stops gently (the orange curve).
- The inverse question, "what $t$ gives this value?", is
  $t = (x - u) / (v - u)$ (for scalars), often called *inverse lerp*.

## Where it is used

- **Animation**: moving an object between two keyframes, fading a sound volume,
  cross-fading two images.
- **Colors and gradients**: a CSS `linear-gradient` is lerp between two colors
  along the element.
- **Graphics**: the GPU lerps vertex attributes (colors, texture coordinates)
  across each triangle; *bilinear* texture filtering is three lerps.
- **Bézier curves**: De Casteljau's algorithm draws curves by lerping lerps.
- **Smoothing**: an exponential moving average
  `avg = lerp(avg, sample, 0.1)` smooths noisy sensor data or camera motion.
- **Numerical methods**: linear interpolation in a table of values
  (e.g. estimating the temperature at 10:30 from readings at 10:00 and 11:00).
