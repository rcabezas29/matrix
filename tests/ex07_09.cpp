#include "tester.hpp"
#include "tests.hpp"

typedef ft::vector<float, 2>		vec2;
typedef ft::vector<float, 3>		vec3;
typedef ft::matrix<float, 2, 2>		mat2;
typedef ft::matrix<float, 3, 3>		mat3;
typedef ft::matrix<float, 2, 3>		mat23;
typedef ft::matrix<float, 3, 2>		mat32;

void	test_ex07(void)
{
	test::section("ex07 - Linear map, matrix multiplication");

	vec2	v = {4., 2.};
	test::check_matrix<float, 2, 1>("[[1, 0], [0, 1]] * [4, 2]", mat2{{1., 0.}, {0., 1.}} * v, vec2{4., 2.});
	test::check_matrix<float, 2, 1>("[[2, 0], [0, 2]] * [4, 2]", mat2{{2., 0.}, {0., 2.}} * v, vec2{8., 4.});
	test::check_matrix<float, 2, 1>("[[2, -2], [-2, 2]] * [4, 2]", mat2{{2., -2.}, {-2., 2.}} * v, vec2{4., -4.});

	mat2	id = {{1., 0.}, {0., 1.}};
	mat2	n = {{2., 1.}, {4., 2.}};
	test::check_matrix("I * I", id * id, id);
	test::check_matrix("I * [[2, 1], [4, 2]]", id * n, n);
	test::check_matrix("[[3, -5], [6, 8]] * [[2, 1], [4, 2]]", mat2{{3., -5.}, {6., 8.}} * n, mat2{{-14., -7.}, {44., 22.}});

	//	Non-square shapes: (2x3) * (3x2) = 2x2, (3x2) * (2x3) = 3x3, (2x3) * v3 = v2.
	mat23	a = {{1., 2., 3.}, {4., 5., 6.}};
	mat32	b = {{7., 8.}, {9., 10.}, {11., 12.}};
	test::check_matrix("(2x3) * (3x2)", a * b, mat2{{58., 64.}, {139., 154.}});
	test::check_matrix("(3x2) * (2x3)", b * a, mat3{{39., 54., 69.}, {49., 68., 87.}, {59., 82., 105.}});
	test::check_matrix<float, 2, 1>("(2x3) * [1, 0, -1]", a * vec3{1., 0., -1.}, vec2{-2., -2.});
	test::check("product is not commutative", mat2{{3., -5.}, {6., 8.}} * n != n * mat2{{3., -5.}, {6., 8.}});
}

void	test_ex08(void)
{
	test::section("ex08 - Trace");

	test::check_near("trace([[1, 0], [0, 1]])", mat2{{1., 0.}, {0., 1.}}.trace(), 2.f);
	test::check_near("trace([[2, -5, 0], [4, 3, 7], [-2, 3, 4]])",
		mat3{{2., -5., 0.}, {4., 3., 7.}, {-2., 3., 4.}}.trace(), 9.f);
	test::check_near("trace([[-2, -8, 4], [1, -23, 4], [0, 6, 4]])",
		mat3{{-2., -8., 4.}, {1., -23., 4.}, {0., 6., 4.}}.trace(), -21.f);

	test::check_near("trace of the zero matrix", mat3{}.trace(), 0.f);
	test::check_near("trace(A^T) equals trace(A)",
		mat3{{2., -5., 0.}, {4., 3., 7.}, {-2., 3., 4.}}.transpose().trace(), 9.f);
}

void	test_ex09(void)
{
	test::section("ex09 - Transpose");

	mat2	id = {{1., 0.}, {0., 1.}};
	test::check_matrix("transpose of I", id.transpose(), id);

	mat3	n = {{2., -5., 0.}, {4., 3., 7.}, {-2., 3., 4.}};
	test::check_matrix("transpose of a 3x3", n.transpose(), mat3{{2., 4., -2.}, {-5., 3., 3.}, {0., 7., 4.}});

	mat23	u = {{-2., -8., 4.}, {1., -23., 4.}};
	mat32	ut = u.transpose();
	test::check_matrix("transpose of a 2x3 is a 3x2", ut, mat32{{-2., 1.}, {-8., -23.}, {4., 4.}});
	test::check("3x2 shape", ut.get_rows() == 3 && ut.get_columns() == 2);
	test::check_matrix("(A^T)^T is A", ut.transpose(), u);

	ft::matrix<float, 1, 3>	row = vec3{1., 2., 3.}.transpose();
	test::check_matrix("column vector becomes a row", row, ft::matrix<float, 1, 3>{{1., 2., 3.}});

	mat23	a = {{1., 2., 3.}, {4., 5., 6.}};
	mat32	b = {{7., 8.}, {9., 10.}, {11., 12.}};
	test::check_matrix("(AB)^T is B^T A^T", (a * b).transpose(), b.transpose() * a.transpose());
}
