#pragma once

#include <matrix.hpp>
#include <vector>

template <typename T>
class vector3 : public matrix<T, 1, 3>
{
	public:
		T	&x = this->_m[0][0];
		T	&y = this->_m[0][1];
		T	&z = this->_m[0][2];

		vector3(T x = 0, T y = 0, T z = 0)
		{
			this->_m[0][0] = x;
			this->_m[0][1] = y;
			this->_m[0][2] = z;
		}

		vector3(int *m) 
		{
			for (int i = 0; i < 3; ++i)
				this->_m[0][i] = m[i];
		}

		vector3(const vector3 &copy)
		{
			for (int i = 0; i < 3; ++i)
				this->_m[0][i] = copy[i];
		}

		vector3	&operator=(const vector3 &other)
		{
			for (int i = 0; i < 3; ++i)
				other[0][i] = this->_m[i];
		}

		virtual ~vector3(void) {}

		T	operator[](int const &n) { return this->_m[0][n]; }
		const T	operator[](int const &n) const { return this->_m[0][n]; }

		T	dot_product(const vector3 &b) const
		{
			return this->_m[0][0] * b[0] + this->_m[0][1] * b[1] + this->_m[0][2] * b[2];
		}

		vector3	cross_product(const vector3 &b)
		{
			vector3	v(this->y * b.z - this->z * b.y, this->z * b.x - this->x * b.z, this->x * b.y - this->y * b.x);
			return (v);
		}

		T	get_module(void) const { return sqrt(pow(this->x, 2) + pow(this->y, 2) + pow(this->z, 2)); }

		void	normalize(void)
		{
			this->x /= this->get_module();
			this->y /= this->get_module();
			this->z /= this->get_module();
		}

		float	cos(const vector3 &u) const { return this->dot_product(u) / (u.get_module() * this->get_module()); }
		
		float	sin(const vector3 &u) const { return 1 - this->cos(u); }
};

template <typename T>
vector3<T>	linear_combination(const std::vector<vector3<T>> &u, std::vector<T>	coefs)
{
	static_assert(u.size() == coefs.size(), "Not same size for vectors and coefs in linear combination");
	vector3<T>	res;

	for (size_t	i = 0; i < u.size(); ++i)
		res += u[i] * coefs[i];
	return res;
}
