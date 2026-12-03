#include "tester.hpp"
#include "tests.hpp"

typedef ft::vector<float, 2>	vec2;
typedef ft::vector<float, 3>	vec3;

void	test_ex03(void)
{
	test::section("ex03 - Dot product");

	test::check_near("[0, 0] . [1, 1]", vec2{0., 0.}.dot_product(vec2{1., 1.}), 0.f);
	test::check_near("[1, 1] . [1, 1]", vec2{1., 1.}.dot_product(vec2{1., 1.}), 2.f);
	test::check_near("[-1, 6] . [3, 2]", vec2{-1., 6.}.dot_product(vec2{3., 2.}), 9.f);

	test::check_near("[1, 2, 3] . [4, -5, 6]", vec3{1., 2., 3.}.dot_product(vec3{4., -5., 6.}), 12.f);
	test::check_near("orthogonal vectors", vec3{1., 0., 0.}.dot_product(vec3{0., 3., -7.}), 0.f);
	test::check_near("u . u equals |u|^2", vec3{2., -3., 6.}.dot_product(vec3{2., -3., 6.}), 49.f);
}

void	test_ex04(void)
{
	test::section("ex04 - Norm");

	vec3	u = {0., 0., 0.};
	test::check_near("norm_1([0, 0, 0])", u.norm_1(), 0.f);
	test::check_near("norm([0, 0, 0])", u.norm(), 0.f);
	test::check_near("norm_inf([0, 0, 0])", u.norm_inf(), 0.f);

	vec3	v = {1., 2., 3.};
	test::check_near("norm_1([1, 2, 3])", v.norm_1(), 6.f);
	test::check_near("norm([1, 2, 3])", v.norm(), 3.74165738f);
	test::check_near("norm_inf([1, 2, 3])", v.norm_inf(), 3.f);

	vec2	w = {-1., -2.};
	test::check_near("norm_1([-1, -2])", w.norm_1(), 3.f);
	test::check_near("norm([-1, -2])", w.norm(), 2.236067977f);
	test::check_near("norm_inf([-1, -2])", w.norm_inf(), 2.f);

	vec3	x = {3., -4., 0.};
	test::check_near("norm([3, -4, 0])", x.norm(), 5.f);
	test::check_near("norm_inf picks the largest absolute value", vec3{1., -7., 5.}.norm_inf(), 7.f);
}

void	test_ex05(void)
{
	test::section("ex05 - Cosine");

	test::check_near("cos([1, 0], [1, 0])", ft::angle_cos(vec2{1., 0.}, vec2{1., 0.}), 1.f);
	test::check_near("cos([1, 0], [0, 1])", ft::angle_cos(vec2{1., 0.}, vec2{0., 1.}), 0.f);
	test::check_near("cos([-1, 1], [1, -1])", ft::angle_cos(vec2{-1., 1.}, vec2{1., -1.}), -1.f);
	test::check_near("cos([2, 1], [4, 2])", ft::angle_cos(vec2{2., 1.}, vec2{4., 2.}), 1.f);
	test::check_near("cos([1, 2, 3], [4, 5, 6])", ft::angle_cos(vec3{1., 2., 3.}, vec3{4., 5., 6.}), 0.974631846f);

	test::check_near("cos is symmetric", ft::angle_cos(vec3{4., 5., 6.}, vec3{1., 2., 3.}), 0.974631846f);
	test::check_near("cos of 60 degrees", ft::angle_cos(vec2{1., 0.}, vec2{1., 1.7320508f}), 0.5f);
}

void	test_ex06(void)
{
	test::section("ex06 - Cross product");

	test::check_matrix<float, 3, 1>("[0, 0, 1] x [1, 0, 0]",
		vec3{0., 0., 1.}.cross_product(vec3{1., 0., 0.}), vec3{0., 1., 0.});
	test::check_matrix<float, 3, 1>("[1, 2, 3] x [4, 5, 6]",
		vec3{1., 2., 3.}.cross_product(vec3{4., 5., 6.}), vec3{-3., 6., -3.});
	test::check_matrix<float, 3, 1>("[4, 2, -3] x [-2, -5, 16]",
		vec3{4., 2., -3.}.cross_product(vec3{-2., -5., 16.}), vec3{17., -58., -16.});

	vec3	a = {1., 2., 3.};
	vec3	b = {4., 5., 6.};
	vec3	c = a.cross_product(b);
	test::check_matrix<float, 3, 1>("v x u is -(u x v)", b.cross_product(a), c * -1.f);
	test::check_matrix<float, 3, 1>("u x u is the zero vector", a.cross_product(a), vec3{0., 0., 0.});
	test::check("u x v is orthogonal to u and v", test::near(c.dot_product(a), 0.f, 1e-5f) && test::near(c.dot_product(b), 0.f, 1e-5f));
}
