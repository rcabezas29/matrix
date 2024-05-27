#pragma once

#include <matrix.hpp>
#include <vector>
#include <cassert>

namespace	ft
{
	template <typename T, int Rows>
	class vector : public matrix<T, 1, Rows>
	{
		public:
			vector(void)
			{
				for (int i = 0; i < Rows; ++i)
					this->_m[0][i] = 0;
			}

			vector(std::initializer_list<T> init)
			{
				int i = 0;
				for (T value : init)
					this->_m[0][i++] = value;
			}

			vector(int *m) 
			{
				for (int i = 0; i < Rows; ++i)
					this->_m[0][i] = m[i];
			}

			vector(const vector &copy)
			{
				for (int i = 0; i < Rows; ++i)
					this->_m[0][i] = copy[i];
			}

			vector	&operator=(const vector &other)
			{
				for (int i = 0; i < Rows; ++i)
					other[0][i] = this->_m[i];
			}

			virtual ~vector(void) {}

			T	&operator[](int const &n) { return this->_m[0][n]; }
			const T	&operator[](int const &n) const { return this->_m[0][n]; }

			T	dot_product(const vector &b) const
			{
				static_assert(this->size() == b.size(), "Vectors must be of the same size for dot product");
				T	result = T{};

				for (int i = 0; i < Rows; ++i)
					result = std::fma(this->_m[i], b[i], result);
        		return result;
			}

			T	get_module(void) const
			{
				T sum_of_squares = T{};

				for (size_t i = 0; i < Rows; ++i)
					sum_of_squares = std::fma(this->_m[i], this->_m[i], sum_of_squares);
				return std::sqrt(sum_of_squares);
			}

			void	normalize(void)
			{
				for (int i = 0; i < Rows; ++i)
					this->_m[i] /= this->get_module();
			}
	};

	template <typename T, int Rows>
	vector<T, Rows> linear_combination(const std::initializer_list<vector<T, Rows>> &u, std::initializer_list<T> coefs) {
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

};
