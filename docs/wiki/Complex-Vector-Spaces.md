# ex15 (bonus): Complex vector spaces

Every exercise so far used real numbers as scalars. But nothing in the
definition of a [vector space](Vector-Spaces.md) requires that: any **field**
works. The bonus asks to redo everything with $\mathbb{K} = \mathbb{C}$, the
complex numbers.

## A two-minute refresher on complex numbers

A complex number is $z = a + bi$ with $a, b \in \mathbb{R}$ and $i^2 = -1$.

- **Picture**: the point $(a, b)$ in the *complex plane* (real part
  horizontally, imaginary part vertically).
- **Modulus**: $\lvert z \rvert = \sqrt{a^2 + b^2}$, its distance to 0.
- **Conjugate**: $\overline{z} = a - bi$, the mirror image across the real
  axis. Key identity: $z \, \overline{z} = \lvert z \rvert^2$, a non-negative
  **real** number.
- **Multiplication rotates and scales**: in polar form
  $z = r e^{i\theta}$, and multiplying two complex numbers multiplies their
  moduli and **adds their angles**. Multiplying by $i$ is a quarter turn.

![Multiplying by a complex number rotates and scales](images/ex15-complex-plane.svg)

So a single complex scalar acts like a 2D rotation-plus-scaling matrix
$`\begin{pmatrix} a & -b \\ b & a \end{pmatrix}`$. This is why complex numbers
are so good at describing anything that rotates or oscillates.

## What stays exactly the same

These operations only use $+$, $-$, $\times$, $\div$, which $\mathbb{C}$ has,
so the formulas and algorithms are **unchanged**:

- [add, subtract, scale](Add-Subtract-Scale.md),
  [linear combination](Linear-Combination.md),
  [lerp](Linear-Interpolation.md) (with $t$ real);
- [matrix multiplication](Matrix-Multiplication.md), [trace](Trace.md),
  [transpose](Transpose.md), [cross product](Cross-Product.md) (as a formula);
- [row-echelon form](Row-Echelon-Form.md), [determinant](Determinant.md),
  [inverse](Inverse.md), [rank](Rank.md).

Example: the determinant and inverse of a complex 2 × 2 matrix

```math
A = \begin{pmatrix} 1 & i \\ i & 1 \end{pmatrix}, \qquad
\det A = 1 \cdot 1 - i \cdot i = 1 - (-1) = 2, \qquad
A^{-1} = \frac{1}{2}\begin{pmatrix} 1 & -i \\ -i & 1 \end{pmatrix}.
```

Check: $`\begin{pmatrix} 1 & i \\ i & 1 \end{pmatrix}\begin{pmatrix} 1 & -i \\ -i & 1 \end{pmatrix} = \begin{pmatrix} 1 - i^2 & -i + i \\ i - i & -i^2 + 1 \end{pmatrix} = \begin{pmatrix} 2 & 0 \\ 0 & 2 \end{pmatrix}`$. ✔

One practical difference: in elimination, "the largest pivot" means the one
with the largest **modulus** $\lvert z \rvert$, since complex numbers have no
order ($i > 1$ is meaningless).

## What has to change: the inner product and the norm

The naive dot product breaks. For $v = (i)$:
$v \cdot v = i \cdot i = -1$. A "squared length" of $-1$ is nonsense, and for
$v = (1, i)$ we would get $1 + i^2 = 0$ for a non-zero vector.

The fix is to **conjugate one side**: the **Hermitian inner product**

```math
\langle u, v \rangle = \sum_{k=1}^{n} u_k \, \overline{v_k}
```

(some books put the conjugate on $u$ instead; both conventions are common).
Now

```math
\langle v, v \rangle = \sum_k v_k \overline{v_k} = \sum_k \lvert v_k \rvert^2 \ \ge 0,
```

real and positive, so the norms are again real numbers:

```math
\lVert v \rVert_1 = \sum_k \lvert v_k \rvert, \qquad
\lVert v \rVert_2 = \sqrt{\sum_k \lvert v_k \rvert^2}, \qquad
\lVert v \rVert_\infty = \max_k \lvert v_k \rvert .
```

Example: for $v = (1 + i,\; 2)$,
$\lVert v \rVert_2 = \sqrt{\lvert 1 + i \rvert^2 + \lvert 2 \rvert^2} = \sqrt{2 + 4} = \sqrt{6}$.

Consequences:

- The inner product is **no longer symmetric**:
  $\langle v, u \rangle = \overline{\langle u, v \rangle}$.
- The "[cosine](Cosine.md)" $\frac{\langle u, v \rangle}{\lVert u \rVert \lVert v \rVert}$
  is now a complex number of modulus $\le 1$. Its modulus measures alignment;
  its argument is a phase difference.
- The natural partner of the transpose is the **conjugate transpose**
  $A^* = \overline{A}^T$ (also written $A^H$ or $A^\dagger$), because
  $\langle Au, v \rangle = \langle u, A^* v \rangle$. Hermitian matrices
  ($A^* = A$) play the role of symmetric ones, unitary matrices ($A^* A = I$)
  play the role of rotations.

## Beyond $\mathbb{C}$: finite fields

The subject also suggests **finite fields**, such as $\mathbb{F}_p$ (integers
modulo a prime $p$). Everything except norms and angles still works: you can
row-reduce, compute determinants, inverses and ranks modulo $p$. A 2D vector
space over $\mathbb{F}_p$ is a $p \times p$ grid that wraps around in both
directions, like tiles on the surface of a donut (a torus).

## Where it is used

- **Electrical engineering**: AC circuits use complex *phasors*; impedances of
  resistors, capacitors and inductors become complex numbers, and circuit
  analysis is a complex linear system.
- **Signal processing**: the Fourier transform is a complex matrix (the DFT
  matrix, which is unitary up to scaling). Audio equalizers, MP3/JPEG
  compression, Wi-Fi and 4G/5G modulation (OFDM) all live there.
- **Quantum mechanics and quantum computing**: a quantum state is a complex unit
  vector; quantum gates are unitary matrices; probabilities are squared moduli
  $\lvert \langle \phi, \psi \rangle \rvert^2$ of Hermitian inner products.
- **Control and vibration analysis**: eigenvalues of real matrices are often
  complex; their imaginary parts give oscillation frequencies.
- **Machine learning**: complex-valued networks for radar, MRI and audio.
- **Finite fields** (bonus): error-correcting codes (QR codes, CDs, satellite
  links), cryptography (AES works over $\mathbb{F}_{2^8}$), checksums.
