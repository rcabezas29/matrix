#include "vector3.hpp"

int	main(void)
{
	vector3<float> m(8, 5, 4);

	vector3<float>	n(5, 8, 1);
	n /= 4;

	std::cout << m << std::endl;

	m.normalize();

	std::cout << m << std::endl;

	std::cout << "[" << m.x << " " << m.y << " " << m.z << " ]" << std::endl;
}
