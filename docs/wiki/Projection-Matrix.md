# ex14 (bonus): Projection matrix

How does a 3D game draw a 3D world on a flat screen? Every vertex goes through a
chain of [matrix multiplications](Matrix-Multiplication.md). The last one, the
**perspective projection matrix**, is what makes far things look small.

## The rendering pipeline

```mermaid
flowchart LR
    A["Object space<br/>(model's own coordinates)"] -- "M (model)" --> B["World space"]
    B -- "V (view)" --> C["Camera space<br/>(eye at origin, looking down −z)"]
    C -- "P (projection)" --> D["Clip space"]
    D -- "÷ w" --> E["Normalized device coordinates<br/>x, y ∈ [−1, 1], z ∈ [0, 1]"]
    E -- "viewport" --> F["Pixels"]
```

```math
s = P \, V \, M \, p
```

- $M$ places the object in the world (scale, rotate, translate);
- $V = R\,T$ moves the whole world so that the camera sits at the origin
  ($T$ translates by $-\text{camera position}$) and looks down an axis
  ($R$ rotates the world's axes onto the camera's axes);
- $P$ (this exercise) maps the visible region of the world onto a fixed cube.

## Homogeneous coordinates

Translations are **not linear** (they move the origin), so a 3 × 3 matrix cannot
represent them. The trick: add a fourth coordinate $w = 1$ and work in
$\mathbb{R}^4$:

```math
\begin{pmatrix} 1 & 0 & 0 & t_x \\ 0 & 1 & 0 & t_y \\ 0 & 0 & 1 & t_z \\ 0 & 0 & 0 & 1 \end{pmatrix}
\begin{pmatrix} x \\ y \\ z \\ 1 \end{pmatrix}
= \begin{pmatrix} x + t_x \\ y + t_y \\ z + t_z \\ 1 \end{pmatrix}.
```

Now translations, rotations and scales are all 4 × 4 matrices, and any chain of
them multiplies into one matrix. A homogeneous vector $(x, y, z, w)$ with
$w \ne 0$ represents the 3D point $(x/w,\; y/w,\; z/w)$; dividing by $w$ is
called the **perspective divide**, and it is where perspective comes from.

## The idea of perspective

![Side view of the view frustum](images/ex14-frustum.svg)

The camera sees a truncated pyramid, the **view frustum**, between a *near*
and a *far* plane, opening with the *field-of-view* angle. A point at height
$y$ and depth $d$ in front of the camera appears on the screen at height
proportional to $y / d$: **twice as far looks half as big**. That division by
depth can't be done by a matrix (it's not linear), so the projection matrix
copies the depth into $w$, and the GPU's perspective divide does the rest.

## The matrix

The parameters are `fov` (vertical field of view), `ratio` $= w/h$ of the
window, and the `near` and `far` distances. Let

```math
f = \frac{1}{\tan(\text{fov} / 2)} .
```

With the subject's conventions (right-handed camera looking down $-z$,
NDC $x, y \in [-1, 1]$ and $z \in [0, 1]$):

```math
P = \begin{pmatrix}
\dfrac{f}{\text{ratio}} & 0 & 0 & 0 \\
0 & f & 0 & 0 \\
0 & 0 & \dfrac{\text{far}}{\text{near} - \text{far}} & \dfrac{\text{far} \cdot \text{near}}{\text{near} - \text{far}} \\
0 & 0 & -1 & 0
\end{pmatrix}.
```

What each row does to a camera-space point $(x, y, z, 1)$:

- **Row 4**: $w' = -z$, the distance in front of the camera. After the divide,
  everything gets divided by depth: perspective.
- **Row 2**: $y' = f\,y$. A point on the edge of the field of view has
  $y = \tan(\text{fov}/2) \cdot (-z)$, so $y'/w' = 1$: it lands exactly on the
  top edge of the screen.
- **Row 1**: same for $x$, divided by `ratio` so a wide window doesn't stretch
  the image.
- **Row 3**: maps depth so that, after the divide, $z = -\text{near}$ gives
  $0$ and $z = -\text{far}$ gives $1$. Check: at $z = -\text{near}$,
  $z' = \frac{-\text{far}\cdot\text{near} + \text{far}\cdot\text{near}}{\text{near} - \text{far}} = 0$;
  at $z = -\text{far}$,
  $z' / w' = \frac{\text{far}(\text{near} - \text{far})}{(\text{near} - \text{far})\,\text{far}} = 1$.

## Things to observe (the subject asks you to justify them)

- **Depth is not linear**: after the divide, $z_{\text{ndc}}$ is a function of
  $1 / \text{depth}$. Most of the $[0, 1]$ range is spent close to the near
  plane. Pushing `near` very close to 0 wastes precision and causes
  **z-fighting** (flickering where two surfaces are close). Keep `near` as
  large as you can.
- **Clipping**: anything closer than `near` or farther than `far` falls outside
  $[0, 1]$ and is not drawn. Move the near plane forward and objects get
  "sliced" open; pull the far plane in and distant objects disappear.
- **Field of view**: a larger `fov` makes $f$ smaller, so everything looks
  smaller and more of the scene fits (wide angle, more distortion at the
  edges); a small `fov` is a zoom/telephoto lens.
- **Column-major order**: the display program reads the 16 numbers column by
  column. Sending a row-major matrix is the same as sending $P^T$ (see
  [Transpose](Transpose.md)), which can look almost right until you move the
  near/far planes.
- **Different conventions**: OpenGL's classic matrix maps $z$ to $[-1, 1]$;
  DirectX, Vulkan, Metal and the subject's display use $[0, 1]$. The third row
  is the only one that changes.

## Where it is used

- **Every 3D renderer**: games, CAD software, 3D modelling tools, map
  applications in 3D mode, VR headsets (one projection per eye).
- **Computer vision and photography**: the *pinhole camera model* is the same
  perspective projection; camera calibration estimates its parameters to
  measure real objects from photos.
- **Augmented reality**: overlaying virtual objects on a camera feed requires
  the virtual projection to match the real lens.
- **Shadow mapping**: a light source renders the scene from its own point of
  view with its own projection matrix.
