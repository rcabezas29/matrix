#pragma once

#include <iostream>
#include <stdexcept>
#include <utility>
#include <cmath>
#include <cassert>

namespace	ft
{
	template <typename T, int Cols, int Rows>
	class matrix
	{
		protected:
			T	_m[Cols][Rows];
			int	_cols = Cols;
			int	_rows = Rows;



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
					this->_m[i / this->_rows][i % this->_rows] = 0;
			}

			matrix(std::initializer_list<std::initializer_list<T>>	init)
			{
				const std::initializer_list<T>	*colIt = init.begin();

				for (int i = 0; i < Cols; ++i, ++colIt)
				{
					const T	*rowIt = colIt->begin();

					for (int j = 0; j < Rows; ++j, ++rowIt)
						this->_m[i][j] = *rowIt;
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
				for (int i = 0; i < this->_cols; ++i)
					for (int j = 0; j < this->_rows; ++j)
						this->_m[i][j] = copy[i][j];
			}

			matrix	&operator=(const matrix &other)
			{
				this->_cols = other.get_columns();
				this->_rows = other.get_rows();
				for (int i = 0; i < this->_cols; ++i)
					for (int j = 0; j < this->_rows; ++j)
						this->_m[i][j] = other[i][j];
				return *this;
			}

			virtual ~matrix(void) {}

			const T	(&get_values() const) [Cols][Rows] { return _m; }
			int	get_rows(void) const { return this->_rows; }
			int	get_columns(void) const { return this->_cols; }

			std::pair<int, int>	size(void) const { return std::make_pair(this->_cols, this->_rows); }

			bool	is_square(void) const { return this->_cols == this->_rows; }

			matrix	operator+(const T &b) const
			{
				matrix	ret = *this;

				for (int i = 0; i < this->_cols; ++i)
					for (int j = 0; j < this->_rows; ++j)
						ret[i][j] += b;
				return ret;
			}

			matrix	operator-(const T &b) const
			{
				matrix	ret = *this;

				for (int i = 0; i < this->_cols; ++i)
					for (int j = 0; j < this->_rows; ++j)
						ret[i][j] -= b;
				return ret;
			}

			matrix	operator*(const T &b) const
			{
				matrix	ret = *this;

				for (int i = 0; i < this->_cols; ++i)
					for (int j = 0; j < this->_rows; ++j)
						ret[i][j] = std::fma(ret[i][j], b, ret[i][j]);
				return ret;
			}

			matrix	operator/(const T &b) const
			{
				matrix	ret = *this;

				for (int i = 0; i < this->_cols; ++i)
					for (int j = 0; j < this->_rows; ++j)
						ret[i][j] /= b;
				return ret;
			}

			matrix	operator+=(const T &b)
			{
				for (int i = 0; i < this->_cols; ++i)
					for (int j = 0; j < this->_rows; ++j)
						this->_m[i][j] += b;
				return *this;
			}

			matrix	operator-=(const T &b)
			{
				for (int i = 0; i < this->_cols; ++i)
					for (int j = 0; j < this->_rows; ++j)
						this->_m[i][j] -= b;
				return *this;
			}

			matrix	operator*=(const T &b)
			{
				for (int i = 0; i < this->_cols; ++i)
					for (int j = 0; j < this->_rows; ++j)
						this->_m[i][j] = std::fma(this->_m[i][j], b, this->_m[i][j]);
				return *this;
			}

			matrix	operator/=(const T &b)
			{
				for (int i = 0; i < this->_cols; ++i)
					for (int j = 0; j < this->_rows; ++j)
						this->_m[i][j] /= b;
				return *this;
			}

			T	*operator[](int const &n) { return this->_m[n]; }
			const T	*operator[](int const &n) const { return this->_m[n]; }

			bool	operator==(matrix const &second) const
			{
				for (int i = 0; i < this->_cols; ++i)
					for (int j = 0; j < this->_rows; ++j)
						if (this->_m[i][j] != second[i][j])
							return false;
				return true;
			}

			bool	operator!=(matrix const &second) const
			{
				for (int i = 0; i < this->_cols; ++i)
					for (int j = 0; j < this->_rows; ++j)
						if (this->_m[i][j] == second[i][j])
							return false;
				return true;
			}

			template <int C, int R>
			matrix<T, Cols, R>	operator*(const matrix<T, C, R> &other) const
			{
				static_assert(Rows == C, "Unable to multiply this matrices");
				matrix<T, Cols, R> result;

				for (int i = 0; i < Cols; ++i)
					for (int j = 0; j < R; ++j)
						for (int k = 0; k < C; ++k)
							result[i][j] = std::fma(this->_m[i][k], other[k][j], result[i][j]);
				return result;
			}

			matrix	operator+(const matrix &other) const
			{
				matrix	result;

				for (int i = 0; i < this->_cols; ++i)
					for (int j = 0; j < this->_rows; ++j)
						result[i][j] = this->_m[i][j] + other[i][j];
				return result;
			}
		
			matrix	operator-(const matrix &other) const
			{
				matrix	result;

				for (int i = 0; i < this->_cols; ++i)
					for (int j = 0; j < this->_rows; ++j)
						result[i][j] = this->_m[i][j] - other[i][j];
				return result;
			}

			matrix	operator+=(const matrix &other) const
			{
				for (int i = 0; i < this->_cols; ++i)
					for (int j = 0; j < this->_rows; ++j)
						this->_m[i][j] += other[i][j];
				return *this;
			}
		
			matrix	operator-=(const matrix &other) const
			{
				for (int i = 0; i < this->_cols; ++i)
					for (int j = 0; j < this->_rows; ++j)
						this->_m[i][j] -= other[i][j];
				return *this;
			}

			matrix<T, Rows, Cols>	transpose(void) const
			{
				matrix<T, Rows, Cols>	tr;

				for (int i = 0; i < Cols; ++i)
					for (int j = 0; j < Rows; ++j)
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

				for (int i = 0; i < Cols; ++i)
					for (int j = 0; j < Rows; ++j)
						inv[i][j] = (i == j) ? T(1) : T(0);

				for (int i = 0; i < this->_rows; i++)
				{
					int pivot = i;
					for (int j = i + 1; j < this->_rows; j++)
						if (std::abs(aux._m[j][i]) > std::abs(aux._m[pivot][i]))
							pivot = j;
					if (pivot != i)
					{
						for (int k = 0; k < this->_cols; k++)
						{
							std::swap(aux[pivot][k], aux[i][k]);
							std::swap(inv[pivot][k], inv[i][k]);
						}
					}

					if (aux[i][i] == 0)
						throw std::runtime_error("Matrix is singular and cannot be inverted");

					T pivotValue = aux[i][i];
					for (int k = 0; k < this->_cols; k++)
					{
						aux[i][k] /= pivotValue;
						inv[i][k] /= pivotValue;
					}
					for (int j = 0; j < this->_rows; j++)
					{
						if (j != i)
						{
							T factor = aux[j][i];
							for (int k = 0; k < this->_cols; k++)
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
						i++;
						if (i == Rows)
						{
							i = r;
							lead++;
							if (lead == Cols)
								return res;
						}
					}
					if (i != r)
						for (int k = 0; k < Cols; ++k)
							std::swap(res[i][k], res[r][k]);
					T d = res[r][lead];
					for (int j = 0; j < Cols; ++j)
						res[r][j] /= d;
					for (i = 0; i < Rows; ++i)
					{
						if (i != r)
						{
							T factor = res[i][lead];
							for (int j = 0; j < Cols; ++j)
								res[i][j] = std::fma(-factor, res[r][j], res[i][j]);
						}
					}
					++lead;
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
						if (re[j][i] >= 1e-6 || re[j][i] <= -1e-6)
						{
							res += 1;
							break ;
						}
					}
					
				}
				return res;
			}
	};

	template <typename T, int Cols, int Rows>
	std::ostream &operator<<(std::ostream &out, const matrix<T, Cols, Rows> &m)
	{
		for (int i = 0; i < m.get_columns(); ++i)
		{
			out << "[";
			for (int j = 0; j < m.get_rows(); ++j)
				out << m[i][j] << " ";
			out << "]" << std::endl; 
		}
		return out;
	}

	template<typename T>
	T	lerp(const T &u, const T &v, const T &t)
	{
		return std::fma(t, v - u, u);
	}

	template<int U, int V, int W, typename T>
	matrix<T, U, W>	lerp(const matrix<T, U, V> &u, const matrix<T, V, W> &v, const double &t)
	{
		return (v - u) * t + u;
	}

	template<int U, int V, typename T>
	matrix<T, U, V>	lerp(const matrix<T, U, V> &u, const matrix<T, U, V> &v, const T &t)
	{
		return (v - u) * t + u;
	}
};
