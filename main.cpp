#include "vector3.hpp"

int	main(void)
{
	//
	//	Add, substract and Scale
	//
	ft::vector<float, 2>	u1 = {2., 3.};
	ft::vector<float, 2>	v1 = {5., 7.};

	std::cout << u1 + v1 << std::endl;
	std::cout << u1 - v1 << std::endl;
	std::cout << u1 * 2 << std::endl;

	ft::matrix<float, 2, 2> m1 = {
		{1., 2.},
		{3., 4.}
	};
	ft::matrix<float, 2, 2> n1 = {
		{7., 4.},
		{-2., 2.}
	};

	std::cout << m1 + n1 << std::endl;
	std::cout << m1 - n1 << std::endl;
	std::cout << m1 * 2 << std::endl;

	std::cout << "---------------------------" << std::endl;

	//
	//	Linear Combination
	//

	ft::vector<float, 3>	e1 = {1., 0., 0.};
	ft::vector<float, 3>	e2 = {0., 1., 0.};
	ft::vector<float, 3>	e3 = {0., 0., 1.};
	
	ft::vector<float, 3>	u2 = {1., 2., 3.};
	ft::vector<float, 3>	v2 = {0., 10., -100.};

	std::cout << ft::linear_combination<float, 3>({e1, e2, e3}, {10., -2., 0.5}) << std::endl;
	std::cout << ft::linear_combination<float, 3>({u2, v2}, {10., -2.}) << std::endl;
	

	std::cout << "---------------------------" << std::endl;

	//
	//	Linear Interpolation
	//

	ft::vector<float, 2>	v3 = {{2., 1.}};
	ft::vector<float, 2>	u3 = {{4., 2.}};

	ft::matrix<float, 2, 2> m3 = {
		{2., 1.},
		{3., 4.}
	};
	ft::matrix<float, 2, 2>	n3 = {
		{20., 10.},
		{30., 40.}
	};
	

	std::cout << ft::lerp(0., 1., 0.) << std::endl;
	std::cout << ft::lerp(0., 1., 1.) << std::endl;
	std::cout << ft::lerp(0., 1., 0.5) << std::endl;
	std::cout << ft::lerp(21., 42., 0.3) << std::endl;
	std::cout << ft::lerp(v3, u3, 0.3) << std::endl;
	std::cout << ft::lerp(m3, n3, 0.5) << std::endl;
	

	std::cout << "---------------------------" << std::endl;


	//
	//	Dot Product
	//

	ft::vector<float, 3>	u4 = {0., 0.};
	ft::vector<float, 3>	v4 = {1., 1.};
	std::cout << u4.dot_product(v4) << std::endl;

	u4 = {1., 1.};
	v4 = {1., 1.};
	std::cout << u4.dot_product(v4) << std::endl;

	u4 = {-1., 6.};
	v4 = {3., 2.};
	std::cout << u4.dot_product(v4) << std::endl;


	std::cout << "---------------------------" << std::endl;

	//
	//	Norm
	//

	ft::vector<float, 3>	u5 = {0., 0., 0.};
	ft::vector<float, 3>	v5 = {1., 2., 3};
	ft::vector<float, 3>	w5 = {-1., -2.};

	std::cout << u5.norm_1() << ", " << u5.norm() << ", " << u5.norm_inf() << std::endl;
	std::cout << v5.norm_1() << ", " << v5.norm() << ", " << v5.norm_inf() << std::endl;
	std::cout << w5.norm_1() << ", " << w5.norm() << ", " << w5.norm_inf() << std::endl;

	std::cout << "---------------------------" << std::endl;
	std::cout << "---------------------------" << std::endl;
}
