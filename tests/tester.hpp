#pragma once

#include <iostream>
#include <sstream>
#include <string>
#include <stdexcept>
#include "vector.hpp"

//
//	Minimal self-contained test helpers: no external framework.
//	Every check prints one line ([OK] or [KO]) and updates the counters
//	that main() uses to build the summary and the exit status.
//

namespace	test
{
	struct	counters
	{
		int	passed = 0;
		int	failed = 0;
	};

	inline counters	&stats(void)
	{
		static counters	c;
		return c;
	}

	inline void	section(const std::string &title)
	{
		std::cout << std::endl << "== " << title << " ==" << std::endl;
	}

	inline void	report(bool ok, const std::string &label, const std::string &got, const std::string &expected)
	{
		if (ok)
		{
			++stats().passed;
			std::cout << "  [OK] " << label << " -> " << got << std::endl;
		}
		else
		{
			++stats().failed;
			std::cout << "  [KO] " << label << std::endl
					  << "       expected: " << expected << std::endl
					  << "       got:      " << got << std::endl;
		}
	}

	template <typename T>
	T	absolute(T x) { return x < T{} ? -x : x; }

	template <typename T>
	bool	near(T a, T b, T eps) { return absolute(a - b) <= eps; }

	template <typename T>
	std::string	str(const T &x)
	{
		std::ostringstream	out;
		out << x;
		return out.str();
	}

	inline std::string	str(bool b) { return b ? "true" : "false"; }

	template <typename T, int Rows, int Cols>
	std::string	str(const ft::matrix<T, Rows, Cols> &m)
	{
		std::ostringstream	out;
		out << "[";
		for (int i = 0; i < Rows; ++i)
		{
			if (Cols > 1)
				out << (i ? ", [" : "[");
			else if (i)
				out << ", ";
			for (int j = 0; j < Cols; ++j)
				out << (j ? ", " : "") << (m[i][j] == T{} ? T{} : m[i][j]);
			if (Cols > 1)
				out << "]";
		}
		out << "]";
		return out.str();
	}

	inline void	check(const std::string &label, bool condition)
	{
		report(condition, label, str(condition), "true");
	}

	template <typename T>
	void	check_eq(const std::string &label, const T &got, const T &expected)
	{
		report(got == expected, label, str(got), str(expected));
	}

	template <typename T>
	void	check_near(const std::string &label, T got, T expected, T eps = T(1e-5))
	{
		report(near(got, expected, eps), label, str(got), str(expected));
	}

	//	Element-wise comparison with a tolerance. Vectors are column
	//	matrices, so this also works for ft::vector.
	template <typename T, int Rows, int Cols>
	void	check_matrix(const std::string &label, const ft::matrix<T, Rows, Cols> &got,
						 const ft::matrix<T, Rows, Cols> &expected, T eps = T(1e-5))
	{
		bool	ok = got.get_rows() == Rows && got.get_columns() == Cols;

		for (int i = 0; ok && i < Rows; ++i)
			for (int j = 0; ok && j < Cols; ++j)
				ok = near(got[i][j], expected[i][j], eps);
		report(ok, label, str(got), str(expected));
	}

	template <typename F>
	void	check_throws(const std::string &label, F f)
	{
		try
		{
			f();
			report(false, label, "no exception", "std::runtime_error");
		}
		catch (const std::runtime_error &e)
		{
			report(true, label, std::string("threw \"") + e.what() + "\"", "std::runtime_error");
		}
	}
};
