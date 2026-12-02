#include "tester.hpp"
#include "tests.hpp"

typedef ft::vector<float, 2>		vec2;
typedef ft::vector<float, 3>		vec3;
typedef ft::matrix<float, 2, 2>		mat2;
typedef ft::matrix<float, 3, 3>		mat3;

//	Regression cases for the bugs fixed after the subject audit.
//	Each block names the issue it guards against.

static void	norm_1_mixed_signs(void)
{
	//	#1: norm_1 summed the values before taking the absolute value.
	test::check_near("#1 norm_1([1, -2, 3])", vec3{1., -2., 3.}.norm_1(), 6.f);
	test::check_near("#1 norm_1([-1, 2, -3])", vec3{-1., 2., -3.}.norm_1(), 6.f);
	test::check_near("#1 norm_1([5, -5])", vec2{5., -5.}.norm_1(), 10.f);
}

static void	normalize_once(void)
{
	//	#2: normalize() recomputed the norm after each coordinate changed.
	vec2	a = {3., 4.};
	a.normalize();
	test::check_matrix<float, 2, 1>("#2 normalize([3, 4])", a, vec2{0.6, 0.8});

	vec3	b = {1., -2., 2.};
	b.normalize();
	test::check_matrix<float, 3, 1>("#2 normalize([1, -2, 2])", b, vec3{1.f / 3.f, -2.f / 3.f, 2.f / 3.f});
	test::check_near("#2 normalized vector has norm 1", b.norm(), 1.f);
}

static void	not_equal(void)
{
	//	#3: operator!= returned false as soon as one element matched.
	mat2	a = {{1., 2.}, {3., 4.}};
	test::check_eq("#3 a != a", a != a, false);
	test::check_eq("#3 a != a copy differing in the last element", a != mat2{{1., 2.}, {3., 5.}}, true);
	test::check_eq("#3 a != a copy differing in the first element", a != mat2{{0., 2.}, {3., 4.}}, true);
	test::check_eq("#3 a != b with no element in common", a != mat2{{5., 6.}, {7., 8.}}, true);
}

static void	int_pointer_constructor(void)
{
	//	#4: matrix(int *) mixed up rows and columns and wrote out of
	//	bounds on non-square matrices (AddressSanitizer catches it).
	int	values[6] = {1, 2, 3, 4, 5, 6};

	test::check_matrix("#4 matrix<2, 3>(int *) is row-major", ft::matrix<float, 2, 3>(values),
		ft::matrix<float, 2, 3>{{1., 2., 3.}, {4., 5., 6.}});
	test::check_matrix("#4 matrix<3, 2>(int *) is row-major", ft::matrix<float, 3, 2>(values),
		ft::matrix<float, 3, 2>{{1., 2.}, {3., 4.}, {5., 6.}});
	test::check_matrix<float, 3, 1>("#4 vector<3>(int *)", vec3(values), vec3{1., 2., 3.});
}

static void	compound_assignment(void)
{
	//	#5: matrix += and -= were const (did not compile on use) and the
	//	member lerp() did not compile either.
	mat2	a = {{1., 2.}, {3., 4.}};
	mat2	b = {{10., 20.}, {30., 40.}};

	(a += b) += b;
	test::check_matrix("#5 (a += b) += b modifies a twice", a, mat2{{21., 42.}, {63., 84.}});
	test::check("#5 += returns *this", &(a += b) == &a);
	a -= b;
	a -= b;
	test::check_matrix("#5 a -= b", a, mat2{{11., 22.}, {33., 44.}});
	test::check("#5 -= returns *this", &(a -= b) == &a);

	mat2	c = {{1., 1.}, {1., 1.}};
	c += 2.f;
	c -= 0.5f;
	test::check_matrix("#5 scalar += and -=", c, mat2{{2.5, 2.5}, {2.5, 2.5}});

	mat2	m = {{2., 1.}, {3., 4.}};
	mat2	n = {{20., 10.}, {30., 40.}};
	test::check_matrix("#5 member lerp compiles and matches ft::lerp", m.lerp(n, 0.5f), mat2{{11., 5.5}, {16.5, 22.}});
}

static void	floating_point_tolerance(void)
{
	//	#6: row_echelon, rank and inverse tested pivots against exact zero,
	//	so rounding error turned singular matrices into invertible ones.
	mat3	tenths = {{0.1, 0.2, 0.3}, {0.4, 0.5, 0.6}, {0.7, 0.8, 0.9}};
	test::check_eq("#6 rank of a singular matrix with inexact entries", tenths.rank(), 2);
	test::check_throws("#6 inverse of a singular matrix with inexact entries throws", [tenths] { tenths.inverse(); });

	mat3	nine = {{1., 2., 3.}, {4., 5., 6.}, {7., 8., 9.}};
	test::check_eq("#6 rank([[1, 2, 3], [4, 5, 6], [7, 8, 9]])", nine.rank(), 2);
	test::check_throws("#6 inverse([[1, 2, 3], [4, 5, 6], [7, 8, 9]]) throws", [nine] { nine.inverse(); });

	mat2	third = {{1.f, 1.f / 3.f}, {3.f, 1.f}};
	test::check_eq("#6 rank of rows equal up to rounding", third.rank(), 1);
	test::check_throws("#6 inverse of rows equal up to rounding throws", [third] { third.inverse(); });
	test::check_matrix("#6 rref of rows equal up to rounding", third.row_echelon(), mat2{{1.f, 1.f / 3.f}, {0., 0.}});

	mat2	small = {{1e-3, 0.}, {0., 1e-3}};
	test::check_matrix("#6 small but regular matrix still inverts", small.inverse(), mat2{{1000., 0.}, {0., 1000.}}, 1e-2f);
}

void	test_regressions(void)
{
	test::section("Regressions - bugs fixed after the subject audit");

	norm_1_mixed_signs();
	normalize_once();
	not_equal();
	int_pointer_constructor();
	compound_assignment();
	floating_point_tolerance();
}
