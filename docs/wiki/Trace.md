# ex08: Trace

The trace of a square matrix is the **sum of its diagonal entries**. It looks
almost too simple to be useful, but it hides a lot of structure.

![Trace: sum of the diagonal](images/ex08-trace.svg)

## Definition

For $A \in \mathbb{K}^{n \times n}$:

```math
\mathrm{tr}(A) = \sum_{i=1}^{n} a_{ii} = a_{11} + a_{22} + \dots + a_{nn}.
```

It is only defined for **square** matrices. Cost: $O(n)$.

## Worked examples

```math
\mathrm{tr}\begin{pmatrix} 1 & 0 \\ 0 & 1 \end{pmatrix} = 2,
\qquad
\mathrm{tr}\begin{pmatrix} 2 & -5 & 0 \\ 4 & 3 & 7 \\ -2 & 3 & 4 \end{pmatrix} = 2 + 3 + 4 = 9,
\qquad
\mathrm{tr}\begin{pmatrix} -2 & -8 & 4 \\ 1 & -23 & 4 \\ 0 & 6 & 4 \end{pmatrix} = -2 - 23 + 4 = -21.
```

## Properties

- **Linear**: $\mathrm{tr}(A + B) = \mathrm{tr}A + \mathrm{tr}B$
  and $\mathrm{tr}(kA) = k \mathrm{tr}A$.
- **Transpose doesn't change it**: $\mathrm{tr}(A^T) = \mathrm{tr}(A)$.
- **Cyclic**: $\mathrm{tr}(AB) = \mathrm{tr}(BA)$, even though
  $AB \ne BA$. More generally $\mathrm{tr}(ABC) = \mathrm{tr}(BCA) = \mathrm{tr}(CAB)$.
- **Basis independent**: $\mathrm{tr}(P^{-1} A P) = \mathrm{tr}(A)$.
  So the trace belongs to the *linear map*, not to the particular table of
  numbers you wrote it with.
- **Sum of eigenvalues**: $\mathrm{tr}(A) = \lambda_1 + \dots + \lambda_n$
  (counted with multiplicity), while the [determinant](Determinant.md) is their
  product.
- **Frobenius norm**: $\mathrm{tr}(A^T A) = \sum_{i,j} a_{ij}^2$, the sum
  of the squares of all entries.

## Intuition: what does it measure?

The determinant tells you how a map scales volume. The trace tells you how it
changes volume **to first order**, for a map very close to the identity:

```math
\det(I + \varepsilon A) \approx 1 + \varepsilon \mathrm{tr}(A).
```

So, for a velocity field $v(x) = Ax$, the trace is the **divergence**: positive
trace means the flow spreads things out, negative means it squeezes them
together, zero means it preserves area (like a pure rotation or shear).

Another geometric fact: for a rotation of angle $\theta$ in the plane,
$`\mathrm{tr}\begin{pmatrix} \cos\theta & -\sin\theta \\ \sin\theta & \cos\theta \end{pmatrix} = 2\cos\theta`$,
so the angle of a rotation can be read from its trace (in 3D,
$\mathrm{tr} R = 1 + 2\cos\theta$).

## Where it is used

- **3D graphics and robotics**: recovering the rotation angle from a rotation
  matrix, and converting rotation matrices to quaternions (the conversion
  starts from $\mathrm{tr} R$).
- **Physics**: divergence of a flow, the trace of the stress tensor (pressure),
  "traces" of density matrices in quantum mechanics (probabilities are traces).
- **Statistics and machine learning**: total variance of a data set is the
  trace of its covariance matrix; PCA asks how much of that trace the first
  components explain. Matrix calculus formulas for gradients are written with
  traces.
- **Graph theory**: if $A$ is a graph's adjacency matrix,
  $\mathrm{tr}(A^3) / 6$ counts its triangles.
- **Stability of dynamical systems**: for 2 × 2 systems, the signs of the
  trace and determinant tell you whether an equilibrium is stable, unstable or a
  saddle.
