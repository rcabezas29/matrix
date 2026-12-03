#include <cmath>
#include <type_traits>
#include <utility>
#include <vector>
#include "tester.hpp"
#include "tests.hpp"

//
//	Complexity benchmark.
//
//	Every operation is timed on inputs of doubling size. The growth
//	exponent k is the slope of log(time) against log(n), fitted by least
//	squares, so a time that grows like n^k shows up as "n^k". It is then
//	compared with the subject's limit for that exercise.
//
//	Timings depend on the machine and on the build flags (the Makefile
//	builds with -O0 and AddressSanitizer), so only the growth is checked,
//	never the absolute time. A growth above the limit is reported as a
//	warning, not as a failed check, because timings are noisy.
//
//	An operation that becomes too slow (the next size is predicted to
//	take more than kBudgetNs per call) stops there and the remaining
//	sizes are shown as skipped.
//

namespace
{
	const double	kTargetNs = 2e6;	//	time each size for about 2 ms
	const double	kBudgetNs = 2.5e8;	//	never run a single call above 250 ms

	volatile float	g_sink;

	int	g_warnings = 0;

	template <int N>
	ft::matrix<float, N, N>	square(void)
	{
		ft::matrix<float, N, N>	m;

		//	Deterministic and strictly diagonally dominant, so it is never
		//	singular and inverse() never throws.
		for (int i = 0; i < N; ++i)
			for (int j = 0; j < N; ++j)
				m[i][j] = static_cast<float>((i * 7 + j * 13) % 11) - 5.f + (i == j ? 6.f * N : 0.f);
		return m;
	}

	template <int N>
	ft::vector<float, N>	column(void)
	{
		ft::vector<float, N>	v;

		for (int i = 0; i < N; ++i)
			v[i] = static_cast<float>(i % 7) - 2.5f;
		return v;
	}

	template <int N>
	float	combine(const ft::vector<float, N> &v)
	{
		return ft::linear_combination<float, N>({v, v, v}, {1.f, -2.f, 0.5f})[0];
	}

	//	Mean time of one call of f(in), in nanoseconds.
	template <typename F, typename In>
	double	time_call(F &f, const In &in)
	{
		double	start = test::now_ns();
		g_sink = f(in);
		double	once = test::now_ns() - start;

		if (once * 2 >= kTargetNs)
			return once;

		long	reps = 1;
		double	total = 0;
		while (total < kTargetNs)
		{
			reps *= 2;
			start = test::now_ns();
			for (long r = 0; r < reps; ++r)
				g_sink = f(in);
			total = test::now_ns() - start;
		}
		return total / static_cast<double>(reps);
	}

	template <int N, typename Make, typename F>
	void	sample(Make &make, F &f, std::vector<double> &out)
	{
		int	k = static_cast<int>(out.size());

		//	-1 marks a skipped size.
		if (k > 0 && out[k - 1] < 0)
		{
			out.push_back(-1);
			return ;
		}
		if (k >= 2 && out[k - 2] > 0)
		{
			double	predicted = out[k - 1] * (out[k - 1] / out[k - 2]);
			if (predicted > kBudgetNs)
			{
				out.push_back(-1);
				return ;
			}
		}
		if (k >= 1 && out[k - 1] * 8 > kBudgetNs)
		{
			out.push_back(-1);
			return ;
		}

		auto	in = make(std::integral_constant<int, N>{});
		out.push_back(time_call(f, in));
	}

	template <int... Ns, typename Make, typename F>
	std::vector<double>	sweep(Make make, F f)
	{
		std::vector<double>	out;

		(sample<Ns>(make, f, out), ...);
		return out;
	}

	//	Least-squares slope of log(t) over log(n). The smallest size is left
	//	out when there are enough points, because the fixed cost of a call
	//	dominates there.
	double	growth(const std::vector<int> &sizes, const std::vector<double> &ns, int &points)
	{
		std::vector<double>	x;
		std::vector<double>	y;

		for (size_t i = 0; i < ns.size(); ++i)
			if (ns[i] > 0)
			{
				x.push_back(std::log(static_cast<double>(sizes[i])));
				y.push_back(std::log(ns[i]));
			}
		if (x.size() >= 3)
		{
			x.erase(x.begin());
			y.erase(y.begin());
		}
		points = static_cast<int>(x.size());
		if (points < 2)
			return 0;

		double	mx = 0;
		double	my = 0;
		for (int i = 0; i < points; ++i)
		{
			mx += x[i];
			my += y[i];
		}
		mx /= points;
		my /= points;

		double	num = 0;
		double	den = 0;
		for (int i = 0; i < points; ++i)
		{
			num += (x[i] - mx) * (y[i] - my);
			den += (x[i] - mx) * (x[i] - mx);
		}
		return num / den;
	}

	const int	kNameWidth = 26;
	const int	kLimitWidth = 7;
	const int	kCellWidth = 10;

	void	header(const char *what, const std::vector<int> &sizes)
	{
		std::cout << std::endl << "  " << test::color::bold() << test::pad(what, kNameWidth)
				  << test::pad("limit", kLimitWidth);
		for (size_t i = 0; i < sizes.size(); ++i)
			std::cout << test::pad("n=" + std::to_string(sizes[i]), kCellWidth, true);
		std::cout << "   growth" << test::color::reset() << std::endl;
	}

	const char	*power(int k)
	{
		static const char	*names[] = {"O(1)", "O(n)", "O(n²)", "O(n³)"};
		return names[k];
	}

	void	row(const std::string &name, int limit, const std::vector<int> &sizes, const std::vector<double> &ns)
	{
		std::cout << "  " << test::pad(name, kNameWidth) << test::color::cyan()
				  << test::pad(power(limit), kLimitWidth + (limit >= 2 ? 1 : 0)) << test::color::reset();

		bool	skipped = false;
		for (size_t i = 0; i < ns.size(); ++i)
		{
			if (ns[i] < 0)
			{
				skipped = true;
				std::cout << test::color::dim() << test::pad("skipped", kCellWidth, true) << test::color::reset();
			}
			else
				std::cout << test::pad(test::duration(ns[i]), kCellWidth, true);
		}

		int		points = 0;
		double	k = growth(sizes, ns, points);
		std::ostringstream	g;
		g << "n^" << std::fixed << std::setprecision(1) << (k < 0 ? 0.0 : k);

		//	Half a power of slack absorbs the noise of the timings.
		bool	ok = points >= 2 && k <= limit + 0.5;
		std::cout << "   " << (ok ? test::color::green() : test::color::yellow()) << test::pad(g.str(), 7)
				  << (ok ? " ✔" : " ⚠ above the limit") << test::color::reset();
		if (skipped)
			std::cout << test::color::dim() << " (too slow, larger sizes skipped)" << test::color::reset();
		std::cout << std::endl;
		if (!ok)
			++g_warnings;
	}
};

int	bench_warnings(void)
{
	return g_warnings;
}

void	test_bench(void)
{
	test::section("bench - Complexity of each operation (time per call)");

	//	Vector operations, n = number of coordinates.
	const std::vector<int>	vs = {256, 512, 1024, 2048, 4096};
	auto					vec = [](auto n) { return column<decltype(n)::value>(); };

	header("vectors (n coordinates)", vs);
	row("ex00 u + v", 1, vs, sweep<256, 512, 1024, 2048, 4096>(vec,
		[](const auto &v) { return (v + v)[0][0]; }));
	row("ex00 u * a", 1, vs, sweep<256, 512, 1024, 2048, 4096>(vec,
		[](const auto &v) { return (v * 2.f)[0][0]; }));
	row("ex01 linear_combination", 1, vs, sweep<256, 512, 1024, 2048, 4096>(vec,
		[](const auto &v) { return combine(v); }));
	row("ex02 lerp", 1, vs, sweep<256, 512, 1024, 2048, 4096>(vec,
		[](const auto &v) { return ft::lerp(v, v, 0.3f)[0][0]; }));
	row("ex03 dot_product", 1, vs, sweep<256, 512, 1024, 2048, 4096>(vec,
		[](const auto &v) { return v.dot_product(v); }));
	row("ex04 norm", 1, vs, sweep<256, 512, 1024, 2048, 4096>(vec,
		[](const auto &v) { return v.norm_1() + v.norm() + v.norm_inf(); }));
	row("ex05 angle_cos", 1, vs, sweep<256, 512, 1024, 2048, 4096>(vec,
		[](const auto &v) { return ft::angle_cos(v, v); }));

	//	Matrix operations, n = rows = columns.
	const std::vector<int>	ms = {4, 8, 16, 32, 64};
	auto					mat = [](auto n) { return square<decltype(n)::value>(); };
	auto					mat_vec = [](auto n) {
		return std::make_pair(square<decltype(n)::value>(), column<decltype(n)::value>());
	};

	header("matrices (n x n)", ms);
	row("ex07 A * u", 2, ms, sweep<4, 8, 16, 32, 64>(mat_vec,
		[](const auto &p) { return (p.first * p.second)[0][0]; }));
	row("ex07 A * B", 3, ms, sweep<4, 8, 16, 32, 64>(mat,
		[](const auto &m) { return (m * m)[0][0]; }));
	row("ex08 trace", 1, ms, sweep<4, 8, 16, 32, 64>(mat,
		[](const auto &m) { return m.trace(); }));
	row("ex09 transpose", 2, ms, sweep<4, 8, 16, 32, 64>(mat,
		[](const auto &m) { return m.transpose()[0][1]; }));
	row("ex10 row_echelon", 3, ms, sweep<4, 8, 16, 32, 64>(mat,
		[](const auto &m) { return m.row_echelon()[0][0]; }));
	row("ex11 determinant", 3, ms, sweep<4, 8, 16, 32, 64>(mat,
		[](const auto &m) { return m.determinant(); }));
	row("ex12 inverse", 3, ms, sweep<4, 8, 16, 32, 64>(mat,
		[](const auto &m) { return m.inverse()[0][0]; }));
	row("ex13 rank", 3, ms, sweep<4, 8, 16, 32, 64>(mat,
		[](const auto &m) { return static_cast<float>(m.rank()); }));

	std::cout << std::endl << "  " << test::color::dim()
			  << "Growth is the fitted exponent k of time ~ n^k; only the growth is compared with the limit."
			  << test::color::reset() << std::endl;
}
