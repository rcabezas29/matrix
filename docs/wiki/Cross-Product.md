# ex06: Cross product

The cross product takes two vectors of **3D space** and returns a third vector
that is **perpendicular to both**, with a length equal to the **area of the
parallelogram** they span. Unlike the dot product, the result is a vector,
not a number.

![Cross product as a normal vector](images/ex06-cross-product.svg)

## Definition

For $u, v \in \mathbb{R}^3$:

```math
u \times v = \begin{pmatrix}
u_2 v_3 - u_3 v_2 \\
u_3 v_1 - u_1 v_3 \\
u_1 v_2 - u_2 v_1
\end{pmatrix}.
```

A handy way to remember it is a formal 3 × 3 [determinant](Determinant.md)
with the basis vectors in the first row:

```math
u \times v = \det \begin{pmatrix}
e_1 & e_2 & e_3 \\
u_1 & u_2 & u_3 \\
v_1 & v_2 & v_3
\end{pmatrix}.
```

## Geometry

- **Direction**: perpendicular to both $u$ and $v$, so
  $(u \times v) \cdot u = (u \times v) \cdot v = 0$.
  Of the two possible perpendicular directions, it picks the one given by the
  **right-hand rule**: index finger along $u$, middle finger along $v$, the
  thumb points along $u \times v$.
- **Length**:
  $\lVert u \times v \rVert = \lVert u \rVert \, \lVert v \rVert \sin\theta$,
  which is the area of the parallelogram with sides $u$ and $v$ (the green
  shape above). Half of it is the area of the triangle.
- Parallel vectors ($\theta = 0°$ or $180°$) give the **zero vector**: no
  area, no well-defined perpendicular.

## Worked examples

The basis vectors cycle: $e_1 \times e_2 = e_3$, $e_2 \times e_3 = e_1$,
$e_3 \times e_1 = e_2$. For example

```math
\begin{pmatrix} 0 \\ 0 \\ 1 \end{pmatrix} \times \begin{pmatrix} 1 \\ 0 \\ 0 \end{pmatrix}
= \begin{pmatrix} 0 \cdot 0 - 1 \cdot 0 \\ 1 \cdot 1 - 0 \cdot 0 \\ 0 \cdot 0 - 0 \cdot 1 \end{pmatrix}
= \begin{pmatrix} 0 \\ 1 \\ 0 \end{pmatrix}.
```

```math
\begin{pmatrix} 1 \\ 2 \\ 3 \end{pmatrix} \times \begin{pmatrix} 4 \\ 5 \\ 6 \end{pmatrix}
= \begin{pmatrix} 2 \cdot 6 - 3 \cdot 5 \\ 3 \cdot 4 - 1 \cdot 6 \\ 1 \cdot 5 - 2 \cdot 4 \end{pmatrix}
= \begin{pmatrix} -3 \\ 6 \\ -3 \end{pmatrix}.
```

Check: $(-3, 6, -3) \cdot (1, 2, 3) = -3 + 12 - 9 = 0$. ✔

```math
\begin{pmatrix} 4 \\ 2 \\ -3 \end{pmatrix} \times \begin{pmatrix} -2 \\ -5 \\ 16 \end{pmatrix}
= \begin{pmatrix} 32 - 15 \\ 6 - 64 \\ -20 + 4 \end{pmatrix}
= \begin{pmatrix} 17 \\ -58 \\ -16 \end{pmatrix}.
```

## Properties

- **Anti-commutative**: $v \times u = -(u \times v)$. Order matters!
- $u \times u = 0$.
- **Linear** in each argument: $(au + bw) \times v = a(u \times v) + b(w \times v)$.
- **Not associative**: $(u \times v) \times w \ne u \times (v \times w)$ in general.
- **Scalar triple product**: $(u \times v) \cdot w = \det(u, v, w)$, the signed
  volume of the box (parallelepiped) built on the three vectors.
- Only defined in **3D** (and, in an exotic form, 7D). In 2D the closest
  analogue is the scalar $u_1 v_2 - u_2 v_1$, which is the signed area and says
  whether $v$ is to the left or the right of $u$.

## Where it is used

- **Surface normals in 3D graphics**: for a triangle $A, B, C$, the normal is
  $(B - A) \times (C - A)$, normalized. Normals drive lighting and back-face
  culling.
- **Building a camera basis**: given a forward direction and "up", the right
  vector is $\text{forward} \times \text{up}$; this is how a "look-at" view
  matrix (used in [ex14](Projection-Matrix.md)) is built.
- **Physics**: torque $\tau = r \times F$, angular momentum $L = r \times p$,
  the magnetic part of the Lorentz force $F = q\,v \times B$.
- **Geometry and computational geometry**: area of triangles and polygons,
  testing whether a point is left or right of a line, whether two segments
  intersect, computing convex hulls.
- **Robotics and aviation**: angular velocity and rotation axes.
