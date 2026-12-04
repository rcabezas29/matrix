#pragma once

#include <iostream>
#include <stdexcept>
#include <utility>
#include <cmath>
#include <cassert>

namespace	ft
{
	template <typename T, int Rows, int Cols>
	class matrix
	{
		protected:
			T	_m[Rows][Cols];
			int	_rows = Rows;
			int	_cols = Cols;

			static T	abs_val(const T &x) { return x < T{} ? -x : x; }

			static bool	is_zero(const T &x)
			{
				const T	epsilon = T(1e-6);

				return x < epsilon && x > -epsilon;
			}

		public:
			matrix(void)
			{
				for (int i = 0; i < this->_cols * this->_rows; ++i)
					this->_m[i / this->_cols][i % this->_cols] = 0;
			}

			matrix(std::initializer_list<std::initializer_list<T>>	init)
			{
				int	i = 0;
				for (const auto& sublist : init)
				{
					int	j = 0;
					for (const auto& element : sublist)
					{
						this->_m[i][j] = element;
						++j;
					}
					++i;
				}
			}

			matrix(int *m)
			{
				for (int i = 0; i < this->_cols * this->_rows; ++i)
					this->_m[i / this->_cols][i % this->_cols] = m[i];
			}

			matrix(const matrix &copy)
			{
				this->_cols = copy.get_columns();
				this->_rows = copy.get_rows();
				for (int i = 0; i < this->_rows; ++i)
					for (int j = 0; j < this->_cols; ++j)
						this->_m[i][j] = copy[i][j];
			}

			matrix	&operator=(const matrix &other)
			{
				this->_cols = other.get_columns();
				this->_rows = other.get_rows();
				for (int i = 0; i < this->_rows; ++i)
					for (int j = 0; j < this->_cols; ++j)
						this->_m[i][j] = other[i][j];
				return *this;
			}

			virtual ~matrix(void) {}

			const T	(&get_values() const) [Rows][Cols] { return _m; }
			int	get_rows(void) const { return this->_rows; }
			int	get_columns(void) const { return this->_cols; }

			std::pair<int, int>	size(void) const { return std::make_pair(this->_rows, this->_cols); }

			bool	is_square(void) const { return this->_cols == this->_rows; }

			matrix	operator+(const T &b) const
			{
				matrix	ret = *this;

				for (int i = 0; i < this->_rows; ++i)
					for (int j = 0; j < this->_cols; ++j)
						ret[i][j] += b;
				return ret;
			}

			matrix	operator-(const T &b) const
			{
				matrix	ret = *this;

				for (int i = 0; i < this->_rows; ++i)
					for (int j = 0; j < this->_cols; ++j)
						ret[i][j] -= b;
				return ret;
			}

			matrix	operator*(const T &b) const
			{
				matrix	ret = *this;

				for (int i = 0; i < this->_rows; ++i)
					for (int j = 0; j < this->_cols; ++j)
						ret[i][j] *= b;
				return ret;
			}

			matrix	operator/(const T &b) const
			{
				matrix	ret = *this;

				for (int i = 0; i < this->_rows; ++i)
					for (int j = 0; j < this->_cols; ++j)
						ret[i][j] /= b;
				return ret;
			}

			matrix	&operator+=(const T &b)
			{
				for (int i = 0; i < this->_rows; ++i)
					for (int j = 0; j < this->_cols; ++j)
						this->_m[i][j] += b;
				return *this;
			}

			matrix	&operator-=(const T &b)
			{
				for (int i = 0; i < this->_rows; ++i)
					for (int j = 0; j < this->_cols; ++j)
						this->_m[i][j] -= b;
				return *this;
			}

			matrix	&operator*=(const T &b)
			{
				for (int i = 0; i < this->_rows; ++i)
					for (int j = 0; j < this->_cols; ++j)
						this->_m[i][j] *= b;
				return *this;
			}

			matrix	&operator/=(const T &b)
			{
				for (int i = 0; i < this->_rows; ++i)
					for (int j = 0; j < this->_cols; ++j)
						this->_m[i][j] /= b;
				return *this;
			}

			T	*operator[](int const &n) { return this->_m[n]; }
			const T	*operator[](int const &n) const { return this->_m[n]; }

			bool	operator==(matrix const &second) const
			{
				for (int i = 0; i < this->_rows; ++i)
					for (int j = 0; j < this->_cols; ++j)
						if (this->_m[i][j] != second[i][j])
							return false;
				return true;
			}

			bool	operator!=(matrix const &second) const { return !(*this == second); }

			template <int C, int R>
			matrix<T, Rows, C> operator*(const matrix<T, R, C> &other) const
			{
				static_assert(Cols == R, "Unable to multiply these matrices");
				matrix<T, Rows, C>	result;

				for (int i = 0; i < Rows; ++i)
					for (int j = 0; j < C; ++j)
						for (int k = 0; k < R; ++k)
							result[i][j] = std::fma(this->_m[i][k], other[k][j], result[i][j]);

				return result;
			}

			matrix	operator+(const matrix &other) const
			{
				matrix	result;

				for (int i = 0; i < this->_rows; ++i)
					for (int j = 0; j < this->_cols; ++j)
						result[i][j] = this->_m[i][j] + other[i][j];

				return result;
			}
		
			matrix	operator-(const matrix &other) const
			{
				matrix	result;

				for (int i = 0; i < this->_rows; ++i)
					for (int j = 0; j < this->_cols; ++j)
						result[i][j] = this->_m[i][j] - other[i][j];
				return result;
			}

			matrix	&operator+=(const matrix &other)
			{
				for (int i = 0; i < this->_rows; ++i)
					for (int j = 0; j < this->_cols; ++j)
						this->_m[i][j] += other[i][j];
				return *this;
			}
		
			matrix	&operator-=(const matrix &other)
			{
				for (int i = 0; i < this->_rows; ++i)
					for (int j = 0; j < this->_cols; ++j)
						this->_m[i][j] -= other[i][j];
				return *this;
			}

			matrix<T, Cols, Rows>	transpose(void) const
			{
				matrix<T, Cols, Rows>	tr;

				for (int i = 0; i < Rows; ++i)
					for (int j = 0; j < Cols; ++j)
						tr[j][i] = this->_m[i][j];
				return tr;
			}

			template <int R = Rows, int C = Cols, typename std::enable_if<R == C, int>::type = 0>
			T	determinant(void) const
			{
				// Gaussian elimination with partial pivoting: reduce a copy to
				// upper triangular form, then multiply the diagonal. Each row swap
				// flips the sign. O(n^3) time, O(n^2) space.
				matrix	u = *this;
				T		det = T(1);

				for (int col = 0; col < Rows; ++col)
				{
					int	pivot = col;
					for (int i = col + 1; i < Rows; ++i)
						if (abs_val(u[i][col]) > abs_val(u[pivot][col]))
							pivot = i;

					if (u[pivot][col] == T{})
						return T{};

					if (pivot != col)
					{
						for (int k = col; k < Cols; ++k)
							std::swap(u[pivot][k], u[col][k]);
						det = -det;
					}

					for (int i = col + 1; i < Rows; ++i)
					{
						T	factor = u[i][col] / u[col][col];
						for (int k = col + 1; k < Cols; ++k)
							u[i][k] = std::fma(-factor, u[col][k], u[i][k]);
						u[i][col] = T{};
					}
					det *= u[col][col];
				}
				return det;
			}

			template <int R = Rows, int C = Cols, typename std::enable_if<R == C, int>::type = 0>
			matrix	inverse() const
			{
				matrix aux = *this;
				matrix inv;

				for (int i = 0; i < Rows; ++i)
					for (int j = 0; j < Cols; ++j)
						inv[i][j] = (i == j) ? T(1) : T(0);

				for (int i = 0; i < this->_cols; i++)
				{
					int pivot = i;
					for (int j = i + 1; j < this->_cols; j++)
						if (abs_val(aux._m[j][i]) > abs_val(aux._m[pivot][i]))
							pivot = j;
					if (pivot != i)
					{
						for (int k = 0; k < this->_rows; k++)
						{
							std::swap(aux[pivot][k], aux[i][k]);
							std::swap(inv[pivot][k], inv[i][k]);
						}
					}

					if (is_zero(aux[i][i]))
						throw std::runtime_error("Matrix is singular and cannot be inverted");

					T pivotValue = aux[i][i];
					for (int k = 0; k < this->_rows; k++)
					{
						aux[i][k] /= pivotValue;
						inv[i][k] /= pivotValue;
					}
					for (int j = 0; j < this->_cols; j++)
					{
						if (j != i)
						{
							T factor = aux[j][i];
							for (int k = 0; k < this->_rows; k++)
							{
								aux[j][k] = std::fma(-factor, aux[i][k], aux[j][k]);
								inv[j][k] = std::fma(-factor, inv[i][k], inv[j][k]);
							}
						}
					}
				}
				return inv;
			}

			matrix	lerp(const matrix &v, T t) const
			{
				return (v - *this) * t + *this;
			}

			template <int R = Rows, int C = Cols, typename std::enable_if<R == C, int>::type = 0>
			T	trace(void) const
			{
				T	res = T{};

				for (int i = 0; i < this->_rows; ++i)
					res += this->_m[i][i];
				return res;
			}

			matrix	row_echelon(void) const
			{
				matrix	res = *this;
				int		r = 0;

				for (int lead = 0; lead < Cols && r < Rows; ++lead)
				{
					int	pivot = r;
					for (int i = r + 1; i < Rows; ++i)
						if (abs_val(res[i][lead]) > abs_val(res[pivot][lead]))
							pivot = i;

					if (is_zero(res[pivot][lead]))
					{
						for (int i = r; i < Rows; ++i)
							res[i][lead] = T{};
						continue ;
					}

					if (pivot != r)
						for (int k = 0; k < Cols; ++k)
							std::swap(res[pivot][k], res[r][k]);

					T	d = res[r][lead];
					for (int j = 0; j < Cols; ++j)
						res[r][j] /= d;

					for (int k = 0; k < Rows; ++k)
					{
						if (k != r)
						{
							T	factor = res[k][lead];
							for (int j = 0; j < Cols; ++j)
								res[k][j] -= factor * res[r][j];
							res[k][lead] = T{};
						}
					}
					++r;
				}
				return res;
			}

			int	rank(void) const
			{
				matrix	re = this->row_echelon();

				int	res = 0;
				for (int i = 0; i < Rows; ++i)
				{
					for (int j = 0; j < Cols; ++j)
					{
						if (!is_zero(re[i][j]))
						{
							res += 1;
							break ;
						}
					}
					
				}
				return res;
			}
	};

	template <typename T, int Rows, int Cols>
	std::ostream &operator<<(std::ostream &out, const matrix<T, Rows, Cols> &m)
	{
		for (int i = 0; i < m.get_rows(); ++i)
		{
			out << "[";
			for (int j = 0; j < m.get_columns(); ++j)
				out << m[i][j] << " ";
			out << "]" << std::endl;
		}
		return out;
	}

	template<typename T>
	struct is_matrix : std::false_type {};

	template<typename T, int Rows, int Cols>
	struct is_matrix<matrix<T, Rows, Cols>> : std::true_type {};

	template<typename T, typename = std::enable_if_t<!is_matrix<T>::value>>
	T lerp(const T &u, const T &v, const T &t)
	{
		return std::fma(t, v - u, u);
	}

	template<int Rows, int Cols, int R, int C, typename T, typename = std::enable_if_t<is_matrix<matrix<T, Rows, Cols>>::value>, typename = std::enable_if_t<is_matrix<matrix<T, R, C>>::value>>
	matrix<T, Rows, C> lerp(const matrix<T, Rows, Cols> &u, const matrix<T, R, C> &v, const T &t)
	{
		return (v - u) * t + u;
	}

	//	Perspective projection, stored in column-major order (proj[col][row])
	//	because that is what the display program reads.
	inline matrix<float, 4, 4>	projection(float fov, float ratio, float near, float far)
	{
		matrix<float, 4, 4>	proj;
		const float				f = 1.0f / std::tan(fov / 2.0f);

		proj[0][0] = f / ratio;
		proj[1][1] = f;
		proj[2][2] = far / (near - far);
		proj[3][2] = far * near / (near - far);
		proj[2][3] = -1.0f;
		return proj;
	}
};
