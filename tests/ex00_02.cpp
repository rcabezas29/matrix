#include "tester.hpp"
#include "tests.hpp"

typedef ft::vector<float, 2>		vec2;
typedef ft::vector<float, 3>		vec3;
typedef ft::matrix<float, 2, 2>		mat2;
typedef ft::matrix<float, 2, 3>		mat23;

void	test_ex00(void)
{
	test::section("ex00 - Add, subtract and scale");

	vec2	u = {2., 3.};
	vec2	v = {5., 7.};
	test::check_matrix<float, 2, 1>("[2, 3] + [5, 7]", u + v, vec2{7., 10.});
	test::check_matrix<float, 2, 1>("[2, 3] - [5, 7]", u - v, vec2{-3., -4.});
	test::check_matrix<float, 2, 1>("[2, 3] * 2", u * 2.f, vec2{4., 6.});

	mat2	m = {{1., 2.}, {3., 4.}};
	mat2	n = {{7., 4.}, {-2., 2.}};
	test::check_matrix("[[1, 2], [3, 4]] + [[7, 4], [-2, 2]]", m + n, mat2{{8., 6.}, {1., 6.}});
	test::check_matrix("[[1, 2], [3, 4]] - [[7, 4], [-2, 2]]", m - n, mat2{{-6., -2.}, {5., 2.}});
	test::check_matrix("[[1, 2], [3, 4]] * 2", m * 2.f, mat2{{2., 4.}, {6., 8.}});

	//	Extra cases: non-square shapes, scaling by 0 and negative numbers,
	//	and the in-place variants.
	mat23	a = {{1., 2., 3.}, {4., 5., 6.}};
	mat23	b = {{-1., 0., 1.}, {0.5, -0.5, 2.}};
	test::check_matrix("2x3 + 2x3", a + b, mat23{{0., 2., 4.}, {4.5, 4.5, 8.}});
	test::check_matrix("2x3 - 2x3", a - b, mat23{{2., 2., 2.}, {3.5, 5.5, 4.}});
	test::check_matrix("2x3 * -1.5", a * -1.5f, mat23{{-1.5, -3., -4.5}, {-6., -7.5, -9.}});
	test::check_matrix<float, 3, 1>("[1, -2, 3] * 0", vec3{1., -2., 3.} * 0.f, vec3{0., 0., 0.});

	mat2	c = m;
	c *= 3.f;
	test::check_matrix("m *= 3", c, mat2{{3., 6.}, {9., 12.}});
	c /= 3.f;
	test::check_matrix("(m * 3) /= 3", c, m);
	test::check("operands are left untouched", m == mat2{{1., 2.}, {3., 4.}} && n == mat2{{7., 4.}, {-2., 2.}});
}

void	test_ex01(void)
{
	test::section("ex01 - Linear combination");

	vec3	e1 = {1., 0., 0.};
	vec3	e2 = {0., 1., 0.};
	vec3	e3 = {0., 0., 1.};
	vec3	v1 = {1., 2., 3.};
	vec3	v2 = {0., 10., -100.};

	test::check_matrix<float, 3, 1>("10*e1 - 2*e2 + 0.5*e3",
		ft::linear_combination<float, 3>({e1, e2, e3}, {10.f, -2.f, 0.5f}), vec3{10., -2., 0.5});
	test::check_matrix<float, 3, 1>("10*[1, 2, 3] - 2*[0, 10, -100]",
		ft::linear_combination<float, 3>({v1, v2}, {10.f, -2.f}), vec3{10., 0., 230.});

	test::check_matrix<float, 3, 1>("single vector scaled by -3",
		ft::linear_combination<float, 3>({v1}, {-3.f}), vec3{-3., -6., -9.});
	test::check_matrix<float, 3, 1>("all coefficients zero",
		ft::linear_combination<float, 3>({v1, v2}, {0.f, 0.f}), vec3{0., 0., 0.});
	test::check_matrix<float, 2, 1>("[1, 1] - [1, 1] in 2D",
		ft::linear_combination<float, 2>({vec2{1., 1.}, vec2{1., 1.}}, {1.f, -1.f}), vec2{0., 0.});
}

void	test_ex02(void)
{
	test::section("ex02 - Linear interpolation");

	test::check_near("lerp(0, 1, 0)", ft::lerp(0.f, 1.f, 0.f), 0.f);
	test::check_near("lerp(0, 1, 1)", ft::lerp(0.f, 1.f, 1.f), 1.f);
	test::check_near("lerp(0, 1, 0.5)", ft::lerp(0.f, 1.f, 0.5f), 0.5f);
	test::check_near("lerp(21, 42, 0.3)", ft::lerp(21.f, 42.f, 0.3f), 27.3f);

	vec2	u = {2., 1.};
	vec2	v = {4., 2.};
	test::check_matrix<float, 2, 1>("lerp([2, 1], [4, 2], 0.3)", ft::lerp(u, v, 0.3f), vec2{2.6, 1.3});

	mat2	m = {{2., 1.}, {3., 4.}};
	mat2	n = {{20., 10.}, {30., 40.}};
	test::check_matrix("lerp([[2, 1], [3, 4]], [[20, 10], [30, 40]], 0.5)",
		ft::lerp(m, n, 0.5f), mat2{{11., 5.5}, {16.5, 22.}});

	//	Endpoints and the double-precision overload.
	test::check_matrix("lerp(m, n, 0) is m", ft::lerp(m, n, 0.f), m);
	test::check_matrix("lerp(m, n, 1) is n", ft::lerp(m, n, 1.f), n);
	test::check_near("lerp(-1, 1, 0.25) with doubles", ft::lerp(-1., 1., 0.25), -0.5);
}
