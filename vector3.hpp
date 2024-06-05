#pragma once

#include <vector.hpp>
#include <vector>

namespace	ft
{
	template <typename T>
	class vector3 : public vector<T, 3>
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

			vector3(const vector<float, 3> &copy)
			{
				for (int i = 0; i < 3; ++i)
					this->_m[0][i] = copy[i];
			}

			vector3(const matrix<T, 1, 3> &copy)
			{
				x = copy[0][0];
				y = copy[0][1];
				z = copy[0][2];
			}

			vector3	&operator=(const vector3 &other)
			{
				for (int i = 0; i < 3; ++i)
					this->_m[0][i] = other[i];
				return *this;
			}

			virtual ~vector3(void) {}

			vector3	cross_product(const vector3 &b) const
			{
				vector3	v(this->y * b.z - this->z * b.y, this->z * b.x - this->x * b.z, this->x * b.y - this->y * b.x);
				return (v);
			}

			float	cos(const vector3 &u) const { return this->dot_product(u) / (u.norm() * this->norm()); }
			
			float	sin(const vector3 &u) const { return 1 - this->cos(u); }

			bool  are_parallel(const vector3 &second) const
			{
				return (
					!(this->y * second.z - this->z * second.y) &&
					!(this->z * second.x - this->x * second.z) &&
					!(this->x * second.y - this->y * second.x)
				);
			}

			vector3	rrf(vector3 k, float angle) const
			{
				return	vector3(*this * cos(angle) + (k.cross_product(*this)) * sin(angle) + k * (k.dot_product(*this) * (1 - cos(angle))));
			}
	};

	template <typename T>
	std::ostream &operator<<(std::ostream &out, const ft::vector3<T> &m)
	{
		out << "(" << m[0] << ", " << m[1] << ", " << m[2] << ")"; 
		return out;
	}
};