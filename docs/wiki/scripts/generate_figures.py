import sys, numpy as np, matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import Polygon, FancyArrowPatch, Circle, Arc
OUT = sys.argv[1]
B, O, A, Y, M, G, V, R = "#257de0", "#f47230", "#00b894", "#f2a600", "#ee7fac", "#008a17", "#6a4ce2", "#ec4647"
TXT, SUB, GRID = "#191919", "#666666", "#e6e6e6"
plt.rcParams.update({"font.size": 11, "text.color": TXT, "axes.labelcolor": SUB,
    "xtick.color": SUB, "ytick.color": SUB, "axes.edgecolor": "#bbbbbb",
    "figure.facecolor": "white", "axes.facecolor": "white", "svg.fonttype": "none",
    "font.family": "DejaVu Sans"})

def ax2d(lim=(-1, 5, -1, 5), size=(5, 5), grid=True, title=None):
    fig, ax = plt.subplots(figsize=size)
    ax.set_xlim(lim[0], lim[1]); ax.set_ylim(lim[2], lim[3]); ax.set_aspect("equal")
    if grid: ax.grid(True, color=GRID, lw=0.8); ax.set_axisbelow(True)
    ax.axhline(0, color="#999999", lw=1); ax.axvline(0, color="#999999", lw=1)
    for s in ax.spines.values(): s.set_visible(False)
    if title: ax.set_title(title, color=TXT, fontsize=12, loc="left")
    return fig, ax

def arrow(ax, p, q, c, lw=2.2, ls="-", label=None, lp=None, ha="left"):
    ax.add_patch(FancyArrowPatch(p, q, arrowstyle="-|>", mutation_scale=16, color=c, lw=lw, linestyle=ls, shrinkA=0, shrinkB=0))
    if label:
        lp = lp if lp is not None else ((p[0]+q[0])/2, (p[1]+q[1])/2)
        ax.text(lp[0], lp[1], label, color=TXT, fontsize=12, ha=ha, va="center")

def save(fig, name):
    fig.tight_layout(); fig.savefig(f"{OUT}/{name}.svg", bbox_inches="tight"); plt.close(fig)

# ex00 add / sub / scale
fig, axs = plt.subplots(1, 3, figsize=(13, 4.4))
for ax in axs:
    ax.set_aspect("equal"); ax.grid(True, color=GRID); ax.set_axisbelow(True)
    ax.axhline(0, color="#999", lw=1); ax.axvline(0, color="#999", lw=1)
    for s in ax.spines.values(): s.set_visible(False)
u, v = np.array([3, 1]), np.array([1, 2])
ax = axs[0]; ax.set_xlim(-0.5, 5); ax.set_ylim(-0.5, 4); ax.set_title("Addition: u + v", loc="left")
arrow(ax, (0,0), u, B, label=r"$u$", lp=(1.6,0.2)); arrow(ax, (0,0), v, O, label=r"$v$", lp=(0.1,1.3))
arrow(ax, u, u+v, O, ls="--", lw=1.5); arrow(ax, v, u+v, B, ls="--", lw=1.5)
arrow(ax, (0,0), u+v, A, lw=2.8, label=r"$u+v$", lp=(2.3,2.2))
ax = axs[1]; ax.set_xlim(-0.5, 4); ax.set_ylim(-1.5, 3); ax.set_title("Subtraction: u − v", loc="left")
arrow(ax, (0,0), u, B, label=r"$u$", lp=(1.6,0.15)); arrow(ax, (0,0), v, O, label=r"$v$", lp=(0.05,1.2))
arrow(ax, v, u, A, lw=2.8, label=r"$u-v$", lp=(2.1,1.8)); arrow(ax, (0,0), u-v, A, lw=1.5, ls="--", label=r"same vector, drawn from origin", lp=(2.0,-0.6))
ax = axs[2]; ax.set_xlim(-3.5, 4.5); ax.set_ylim(-2, 2.5); ax.set_title("Scaling: k · u", loc="left")
w = np.array([2, 1])
arrow(ax, (0,0), 2*w, A, lw=1.6, label=r"$2u$", lp=(3.0,2.1)); arrow(ax, (0,0), w, B, lw=3, label=r"$u$", lp=(0.6,0.75))
arrow(ax, (0,0), -1.5*w, O, label=r"$-1.5\,u$", lp=(-3.2,-0.6))
save(fig, "ex00-add-sub-scale")

# ex01 linear combination / span
fig, ax = ax2d((-1, 6, -1, 5), title="Linear combination 2·u₁ + 1.5·u₂ on the lattice spanned by u₁, u₂")
e1, e2 = np.array([1.5, 0.5]), np.array([0.5, 1.2])
for i in range(-4, 8):
    p = i*e1; ax.plot([p[0]-5*e2[0], p[0]+8*e2[0]], [p[1]-5*e2[1], p[1]+8*e2[1]], color="#d8e7f8", lw=1)
    p = i*e2; ax.plot([p[0]-5*e1[0], p[0]+8*e1[0]], [p[1]-5*e1[1], p[1]+8*e1[1]], color="#fde2d4", lw=1)
arrow(ax, (0,0), e1, B, lw=3, label=r"$u_1$", lp=(0.8,0.05)); arrow(ax, (0,0), e2, O, lw=3, label=r"$u_2$", lp=(-0.35,0.8))
arrow(ax, e1, 2*e1, B, lw=1.6, ls="--"); arrow(ax, 2*e1, 2*e1+1.5*e2, O, lw=1.6, ls="--")
t = 2*e1+1.5*e2; arrow(ax, (0,0), t, A, lw=3, label=r"$2u_1 + 1.5u_2$", lp=(t[0]-0.4, t[1]+0.45))
save(fig, "ex01-linear-combination")

# ex02 lerp
fig, axs = plt.subplots(1, 2, figsize=(11, 4.2))
ax = axs[0]; ax.set_aspect("equal"); ax.grid(True, color=GRID); ax.set_axisbelow(True)
for s in ax.spines.values(): s.set_visible(False)
P, Q = np.array([0.5, 0.5]), np.array([4.5, 3])
ax.plot(*zip(P, Q), color="#bbbbbb", lw=2)
for t in np.linspace(0, 1, 11):
    X = P + t*(Q-P); ax.plot(*X, "o", color=B if t not in (0, 1) else TXT, ms=7, mec="white", mew=1.5)
for t, lab in [(0, "t = 0  (u)"), (0.3, "t = 0.3"), (1, "t = 1  (v)")]:
    X = P + t*(Q-P); ax.annotate(lab, X, xytext=(8, -16), textcoords="offset points", fontsize=11)
ax.set_xlim(0, 5.5); ax.set_ylim(0, 3.7); ax.set_title("lerp(u, v, t) moves along the segment", loc="left")
ax = axs[1]; ax.grid(True, color=GRID); ax.set_axisbelow(True)
for s in ["top", "right"]: ax.spines[s].set_visible(False)
t = np.linspace(0, 1, 200)
ax.plot(t, 2 + t*(10-2), color=B, lw=2); ax.text(0.62, 7.6, "lerp(2, 10, t)", color=TXT)
s = t*t*(3-2*t); ax.plot(t, 2 + s*(10-2), color=O, lw=2); ax.text(0.15, 4.6, "lerp(2, 10, smoothstep(t))", color=TXT)
ax.set_xlabel("t"); ax.set_ylabel("value"); ax.set_title("Scalar lerp: constant speed vs. eased", loc="left")
save(fig, "ex02-lerp")

# ex03 dot product projection
fig, ax = ax2d((-0.5, 5, -0.5, 3.5), size=(6, 4.5), title="u · v = ‖u‖ ‖v‖ cos θ = ‖v‖ × (length of u’s shadow on v)")
u, v = np.array([2.2, 2.6]), np.array([4.2, 1.0])
p = (u@v)/(v@v)*v
ax.plot([u[0], p[0]], [u[1], p[1]], color=SUB, ls=":", lw=1.5)
arrow(ax, (0,0), v, B, lw=2.4, label=r"$v$", lp=(4.25, 1.0)); arrow(ax, (0,0), u, O, lw=2.4, label=r"$u$", lp=(1.95, 2.75))
ax.plot([0, p[0]], [0, p[1]], color=A, lw=5, alpha=0.8, solid_capstyle="butt"); ax.text(p[0]/2+0.15, p[1]/2-0.35, "projection of u on v", fontsize=10, color=TXT)
ax.add_patch(Arc((0,0), 1.4, 1.4, theta1=np.degrees(np.arctan2(v[1], v[0])), theta2=np.degrees(np.arctan2(u[1], u[0])), color=TXT))
ax.text(0.75, 0.55, "θ", fontsize=13)
save(fig, "ex03-dot-product")

fig, axs = plt.subplots(1, 3, figsize=(12, 3.6))
for ax, (ang, lab, c) in zip(axs, [(35, "u · v > 0\n(same general direction)", A), (90, "u · v = 0\n(perpendicular)", Y), (150, "u · v < 0\n(opposing)", R)]):
    ax.set_aspect("equal"); ax.set_xlim(-1.4, 1.6); ax.set_ylim(-0.4, 1.4); ax.axis("off")
    arrow(ax, (0,0), (1.3, 0), B, label="v", lp=(1.35, 0)); a = np.radians(ang)
    arrow(ax, (0,0), (np.cos(a), np.sin(a)), O, label="u", lp=(np.cos(a)+0.05, np.sin(a)+0.08))
    ax.text(0.1, -0.3, lab, ha="center", va="top", fontsize=11)
fig.subplots_adjust(bottom=0.25); save(fig, "ex03-dot-sign")

# ex04 norms unit balls
fig, ax = ax2d((-1.5, 1.5, -1.5, 1.5), size=(5.5, 5.5), title="Unit “circles”: all vectors with norm = 1")
ax.add_patch(Polygon([[1,0],[0,1],[-1,0],[0,-1]], fill=False, ec=B, lw=2.4))
ax.add_patch(Circle((0,0), 1, fill=False, ec=O, lw=2.4))
ax.add_patch(Polygon([[1,1],[-1,1],[-1,-1],[1,-1]], fill=False, ec=A, lw=2.4))
from matplotlib.lines import Line2D
ax.legend([Line2D([], [], color=c, lw=2.4) for c in (B, O, A)], ["‖v‖₁ = 1  (diamond)", "‖v‖₂ = 1  (circle)", "‖v‖∞ = 1  (square)"], loc="upper center", bbox_to_anchor=(0.5, -0.08), ncol=3, frameon=False, fontsize=9)
save(fig, "ex04-unit-balls")

fig, ax = ax2d((-0.5, 4.5, -0.5, 4.8), size=(5.5, 4.8), title="Three ways to measure v = (4, 3)")
ax.plot([0, 4, 4], [0, 0, 3], color=B, lw=3, label="‖v‖₁ = 4 + 3 = 7 (taxicab)")
ax.plot([0, 4], [0, 3], color=O, lw=3, label="‖v‖₂ = √(16 + 9) = 5 (straight line)")
ax.plot([0, 4], [-0.25, -0.25], color=A, lw=5, label="‖v‖∞ = max(4, 3) = 4 (largest coordinate)")
ax.legend(loc="upper left", frameon=False, fontsize=10)
save(fig, "ex04-three-norms")

# ex05 cosine
fig, ax = plt.subplots(figsize=(7, 3.6))
th = np.linspace(0, 180, 300); ax.plot(th, np.cos(np.radians(th)), color=B, lw=2)
for d, lab in [(0, "same direction: 1"), (90, "orthogonal: 0"), (180, "opposite: −1")]:
    ax.plot(d, np.cos(np.radians(d)), "o", color=B, ms=8, mec="white", mew=1.5)
    ax.annotate(lab, (d, np.cos(np.radians(d))), xytext=(10 if d < 180 else -8, -14 if d == 0 else (8 if d < 180 else 6)), textcoords="offset points", ha="left" if d < 180 else "right")
ax.set_xticks([0, 45, 90, 135, 180]); ax.set_xlabel("angle θ between u and v (degrees)"); ax.set_ylabel("cos θ")
ax.grid(True, color=GRID); ax.axhline(0, color="#999", lw=1); [ax.spines[s].set_visible(False) for s in ["top", "right"]]
ax.set_title("cos(u, v) only depends on the angle, not on lengths", loc="left")
save(fig, "ex05-cosine")

# ex06 cross product 3D
fig = plt.figure(figsize=(6, 5.2)); ax = fig.add_subplot(projection="3d")
u, v = np.array([2, 0.3, 0]), np.array([0.6, 2, 0]); w = np.cross(u, v)/2.2
ax.add_collection3d(__import__("mpl_toolkits.mplot3d.art3d", fromlist=["x"]).Poly3DCollection([[(0,0,0), u, u+v, v]], alpha=0.25, facecolor=A, edgecolor=A))
for vec, c, lab in [(u, B, "u"), (v, O, "v"), (w, V, "u × v")]:
    ax.quiver(0, 0, 0, *vec, color=c, lw=2.4, arrow_length_ratio=0.12); ax.text(*(vec*1.08), lab, fontsize=12)
ax.text(*(0.5*(u+v)), "area = ‖u × v‖", fontsize=10)
ax.set_xlim(0, 2.5); ax.set_ylim(0, 2.5); ax.set_zlim(0, 2); ax.view_init(22, -60); ax.set_xticklabels([]); ax.set_yticklabels([]); ax.set_zticklabels([])
ax.set_xlabel("x"); ax.set_ylabel("y"); ax.set_zlabel("z"); ax.set_title("u × v is perpendicular to both, length = parallelogram area", fontsize=11)
save(fig, "ex06-cross-product")

# ex07 linear map grid
def grid_transform(ax, Mx, title, lim=2.2):
    ax.set_aspect("equal"); ax.set_xlim(-lim, lim); ax.set_ylim(-lim, lim)
    for s in ax.spines.values(): s.set_visible(False)
    ax.set_xticks([]); ax.set_yticks([])
    for k in range(-6, 7):
        for pts in ([(k, -6), (k, 6)], [(-6, k), (6, k)]):
            ax.plot(*zip(*pts), color="#eeeeee", lw=0.8)
            q = [Mx @ np.array(p) for p in pts]; ax.plot(*zip(*q), color="#c9ddf5", lw=1)
    sq = np.array([[0,0],[1,0],[1,1],[0,1]]); ax.add_patch(Polygon([Mx@p for p in sq], alpha=0.35, color=Y))
    arrow(ax, (0,0), Mx@[1,0], B, lw=2.6, label="f(e₁)", lp=tuple(Mx@[1,0]+[0.1,-0.3]))
    arrow(ax, (0,0), Mx@[0,1], O, lw=2.6, label="f(e₂)", lp=tuple(Mx@[0,1]+[0.1,0.15]))
    ax.set_title(title, loc="left", fontsize=11)
fig, axs = plt.subplots(1, 4, figsize=(15, 4.2))
grid_transform(axs[0], np.eye(2), "Identity  [[1,0],[0,1]]")
grid_transform(axs[1], np.array([[0, -1], [1, 0]]), "Rotation 90°  [[0,−1],[1,0]]")
grid_transform(axs[2], np.array([[1, 1], [0, 1]]), "Shear  [[1,1],[0,1]]")
grid_transform(axs[3], np.array([[2, 0], [0, 0.5]]), "Stretch  [[2,0],[0,0.5]]")
save(fig, "ex07-linear-maps")

# ex07 matmul rows×cols diagram
fig, ax = plt.subplots(figsize=(8, 3.2)); ax.axis("off"); ax.set_xlim(0, 16); ax.set_ylim(0, 5)
def mat(x0, y0, rows, cols, hl_row=None, hl_col=None, hl_cell=None, name=""):
    for i in range(rows):
        for j in range(cols):
            c = "white"
            if hl_row == i: c = "#d8e7f8"
            if hl_col == j: c = "#fde2d4"
            if hl_cell == (i, j): c = "#bfeee3"
            ax.add_patch(plt.Rectangle((x0+j, y0+rows-1-i), 0.95, 0.95, fc=c, ec="#999"))
    ax.text(x0+cols/2, y0-0.5, name, ha="center", fontsize=12)
mat(0.5, 1, 2, 3, hl_row=1, name="A  (2×3)"); ax.text(4.2, 2, "×", fontsize=20, va="center")
mat(5.2, 0.5, 3, 2, hl_col=0, name="B  (3×2)"); ax.text(8.0, 2, "=", fontsize=20, va="center")
mat(9.0, 1, 2, 2, hl_cell=(1, 0), name="AB  (2×2)")
ax.text(11.6, 2.2, "(AB)₂₁ = row 2 of A · column 1 of B\n= a₂₁b₁₁ + a₂₂b₂₁ + a₂₃b₃₁", fontsize=11, va="center")
save(fig, "ex07-matmul")

# ex08 trace: eigen... show diag highlight
fig, ax = plt.subplots(figsize=(4, 3)); ax.axis("off"); ax.set_xlim(0, 4.5); ax.set_ylim(-0.6, 3.2)
vals = [[2, -5, 0], [4, 3, 7], [-2, 3, 4]]
for i in range(3):
    for j in range(3):
        ax.add_patch(plt.Rectangle((j, 2-i), 0.95, 0.95, fc="#bfeee3" if i == j else "white", ec="#999"))
        ax.text(j+0.47, 2-i+0.47, str(vals[i][j]), ha="center", va="center", fontsize=13)
ax.text(1.5, -0.4, "tr(A) = 2 + 3 + 4 = 9", ha="center", fontsize=12)
save(fig, "ex08-trace")

# ex09 transpose
fig, ax = plt.subplots(figsize=(7, 3)); ax.axis("off"); ax.set_xlim(0, 9.5); ax.set_ylim(-0.7, 3.2)
A_ = [["a", "b", "c"], ["d", "e", "f"]]; cols = [B, O, A]
for i in range(2):
    for j in range(3):
        ax.add_patch(plt.Rectangle((j, 2-i), 0.95, 0.95, fc="white", ec=cols[j], lw=2)); ax.text(j+0.47, 2-i+0.47, A_[i][j], ha="center", va="center", fontsize=14)
        ax.add_patch(plt.Rectangle((6+i, 2-j), 0.95, 0.95, fc="white", ec=cols[j], lw=2)); ax.text(6+i+0.47, 2-j+0.47, A_[i][j], ha="center", va="center", fontsize=14)
ax.text(1.5, 0.6, "A (2×3)", ha="center", fontsize=12); ax.text(7, -0.5, "Aᵀ (3×2)", ha="center", fontsize=12)
ax.annotate("", (5.6, 2), (3.4, 2), arrowprops=dict(arrowstyle="-|>", color=SUB, lw=1.5)); ax.text(4.5, 2.3, "columns → rows", ha="center", fontsize=10, color=SUB)
save(fig, "ex09-transpose")

# Interlude: systems of equations
fig, axs = plt.subplots(1, 3, figsize=(13, 4))
x = np.linspace(-1, 5, 10)
cases = [("One solution", [(1, 1, 4), (1, -1, 0)], (2, 2)), ("No solution (parallel)", [(1, -1, 0), (1, -1, -2)], None), ("Infinitely many (same line)", [(1, 1, 4), (2, 2, 8)], None)]
for ax, (t, eqs, sol) in zip(axs, cases):
    ax.set_xlim(-0.5, 4.5); ax.set_ylim(-0.5, 4.5); ax.set_aspect("equal"); ax.grid(True, color=GRID)
    for s in ax.spines.values(): s.set_visible(False)
    for (a, b, c), col, ls, lw in zip(eqs, [B, O], ["-", "--"], [2.2, 2.2]):
        ax.plot(x, (c - a*x)/b, color=col, ls=ls, lw=lw, label=f"{a if a != 1 else ''}x {'+' if b>0 else '−'} {abs(b) if abs(b) != 1 else ''}y = {c}")
    if sol: ax.plot(*sol, "o", color=TXT, ms=8); ax.annotate("(2, 2)", sol, xytext=(8, 4), textcoords="offset points")
    ax.legend(loc="upper right", frameon=False, fontsize=9); ax.set_title(t, loc="left")
save(fig, "interlude-systems")

# ex10 row echelon staircase
fig, ax = plt.subplots(figsize=(5, 3.6)); ax.axis("off"); ax.set_xlim(0, 6); ax.set_ylim(-0.6, 4.2)
piv = [0, 1, 3, None]
for i in range(4):
    for j in range(6):
        p = piv[i]
        if p is not None and j == p: fc, t = "#bfeee3", "1"
        elif p is not None and j > p: fc, t = "white", "∗"
        else: fc, t = "#f3f3f3", "0"
        if p is not None and j in [q for q in piv if q is not None] and j != p and j > (p or 0): t = "0"
        ax.add_patch(plt.Rectangle((j, 3-i), 0.95, 0.95, fc=fc, ec="#bbb")); ax.text(j+0.47, 3-i+0.47, t, ha="center", va="center", fontsize=13)
stair = [(0, 4), (0, 3), (1, 3), (1, 2), (3, 2), (3, 1), (6, 1)]
ax.plot(*zip(*stair), color=O, lw=2.4)
ax.text(3, -0.4, "Reduced row-echelon form: pivots = 1, zeros above and below", ha="center", fontsize=10)
save(fig, "ex10-row-echelon")

# ex11 determinant
fig, axs = plt.subplots(1, 3, figsize=(13, 4.3))
for ax, Mx, t in zip(axs, [np.array([[2, 1], [0.5, 1.5]]), np.array([[1, 2], [2, 1]]), np.array([[2, 1], [1, 0.5]])], ["det = 2.5: area ×2.5", "det = −3: area ×3, orientation flipped", "det = 0: square squashed to a line"]):
    grid_transform(ax, Mx, t, lim=3.2); ax.add_patch(Polygon([[0,0],[1,0],[1,1],[0,1]], fill=False, ec=SUB, ls="--"))
save(fig, "ex11-determinant")

# ex12 inverse
fig, axs = plt.subplots(1, 3, figsize=(13, 4.2))
Mx = np.array([[1, 1], [0, 2]]); F = np.array([[0,0],[1,0],[1,0.4],[0.4,0.4],[0.4,1.2],[0,1.2]])
for ax, P, t in zip(axs, [np.eye(2), Mx, np.linalg.inv(Mx)@Mx], ["x", "A x", "A⁻¹ (A x) = x"]):
    ax.set_aspect("equal"); ax.set_xlim(-0.5, 3); ax.set_ylim(-0.5, 3); ax.grid(True, color=GRID)
    for s in ax.spines.values(): s.set_visible(False)
    ax.add_patch(Polygon([P@p for p in F], color=B if t != "A x" else O, alpha=0.8)); ax.set_title(t, loc="left")
fig.text(0.345, 0.97, "A →", fontsize=15, ha="center", color=SUB); fig.text(0.67, 0.97, "A⁻¹ →", fontsize=15, ha="center", color=SUB)
save(fig, "ex12-inverse")

# ex13 rank
fig = plt.figure(figsize=(13, 4.2))
pts = np.random.default_rng(1).uniform(-1, 1, (300, 3))
for k, (Mx, t) in enumerate([(np.eye(3), "rank 3: fills space"), (np.array([[1, 0, 0], [0, 1, 0], [0.5, 0.5, 0]]), "rank 2: flattened to a plane"), (np.array([[1, 0, 0], [0.5, 0, 0], [0.8, 0, 0]]), "rank 1: collapsed to a line")]):
    ax = fig.add_subplot(1, 3, k+1, projection="3d"); q = pts@Mx.T
    ax.scatter(q[:,0], q[:,1], q[:,2], s=6, color=[B, O, A][k], alpha=0.7); ax.set_title(t, fontsize=11)
    ax.set_xlim(-1, 1); ax.set_ylim(-1, 1); ax.set_zlim(-1, 1); ax.view_init(20, -55); ax.set_xticklabels([]); ax.set_yticklabels([]); ax.set_zticklabels([])
save(fig, "ex13-rank")

# ex14 frustum (side view)
fig, ax = plt.subplots(figsize=(8, 4)); ax.set_aspect("equal"); ax.axis("off")
n, f, half = 1.5, 6, np.radians(30)
ax.add_patch(Polygon([[n, -n*np.tan(half)], [f, -f*np.tan(half)], [f, f*np.tan(half)], [n, n*np.tan(half)]], color="#d8e7f8"))
ax.plot([0, f], [0, f*np.tan(half)], color=SUB, lw=1, ls="--"); ax.plot([0, f], [0, -f*np.tan(half)], color=SUB, lw=1, ls="--")
ax.plot([n, n], [-n*np.tan(half), n*np.tan(half)], color=B, lw=3); ax.text(n, n*np.tan(half)+0.25, "near", ha="center")
ax.plot([f, f], [-f*np.tan(half), f*np.tan(half)], color=O, lw=3); ax.text(f, f*np.tan(half)+0.25, "far", ha="center")
ax.plot(0, 0, "o", color=TXT); ax.text(-0.2, -0.45, "eye", ha="center")
ax.add_patch(Arc((0, 0), 2, 2, theta1=-30, theta2=30, color=TXT)); ax.text(1.05, 0.05, "fov", fontsize=10)
P_ = np.array([4.5, 1.6]); ax.plot(*P_, "o", color=A, ms=8); ax.text(P_[0]+0.15, P_[1], "point p", fontsize=10)
ax.plot([0, P_[0]], [0, P_[1]], color=A, lw=1.2); q = P_*n/P_[0]; ax.plot(*q, "o", color=A, ms=6)
ax.text(q[0]+0.12, q[1]-0.35, "projected: y/z", fontsize=10)
ax.set_xlim(-0.6, 7); ax.set_ylim(-3.8, 4.2); ax.set_title("Side view of the view frustum: only what is inside gets drawn", loc="left", fontsize=11)
save(fig, "ex14-frustum")

# ex15 complex plane
fig, ax = ax2d((-2.5, 2.5, -2, 2.5), size=(5.5, 5), title="Multiplying by a complex number rotates and scales")
z = np.array([2, 1]); arrow(ax, (0,0), z, B, label="z = 2 + i", lp=(2.05, 1.05))
arrow(ax, (0,0), (-1, 2), O, label="i·z = −1 + 2i  (rotated 90°)", lp=(-2.4, 2.25))
w = np.array([2*0.5 - 1*0.5, 2*0.5 + 1*0.5]); arrow(ax, (0,0), w, A, label="(0.5+0.5i)·z", lp=(w[0]+0.1, w[1]+0.15))
ax.set_xlabel("real part"); ax.set_ylabel("imaginary part")
save(fig, "ex15-complex-plane")
print("ok")
