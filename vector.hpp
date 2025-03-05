#pragma once

#include <matrix.hpp>
#include <vector>
#include <cassert>
#include <algorithm>

namespace	ft
{
	template <typename T, int Cols>
	class vector : public matrix<T, 1, Cols>
	{
		public:
			vector(void) : matrix<T, 1, Cols>()
			{
				this->_rows = 1;
				this->_cols = Cols;
				for (int i = 0; i < Cols; ++i)
					this->_m[0][i] = 0;
			}

			vector(std::initializer_list<T> init)
			{
				int i = 0;
				for (T value : init)
					this->_m[0][i++] = value;
				this->_rows = 1;
			}

			vector(int *m) 
			{
				for (int i = 0; i < Cols; ++i)
					this->_m[0][i] = m[i];
				this->_rows = 1;
			}

			vector(const vector &copy) : matrix<T, 1, Cols>(copy)
			{
				this->_rows = 1;
				for (int i = 0; i < Cols; ++i)
					this->_m[0][i] = copy[i];
			}

			vector(const matrix<T, 1, Cols> &m)
			{
				for (int i = 0; i < Cols; ++i)
					this->_m[0][i] = m[0][i];
				this->_rows = 1;
			}

			vector	&operator=(const vector &other)
			{
				for (int i = 0; i < Cols; ++i)
					this->_m[0][i] = other[i];
				this->_rows = 1;
				this->_cols = Cols;
				return *this;
			}

			virtual ~vector(void) {}

			T	&operator[](int const &n) { return this->_m[0][n]; }
			const T	&operator[](int const &n) const { return this->_m[0][n]; }

			T	dot_product(const vector &b) const
			{
				T	result = T{};

				for (int i = 0; i < Cols; ++i)
					result = std::fma(this->_m[0][i], b[i], result);
        		return result;
			}

			T	norm(void) const
			{
				T sum_of_squares = T{};

				for (size_t i = 0; i < Cols; ++i)
					sum_of_squares = std::fma(this->_m[0][i], this->_m[0][i], sum_of_squares);
				return std::sqrt(sum_of_squares);
			}

			T	norm_1(void) const
			{
				T	sum{};

				for (size_t i = 0; i < Cols; ++i)
					sum += this->_m[0][i];
				return std::abs(sum);
			}

			T	norm_inf(void) const
			{
				return std::abs(
					*std::max_element(
						this->_m[0],
						this->_m[0] + Cols,
						[](const int& a, const int& b) { return abs(a) < abs(b); }
					)
				);
			}

			void	normalize(void)
			{
				for (int i = 0; i < Cols; ++i)
					this->_m[0][i] /= this->norm();
			}

			template <int R = Cols, typename std::enable_if<R == 3, int>::type = 0>
			vector	cross_product(const vector &b)
			{
				vector	v;
				v[0] = std::fma(this->_m[0][1], b[2], -this->_m[0][2] * b[1]);
				v[1] = std::fma(this->_m[0][2], b[0], -this->_m[0][0] * b[2]);
				v[2] = std::fma(this->_m[0][0], b[1], -this->_m[0][1] * b[0]);
				return (v);
			}

			T	mean(void) const
			{
				T	sum{};

				for (size_t i = 0; i < Cols; ++i)
					sum += this->_m[0][i];
				return sum / Cols;
			}

			T	std_dev(void) const
			{
				T	m = this->mean();
				T	sum{};

				for (size_t i = 0; i < Cols; ++i)
					sum = std::fma(this->_m[0][i] - m, this->_m[0][i] - m, sum);
				return std::sqrt(sum / Cols);
			}
	};

	template <typename T, int Cols>
	vector<T, Cols> linear_combination(const std::initializer_list<vector<T, Cols>> &u, std::initializer_list<T> coefs)
	{
		assert(u.size() == coefs.size() && "Not the same size for vectors and coefs in linear combination");
		vector<T, Cols>	res;

		const vector<T, Cols>	*vecIt = u.begin();
		const T					*coefIt = coefs.begin();
		while (vecIt != u.end() && coefIt != coefs.end())
		{
			for (size_t i = 0; i < Cols; ++i)
				res[i] = std::fma(*coefIt, (*vecIt)[i], res[i]);
			++vecIt;
			++coefIt;
		}
		return res;
	}

	template <typename T, int Cols>
	float	angle_cos(const vector<T, Cols> &a, const vector<T, Cols> &b) { return a.dot_product(b) / (b.norm() * a.norm()); }
};

