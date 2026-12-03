#include "tester.hpp"
#include "tests.hpp"

typedef ft::matrix<float, 2, 2>		mat2;
typedef ft::matrix<float, 3, 3>		mat3;
typedef ft::matrix<float, 4, 4>		mat4;

void	test_ex10(void)
{
	test::section("ex10 - Row-echelon form");

	mat3	id = {{1., 0., 0.}, {0., 1., 0.}, {0., 0., 1.}};
	test::check_matrix("rref(I)", id.row_echelon(), id);
	test::check_matrix("rref([[1, 2], [3, 4]])", mat2{{1., 2.}, {3., 4.}}.row_echelon(), mat2{{1., 0.}, {0., 1.}});
	test::check_matrix("rref([[1, 2], [2, 4]])", mat2{{1., 2.}, {2., 4.}}.row_echelon(), mat2{{1., 2.}, {0., 0.}});

	ft::matrix<float, 3, 5>	m = {
		{8., 5., -2., 4., 28.},
		{4., 2.5, 20., 4., -4.},
		{8., 5., 1., 4., 17.}
	};
	test::check_matrix("rref of the subject's 3x5", m.row_echelon(), ft::matrix<float, 3, 5>{
		{1., 0.625, 0., 0., -12.1666667},
		{0., 0., 1., 0., -3.6666667},
		{0., 0., 0., 1., 29.5}
	}, 1e-4f);

	test::check_matrix("rref needs a row swap", mat2{{0., 1.}, {1., 0.}}.row_echelon(), mat2{{1., 0.}, {0., 1.}});
	test::check_matrix("rref of the zero matrix", mat3{}.row_echelon(), mat3{});
	test::check_matrix("rref of a rank-2 3x3", mat3{{1., 2., 3.}, {4., 5., 6.}, {7., 8., 9.}}.row_echelon(),
		mat3{{1., 0., -1.}, {0., 1., 2.}, {0., 0., 0.}}, 1e-5f);
	mat2	src = {{1., 2.}, {3., 4.}};
	src.row_echelon();
	test::check("row_echelon does not modify its input", src == mat2{{1., 2.}, {3., 4.}});
}

void	test_ex11(void)
{
	test::section("ex11 - Determinant");

	test::check_near("det([[1, -1], [-1, 1]])", mat2{{1., -1.}, {-1., 1.}}.determinant(), 0.f);
	test::check_near("det(2 * I3)", mat3{{2., 0., 0.}, {0., 2., 0.}, {0., 0., 2.}}.determinant(), 8.f);
	test::check_near("det([[8, 5, -2], [4, 7, 20], [7, 6, 1]])",
		mat3{{8., 5., -2.}, {4., 7., 20.}, {7., 6., 1.}}.determinant(), -174.f, 1e-3f);
	test::check_near("det of the subject's 4x4", mat4{
		{8., 5., -2., 4.},
		{4., 2.5, 20., 4.},
		{8., 5., 1., 4.},
		{28., -4., 17., 1.}
	}.determinant(), 1032.f, 1e-2f);

	test::check_near("det of a 1x1", ft::matrix<float, 1, 1>{{-3.5}}.determinant(), -3.5f);
	test::check_near("det([[1, 2], [3, 4]])", mat2{{1., 2.}, {3., 4.}}.determinant(), -2.f);
	test::check_near("det of a singular 3x3", mat3{{1., 2., 3.}, {4., 5., 6.}, {7., 8., 9.}}.determinant(), 0.f);
	test::check_near("swapping two rows flips the sign",
		mat3{{4., 7., 20.}, {8., 5., -2.}, {7., 6., 1.}}.determinant(), 174.f, 1e-3f);
	test::check_near("det(A^T) equals det(A)",
		mat3{{8., 5., -2.}, {4., 7., 20.}, {7., 6., 1.}}.transpose().determinant(), -174.f, 1e-3f);

	// Gaussian elimination: pivoting, sign tracking and edge cases.
	test::check_near("zero in the first pivot needs a row swap",
		mat3{{0., 2., 1.}, {1., 0., 0.}, {0., 0., 3.}}.determinant(), -6.f);
	test::check_near("det of an even 4x4 permutation is 1", mat4{
		{0., 1., 0., 0.},
		{1., 0., 0., 0.},
		{0., 0., 0., 1.},
		{0., 0., 1., 0.}
	}.determinant(), 1.f);
	test::check_near("det of an odd 3x3 permutation is -1",
		mat3{{0., 0., 1.}, {0., 1., 0.}, {1., 0., 0.}}.determinant(), -1.f);
	test::check_near("det with a zero row is 0", mat3{{1., 2., 3.}, {0., 0., 0.}, {4., 5., 6.}}.determinant(), 0.f);
	test::check_near("det with a zero column is 0", mat3{{0., 2., 3.}, {0., 5., 1.}, {0., 8., 9.}}.determinant(), 0.f);
	test::check_near("det of the zero matrix is 0", mat4{}.determinant(), 0.f);
	test::check_near("det of an upper triangular 4x4 is the diagonal product", mat4{
		{2., 9., -4., 7.},
		{0., -3., 5., 1.},
		{0., 0., 0.5, 6.},
		{0., 0., 0., 4.}
	}.determinant(), -12.f, 1e-4f);
	test::check("det of a tiny but invertible matrix is not 0",
		mat3{{1e-3f, 0., 0.}, {0., 1e-3f, 0.}, {0., 0., 1e-3f}}.determinant() != 0.f);

	mat3	a = {{2., -1., 0.}, {1., 3., 2.}, {0., 1., 4.}};
	mat3	b = {{1., 2., 0.}, {0., 1., -1.}, {3., 0., 2.}};
	test::check_near("det(AB) equals det(A) * det(B)",
		(a * b).determinant(), a.determinant() * b.determinant(), 1e-3f);
	test::check_near("det(kA) equals k^n * det(A)", (a * 2.f).determinant(), 8.f * a.determinant(), 1e-3f);

	test::check_near("det works with double",
		ft::matrix<double, 3, 3>{{8., 5., -2.}, {4., 7., 20.}, {7., 6., 1.}}.determinant(), -174., 1e-9);

	ft::matrix<double, 8, 8>	big;
	for (int i = 0; i < 8; ++i)
		big[i][(i + 1) % 8] = 2.;
	test::check_near("det of an 8x8 cyclic shift times 2 is -256", big.determinant(), -256., 1e-9);

	mat3	src = {{0., 2., 1.}, {1., 0., 0.}, {0., 0., 3.}};
	src.determinant();
	test::check("determinant does not modify its input", src == mat3{{0., 2., 1.}, {1., 0., 0.}, {0., 0., 3.}});
}

void	test_ex12(void)
{
	test::section("ex12 - Inverse");

	mat3	id = {{1., 0., 0.}, {0., 1., 0.}, {0., 0., 1.}};
	test::check_matrix("inverse(I)", id.inverse(), id);
	test::check_matrix("inverse(2 * I)", mat3{{2., 0., 0.}, {0., 2., 0.}, {0., 0., 2.}}.inverse(),
		mat3{{0.5, 0., 0.}, {0., 0.5, 0.}, {0., 0., 0.5}});

	mat3	a = {{8., 5., -2.}, {4., 7., 20.}, {7., 6., 1.}};
	mat3	inv = a.inverse();
	test::check_matrix("inverse([[8, 5, -2], [4, 7, 20], [7, 6, 1]])", inv, mat3{
		{0.649425287, 0.097701149, -0.655172414},
		{-0.781609195, -0.126436782, 0.965517241},
		{0.143678161, 0.074712644, -0.206896552}
	});
	test::check_matrix("A * inverse(A) is I", a * inv, id);
	test::check_matrix("inverse(A) * A is I", inv * a, id);
	test::check_matrix("inverse(inverse(A)) is A", inv.inverse(), a, 1e-4f);

	test::check_matrix("inverse needs a row swap", mat2{{0., 1.}, {1., 0.}}.inverse(), mat2{{0., 1.}, {1., 0.}});
	test::check_matrix("inverse([[1, 2], [3, 4]])", mat2{{1., 2.}, {3., 4.}}.inverse(), mat2{{-2., 1.}, {1.5, -0.5}});
	test::check_throws("singular 2x2 throws", [] { mat2{{1., 2.}, {2., 4.}}.inverse(); });
	test::check_throws("zero matrix throws", [] { mat3{}.inverse(); });
}

void	test_ex13(void)
{
	test::section("ex13 - Rank");

	test::check_eq("rank(I3)", mat3{{1., 0., 0.}, {0., 1., 0.}, {0., 0., 1.}}.rank(), 3);
	test::check_eq("rank of the subject's 3x4", ft::matrix<float, 3, 4>{
		{1., 2., 0., 0.},
		{2., 4., 0., 0.},
		{-1., 2., 1., 1.}
	}.rank(), 2);
	test::check_eq("rank of the subject's 4x3", ft::matrix<float, 4, 3>{
		{8., 5., -2.},
		{4., 7., 20.},
		{7., 6., 1.},
		{21., 18., 7.}
	}.rank(), 3);

	test::check_eq("rank of the zero matrix", mat3{}.rank(), 0);
	test::check_eq("rank of a single non-zero row", mat3{{0., 0., 0.}, {0., 0., 0.}, {1., -1., 2.}}.rank(), 1);
	test::check_eq("rank of a 2x4 with independent rows", ft::matrix<float, 2, 4>{{1., 0., 2., 0.}, {0., 0., 1., 3.}}.rank(), 2);
}
