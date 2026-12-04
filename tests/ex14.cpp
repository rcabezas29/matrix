#include <cmath>
#include "tester.hpp"
#include "tests.hpp"

typedef ft::matrix<float, 4, 4>		mat4;
typedef ft::vector<float, 4>		vec4;

static const float	g_pi = 3.14159265358979f;

//	ft::projection returns the matrix in column-major order, so the matrix
//	that multiplies camera-space points is its transpose.
static vec4	clip(const mat4 &proj, float x, float y, float z)
{
	return proj.transpose() * vec4{x, y, z, 1.};
}

//	Clip space -> normalized device coordinates (perspective divide).
static vec4	ndc(const mat4 &proj, float x, float y, float z)
{
	vec4	c = clip(proj, x, y, z);

	return vec4{c[0] / c[3], c[1] / c[3], c[2] / c[3], 1.};
}

void	test_ex14(void)
{
	test::section("ex14 - Projection matrix");

	//	fov = 90 degrees gives f = 1 / tan(45) = 1.
	test::check_matrix("fov 90, ratio 1, near 1, far 10", ft::projection(g_pi / 2, 1., 1., 10.), mat4{
		{1., 0., 0., 0.},
		{0., 1., 0., 0.},
		{0., 0., -10. / 9., -1.},
		{0., 0., -10. / 9., 0.}
	});

	//	fov = 60 degrees gives f = 1 / tan(30) = sqrt(3).
	const float	f = std::sqrt(3.f);
	test::check_matrix("fov 60, ratio 16/9, near 0.1, far 100", ft::projection(g_pi / 3, 16. / 9., 0.1, 100.), mat4{
		{f * 9.f / 16.f, 0., 0., 0.},
		{0., f, 0., 0.},
		{0., 0., 100.f / (0.1f - 100.f), -1.},
		{0., 0., 100.f * 0.1f / (0.1f - 100.f), 0.}
	}, 1e-4f);

	//	Column-major layout: the -1 that copies the depth into w is in the
	//	third column of P, so it is stored at [2][3].
	mat4	p = ft::projection(g_pi / 2, 4. / 3., 1., 10.);
	test::check_eq("column-major: proj[2][3] is -1", p[2][3], -1.f);
	test::check_eq("column-major: proj[3][3] is 0", p[3][3], 0.f);
	test::check_near("column-major: proj[3][2] is far*near / (near - far)", p[3][2], -10.f / 9.f);

	//	Behaviour of the matrix on camera-space points (camera looking down -z).
	const float	fov = g_pi / 3;
	const float	ratio = 16.f / 9.f;
	const float	near = 0.5f;
	const float	far = 50.f;
	const float	t = std::tan(fov / 2);
	mat4		proj = ft::projection(fov, ratio, near, far);

	test::check_near("w' is the distance in front of the camera", clip(proj, 1., 2., -7.)[3], 7.f);
	test::check_near("a point on the near plane has depth 0", ndc(proj, 0., 0., -near)[2], 0.f);
	test::check_near("a point on the far plane has depth 1", ndc(proj, 0., 0., -far)[2], 1.f);
	test::check_near("the top edge of the field of view maps to y = 1", ndc(proj, 0., t * 10.f, -10.)[1], 1.f);
	test::check_near("the bottom edge of the field of view maps to y = -1", ndc(proj, 0., -t * 10.f, -10.)[1], -1.f);
	test::check_near("the right edge (scaled by ratio) maps to x = 1", ndc(proj, t * ratio * 10.f, 0., -10.)[0], 1.f);
	test::check_near("the left edge (scaled by ratio) maps to x = -1", ndc(proj, -t * ratio * 10.f, 0., -10.)[0], -1.f);
	test::check_near("the camera axis maps to the center of the screen", ndc(proj, 0., 0., -20.)[0], 0.f);
	test::check_near("twice as far looks half as big",
		ndc(proj, 1., 1., -8.)[1], ndc(proj, 1., 1., -4.)[1] / 2.f);

	float	mid = ndc(proj, 0., 0., -(near + far) / 2.f)[2];
	test::check("depth is not linear: halfway in z is past 0.5 in NDC", mid > 0.5f && mid < 1.f);
	test::check("depth grows with the distance",
		ndc(proj, 0., 0., -2.)[2] < ndc(proj, 0., 0., -3.)[2]);
	test::check("closer than near is clipped (depth < 0)", ndc(proj, 0., 0., -near / 2.f)[2] < 0.f);
	test::check("farther than far is clipped (depth > 1)", ndc(proj, 0., 0., -far * 2.f)[2] > 1.f);

	test::check("a wider fov makes everything smaller",
		ft::projection(g_pi / 2, 1., 1., 10.)[1][1] < ft::projection(g_pi / 4, 1., 1., 10.)[1][1]);
	test::check_near("ratio only scales x",
		ft::projection(fov, 2., near, far)[0][0] * 2.f, ft::projection(fov, 1., near, far)[0][0]);
	test::check("the projection matrix is invertible", proj.determinant() != 0.f);
}
