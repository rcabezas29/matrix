#pragma once

#include <matrix.hpp>
#include <vector>
#include <cassert>
#include <algorithm>

namespace	ft
{
	template <typename T, int Rows>
	class vector : public matrix<T, Rows, 1>
	{
		public:
			vector(void) : matrix<T, Rows, 1>()
			{
				this->_rows = Rows;
				this->_cols = 1;
				for (int i = 0; i < Rows; ++i)
					this->_m[i][0] = 0;
			}

			vector(std::initializer_list<T> init)
			{
				int i = 0;
				for (T value : init)
					this->_m[i++][0] = value;
				this->_cols = 1;
			}

			vector(int *m) 
			{
				for (int i = 0; i < Rows; ++i)
					this->_m[i][0] = m[i];
				this->_cols = 1;
			}

			vector(const vector &copy) : matrix<T, Rows, 1>(copy)
			{
				this->_cols = 1;
				for (int i = 0; i < Rows; ++i)
					this->_m[i][0] = copy[i];
			}

			vector(const matrix<T, Rows, 1> &m)
			{
				for (int i = 0; i < Rows; ++i)
					this->_m[i][0] = m[i][0];
				this->_cols = 1;
			}

			vector	&operator=(const vector &other)
			{
				for (int i = 0; i < Rows; ++i)
					this->_m[i][0] = other[i];
				this->_rows = Rows;
				this->_cols = 1;
				return *this;
			}

			virtual ~vector(void) {}

			T	&operator[](int const &n) { return this->_m[n][0]; }
			const T	&operator[](int const &n) const { return this->_m[n][0]; }

			T	dot_product(const vector &b) const
			{
				T	result = T{};

				for (int i = 0; i < Rows; ++i)
					result = std::fma(this->_m[i][0], b[i], result);
        		return result;
			}

			T	norm(void) const
			{
				T sum_of_squares = T{};

				for (size_t i = 0; i < Rows; ++i)
					sum_of_squares = std::fma(this->_m[i][0], this->_m[i][0], sum_of_squares);
				return std::sqrt(sum_of_squares);
			}

			T	norm_1(void) const
			{
				T	sum{};

				for (size_t i = 0; i < Rows; ++i)
					sum += std::abs(this->_m[i][0]);
				return sum;
			}

			T	norm_inf(void) const
			{
				T	max_val = std::abs(this->_m[0][0]);
				for (size_t i = 1; i < Rows; ++i)
				{
					T val = std::abs(this->_m[i][0]);
					if (val > max_val)
						max_val = val;
				}
				return max_val;
			}

			void	normalize(void)
			{
				T	n = this->norm();

				for (int i = 0; i < Rows; ++i)
					this->_m[i][0] /= n;
			}

			template <int R = Rows, typename std::enable_if<R == 3, int>::type = 0>
			vector	cross_product(const vector &b)
			{
				vector	v;
				v[0] = std::fma(this->_m[1][0], b[2], -this->_m[2][0] * b[1]);
				v[1] = std::fma(this->_m[2][0], b[0], -this->_m[0][0] * b[2]);
				v[2] = std::fma(this->_m[0][0], b[1], -this->_m[1][0] * b[0]);
				return (v);
			}
	};

	template <typename T, int Rows>
	vector<T, Rows> linear_combination(const std::initializer_list<vector<T, Rows>> &u, std::initializer_list<T> coefs)
	{
		assert(u.size() == coefs.size() && "Not the same size for vectors and coefs in linear combination");
		vector<T, Rows>	res;

		const vector<T, Rows>	*vecIt = u.begin();
		const T					*coefIt = coefs.begin();
		while (vecIt != u.end() && coefIt != coefs.end())
		{
			for (size_t i = 0; i < Rows; ++i)
				res[i] = std::fma(*coefIt, (*vecIt)[i], res[i]);
			++vecIt;
			++coefIt;
		}
		return res;
	}

	template <typename T, int Rows>
	float	angle_cos(const vector<T, Rows> &a, const vector<T, Rows> &b) { return a.dot_product(b) / (b.norm() * a.norm()); }
};

