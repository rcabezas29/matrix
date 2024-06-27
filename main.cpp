#include "vector.hpp"

int	main(void)
{
	//
	//	Add, substract and Scale
	//
	std::cout << "- Add, substract and Scale -" << std::endl;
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
	std::cout << "- Linear Combination -" << std::endl;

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
	std::cout << "- Linear Interpolation -" << std::endl;

	ft::matrix<float, 1, 2>	v3 = {{2.}, {1.}};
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
	// std::cout << ft::lerp(v3, u3, 0.3) << std::endl;
	std::cout << ft::lerp(m3, n3, 0.5) << std::endl;
	

	std::cout << "---------------------------" << std::endl;


	//
	//	Dot Product
	//
	std::cout << "- Dot Product -" << std::endl;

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
	std::cout << "- Norm -" << std::endl;

	ft::vector<float, 3>	u5 = {0., 0., 0.};
	ft::vector<float, 3>	v5 = {1., 2., 3};
	ft::vector<float, 3>	w5 = {-1., -2.};

	std::cout << u5.norm_1() << ", " << u5.norm() << ", " << u5.norm_inf() << std::endl;
	std::cout << v5.norm_1() << ", " << v5.norm() << ", " << v5.norm_inf() << std::endl;
	std::cout << w5.norm_1() << ", " << w5.norm() << ", " << w5.norm_inf() << std::endl;

	std::cout << "---------------------------" << std::endl;

	//
	//	Cosine
	//
	std::cout << "- Cosine -" << std::endl;

	ft::vector<float, 3>	u6 = {1., 0.};
	ft::vector<float, 3>	v6 = {1., 0.};
	std::cout << ft::angle_cos(u6, v6) << std::endl;

	u6 = {1., 0.};
	v6 = {0., 1.};
	std::cout << ft::angle_cos(u6, v6) << std::endl;
	
	u6 = {-1., 1.};
	v6 = {1., -1.};
	std::cout << ft::angle_cos(u6, v6) << std::endl;

	u6 = {2., 1.};
	v6 = {4., 2.};
	std::cout << ft::angle_cos(u6, v6) << std::endl;

	u6 = {1., 2., 3.};
	v6 = {4., 5., 6.};
	std::cout << ft::angle_cos(u6, v6) << std::endl;


	std::cout << "---------------------------" << std::endl;

	//
	//	Cross product
	//
	std::cout << "- Cross Product -" << std::endl;

	ft::vector<float, 3>	u7 = {0., 0., 1.};
	ft::vector<float, 3>	v7 = {1., 0., 0.};
	std::cout << u7.cross_product(v7) << std::endl;

	u7 = {1., 2., 3.};
	v7 = {4., 5., 6.};
	std::cout << u7.cross_product(v7) << std::endl;

	u7 = {4., 2., -3.};
	v7 = {-2., -5., 16.};
	std::cout << u7.cross_product(v7) << std::endl;


	std::cout << "---------------------------" << std::endl;

	//
	//	Linear Map - Matrix multiplication
	//
	std::cout << "- Linear Map - Matrix multiplication -" << std::endl;

	ft::matrix<float, 2, 2>	m8 = {
		{1., 0.},
		{0., 1.}
	};
	ft::matrix<float, 2, 1>	v8 = {{4.}, {2.}};

	std::cout << m8 * v8 << std::endl;

	m8 = {
		{2., 0.},
		{0., 2.}
	};
	std::cout << m8 * v8 << std::endl;

	m8 = {
		{2., -2.},
		{-2., 2.}
	};
	std::cout << m8 * v8 << std::endl;

	m8 = {
		{1., 0.},
		{0., 1.}
	};
	std::cout << m8 * m8 << std::endl;

	ft::matrix<float, 2, 2>	n8 = {
		{2., 1.},
		{4., 2.,}
	};
	std::cout << m8 * n8 << std::endl;

	m8 = {
		{3., -5.},
		{6., 8.}
	};
	std::cout << m8 * n8 << std::endl;


	std::cout << "---------------------------" << std::endl;

	//
	//	Trace
	//
	std::cout << "- Trace -" << std::endl;

	ft::matrix<float, 2, 2>	m9 = {
		{1., 0.},
		{0., 1.}
	};
	ft::matrix<float, 3, 3>	n9 = {
		{2., -5., 0.},
		{4., 3., 7,},
		{-2., 3., 4.}
	};
	ft::matrix<float, 3, 3>	u9 = {
		{-2., -8., 4.},
		{1., -23., 4,},
		{0., 6., 4.}
	};

	std::cout << m9.trace() << std::endl;
	std::cout << n9.trace() << std::endl;
	std::cout << u9.trace() << std::endl;

	std::cout << "---------------------------" << std::endl;

	//
	//	Transpose
	//
	std::cout << "- Transpose -" << std::endl;

	ft::matrix<float, 2, 2>	m10 = {
		{1., 0.},
		{0., 1.}
	};
	ft::matrix<float, 3, 3>	n10 = {
		{2., -5., 0.},
		{4., 3., 7,},
		{-2., 3., 4.}
	};
	ft::matrix<float, 2, 3>	u10 = {
		{-2., -8., 4.},
		{1., -23., 4,},
	};

	std::cout << m10.transpose() << std::endl;
	std::cout << n10.transpose() << std::endl;
	std::cout << u10.transpose() << std::endl;



	std::cout << "---------------------------" << std::endl;

	//
	//	Row-echelon Form
	//
	std::cout << "- Row-echelon Form -" << std::endl;

	ft::matrix<float, 3, 3>	m11 = {
		{1., 0, 0.},
		{0., 1., 0.},
		{0., 0., 1.}
	};
	ft::matrix<float, 2, 2>	n11 = {
		{1., 2.},
		{3., 4.}
	};
	ft::matrix<float, 2, 2>	o11 = {
		{1., 2.},
		{2., 4.}
	};
	ft::matrix<float, 3, 5>	p11 = {
		{8., 5., -2., 4., 28.},
		{4., 2.5, 20., 4., -4.},
		{8., 5., 1., 4., 17.},
	};

	std::cout << m11.row_echelon() << std::endl;
	std::cout << n11.row_echelon() << std::endl;
	std::cout << o11.row_echelon() << std::endl;
	std::cout << p11.row_echelon() << std::endl;

	std::cout << "---------------------------" << std::endl;

	//
	//	Determinant
	//
	std::cout << "- Determinant -" << std::endl;

	ft::matrix<float, 2, 2>	m12 = {
		{1., -1.},
		{-1., 1.}
	};
	ft::matrix<float, 3, 3>	n12 = {
		{2., 0., 0.},
		{0., 2., 0.},
		{0., 0., 2.}
	};
	ft::matrix<float, 3, 3>	o12 = {
		{8., 5., -2.},
		{4., 7., 20.},
		{7., 6., 1.}
	};
	ft::matrix<float, 4, 4>	p12 = {
		{8., 5., -2., 4.},
		{4., 2.5, 20., 4.},
		{8., 5., 1., 4.},
		{28., -4., 17, 1.},
	};

	std::cout << m12.determinant() << std::endl;
	std::cout << n12.determinant() << std::endl;
	std::cout << o12.determinant() << std::endl;
	std::cout << p12.determinant() << std::endl;


	std::cout << "---------------------------" << std::endl;

	//
	//	Inverse
	//
	std::cout << "- Inverse -" << std::endl;

	ft::matrix<float, 3, 3>	m13 = {
		{1., 0., 0.},
		{0., 1., 0.},
		{0., 0., 1.}
	};
	ft::matrix<float, 3, 3>	n13 = {
		{2., 0., 0.},
		{0., 2., 0.},
		{0., 0., 2.}
	};
	ft::matrix<float, 3, 3>	o13 = {
		{8., 5., -2.},
		{4., 7., 20.},
		{7., 6., 1.}
	};

	std::cout << m13.inverse() << std::endl;
	std::cout << n13.inverse() << std::endl;
	std::cout << o13.inverse() << std::endl;



	std::cout << "---------------------------" << std::endl;

	//
	//	Rank
	//
	std::cout << "- Rank -" << std::endl;

	ft::matrix<float, 3, 3>	m14 = {
		{1., 0, 0.},
		{0., 1., 0.},
		{0., 0., 1.}
	};
	ft::matrix<float, 3, 4>	n14 = {
		{1., 2., 0., 0.},
		{2., 4., 0., 0.},
		{-1., 2., 1., 1.}
	};
	ft::matrix<float, 4, 3>	o14 = {
		{8., 5., -2.},
		{4., 7., 20.},
		{7., 6., 1.},
		{21., 18., 7.}
	};
;
	std::cout << m14.rank() << std::endl;
	std::cout << n14.row_echelon() << std::endl;
	std::cout << n14.rank() << std::endl;
	std::cout << o14.rank() << std::endl;


	std::cout << "---------------------------" << std::endl;
}
