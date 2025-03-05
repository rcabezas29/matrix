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

			template <int N>
			typename std::enable_if<N == 1, T>::type
			determinant_helper(const matrix<T, N, N>& mat) const
			{
				return mat[0][0];
			}

			template <int N>
			typename std::enable_if<N == 2, T>::type
			determinant_helper(const matrix<T, N, N>& mat) const
			{
				return std::fma(mat[0][0], mat[1][1], -(mat[1][0] * mat[0][1]));
			}

			template <int N>
			typename std::enable_if<(N > 2), T>::type
			determinant_helper(const matrix<T, N, N>& mat) const
			{
				T	det = T{};
				for (int col = 0; col < N; ++col)
				{
					matrix<T, N - 1, N - 1> submatrix;
					for (int subCol = 0; subCol < N - 1; ++subCol)
						for (int subRow = 0; subRow < N - 1; ++subRow)
							submatrix[subCol][subRow] = mat[subCol < col ? subCol : subCol + 1][subRow + 1];
					T	subDet = determinant_helper(submatrix);
					if (col % 2 == 0)
						det = std::fma(mat[col][0], subDet, det);
					else
						det = std::fma(-mat[col][0], subDet, det);
				}
				return det;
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
					this->_m[i / this->_rows][i % this->_rows] = m[i];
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
						ret[i][j] = std::fma(ret[i][j], b, 0);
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

			matrix	operator+=(const T &b)
			{
				for (int i = 0; i < this->_rows; ++i)
					for (int j = 0; j < this->_cols; ++j)
						this->_m[i][j] += b;
				return *this;
			}

			matrix	operator-=(const T &b)
			{
				for (int i = 0; i < this->_rows; ++i)
					for (int j = 0; j < this->_cols; ++j)
						this->_m[i][j] -= b;
				return *this;
			}

			matrix	operator*=(const T &b)
			{
				for (int i = 0; i < this->_rows; ++i)
					for (int j = 0; j < this->_cols; ++j)
						this->_m[i][j] = std::fma(this->_m[i][j], b, 0);
				return *this;
			}

			matrix	operator/=(const T &b)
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

			bool	operator!=(matrix const &second) const
			{
				for (int i = 0; i < this->_rows; ++i)
					for (int j = 0; j < this->_cols; ++j)
						if (this->_m[i][j] == second[i][j])
							return false;
				return true;
			}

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

			matrix	operator+=(const matrix &other) const
			{
				for (int i = 0; i < this->_rows; ++i)
					for (int j = 0; j < this->_cols; ++j)
						this->_m[i][j] += other[i][j];
				return *this;
			}
		
			matrix	operator-=(const matrix &other) const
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
				return this->determinant_helper(*this);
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
						if (std::abs(aux._m[j][i]) > std::abs(aux._m[pivot][i]))
							pivot = j;
					if (pivot != i)
					{
						for (int k = 0; k < this->_rows; k++)
						{
							std::swap(aux[pivot][k], aux[i][k]);
							std::swap(inv[pivot][k], inv[i][k]);
						}
					}

					if (aux[i][i] == 0)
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
				return *this + t * (v - *this);
				// return std::fma(t, v - *this, *this);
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
				matrix res = *this;
				int lead = 0;

				for (int r = 0; r < Rows; ++r)
				{
					if (lead >= Cols)
						return res;
					int i = r;
					while (res[i][lead] == 0)
					{
						if (++i == Rows)
						{
							i = r;
							if (++lead == Cols)
								return res;
						}
					}

					if (i != r)
						for (int k = 0; k < Cols; ++k)
							std::swap(res[i][k], res[r][k]);

					T d = res[r][lead];
					if (d != 0)
						for (int j = 0; j < Cols; ++j)
							res[r][j] /= d;

					for (int k = 0; k < Rows; ++k)
					{
						if (k != r)
						{
							T factor = res[k][lead];
							for (int j = 0; j < Cols; ++j)
								res[k][j] = std::fma(-factor, res[r][j], res[k][j]);
						}
					}
					lead++;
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
						if (re[i][j] >= 1e-6 || re[i][j] <= -1e-6)
						{
							res += 1;
							break ;
						}
					}
					
				}
				return res;
			}

			matrix<T, Rows, 1>	mean() const
			{
				matrix<T, Rows, 1>	res;

				for (int i = 0; i < Rows; ++i)
				{
					T	sum = T{};
					for (int j = 0; j < Cols; ++j)
						sum = std::fma(this->_m[i][j], 1, sum);
					res[i][0] = sum / Cols;
				}
				return res;
			}

			matrix<T, Rows, 1>	std_dev() const
			{
				matrix<T, Rows, 1>	res;

				for (int i = 0; i < Rows; ++i)
				{
					T	m = this->mean()[i][0];
					T	sum = T{};
					for (int j = 0; j < Cols; ++j)
						sum = std::fma(this->_m[i][j] - m, this->_m[i][j] - m, sum);
					res[i][0] = std::sqrt(sum / Cols);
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
};
