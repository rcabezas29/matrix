#pragma once

#include <iostream>
#include <sstream>
#include <string>
#include <stdexcept>
#include <chrono>
#include <iomanip>
#include "vector.hpp"

//
//	Minimal self-contained test helpers: no external framework.
//	Every check prints one line (a green check mark or a red cross) and
//	updates the counters that main() uses to build the summary table and
//	the exit status. Colors are turned off when stdout is not a terminal,
//	when NO_COLOR is set, or with --no-color.
//

namespace	test
{
	struct	counters
	{
		int	passed = 0;
		int	failed = 0;
	};

	struct	options
	{
		bool	color = true;
		bool	quiet = false;	//	only print the failing checks
	};

	inline counters	&stats(void)
	{
		static counters	c;
		return c;
	}

	inline options	&opts(void)
	{
		static options	o;
		return o;
	}

	//	ANSI escape sequences, or empty strings when colors are off.
	namespace	color
	{
		inline const char	*pick(const char *code) { return opts().color ? code : ""; }
		inline const char	*reset(void) { return pick("\033[0m"); }
		inline const char	*bold(void) { return pick("\033[1m"); }
		inline const char	*dim(void) { return pick("\033[2m"); }
		inline const char	*red(void) { return pick("\033[31m"); }
		inline const char	*green(void) { return pick("\033[32m"); }
		inline const char	*yellow(void) { return pick("\033[33m"); }
		inline const char	*cyan(void) { return pick("\033[36m"); }
		inline const char	*title(void) { return pick("\033[1;97;44m"); }
	};

	inline std::string	repeat(const std::string &s, int n)
	{
		std::string	out;
		for (int i = 0; i < n; ++i)
			out += s;
		return out;
	}

	//	"ex10 - Row-echelon form" is printed as a badge ("ex10") followed by
	//	the title, then a rule.
	inline void	section(const std::string &title)
	{
		std::string::size_type	dash = title.find(" - ");
		std::string				tag = dash == std::string::npos ? title : title.substr(0, dash);
		std::string				name = dash == std::string::npos ? "" : title.substr(dash + 3);

		std::cout << std::endl << color::title() << " " << tag << " " << color::reset()
				  << " " << color::bold() << name << color::reset() << std::endl
				  << color::dim() << repeat("\u2500", 60) << color::reset() << std::endl;
	}

	inline void	report(bool ok, const std::string &label, const std::string &got, const std::string &expected)
	{
		if (ok)
		{
			++stats().passed;
			if (!opts().quiet)
				std::cout << "  " << color::green() << "\u2714" << color::reset() << " " << label
						  << color::dim() << "  \u2192 " << got << color::reset() << std::endl;
		}
		else
		{
			++stats().failed;
			std::cout << "  " << color::red() << color::bold() << "\u2718 " << label << color::reset() << std::endl
					  << "      " << color::dim() << "expected:" << color::reset() << " "
					  << color::green() << expected << color::reset() << std::endl
					  << "      " << color::dim() << "got:     " << color::reset() << " "
					  << color::red() << got << color::reset() << std::endl;
		}
	}

	//	Monotonic clock in nanoseconds, for the timings.
	inline double	now_ns(void)
	{
		return static_cast<double>(std::chrono::duration_cast<std::chrono::nanoseconds>(
			std::chrono::steady_clock::now().time_since_epoch()).count());
	}

	//	"812 ns", "3.41 us", "12.7 ms", "1.20 s"
	inline std::string	duration(double ns)
	{
		std::ostringstream	out;
		const char			*unit = "ns";
		double				v = ns;

		if (ns >= 1e9)
		{
			v = ns / 1e9;
			unit = "s ";
		}
		else if (ns >= 1e6)
		{
			v = ns / 1e6;
			unit = "ms";
		}
		else if (ns >= 1e3)
		{
			v = ns / 1e3;
			unit = "us";
		}
		out << std::fixed << std::setprecision(v < 10 ? 2 : v < 100 ? 1 : 0) << v << " " << unit;
		return out.str();
	}

	//	Horizontal bar of `width` cells, `fraction` of them filled.
	inline std::string	bar(double fraction, int width)
	{
		if (fraction < 0)
			fraction = 0;
		if (fraction > 1)
			fraction = 1;
		int	full = static_cast<int>(fraction * width + 0.5);
		if (fraction > 0 && full == 0)
			full = 1;
		return repeat("\u2588", full) + std::string(color::dim()) + repeat("\u2591", width - full) + color::reset();
	}

	//	Pads a string to `width` display columns (ASCII content only).
	inline std::string	pad(const std::string &s, int width, bool right = false)
	{
		int	n = static_cast<int>(s.size());
		if (n >= width)
			return s;
		return right ? std::string(width - n, ' ') + s : s + std::string(width - n, ' ');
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
