#include <cstdlib>
#include <cstring>
#include <unistd.h>
#include <vector>
#include "tests/tester.hpp"
#include "tests/tests.hpp"

//
//	Test suite for every exercise of the subject (ex00 to ex14), plus
//	regression cases for the bugs fixed after the subject audit, and a
//	benchmark that checks how each operation grows with the input size.
//
//	Usage:
//		./matrix                 run every suite, then the benchmark
//		./matrix ex04 ex12       run only the listed suites
//		./matrix regressions     run only the regression cases
//		./matrix bench           run only the benchmark
//
//	Options:
//		-q, --quiet              print only the failing checks
//		--no-bench               skip the benchmark
//		--no-color               plain output (also when NO_COLOR is set
//		                         or stdout is not a terminal)
//		-h, --help               show this help
//
//	The exit status is 0 when every check passes, 1 otherwise, and 2 on a
//	usage error. Benchmark warnings never change the exit status.
//

struct	suite
{
	const char	*name;
	const char	*title;
	void		(*run)(void);
};

struct	result
{
	const suite	*s;
	int			passed;
	int			failed;
	double		ns;
};

static const suite	g_suites[] = {
	{"ex00", "Add, subtract and scale", test_ex00},
	{"ex01", "Linear combination", test_ex01},
	{"ex02", "Linear interpolation", test_ex02},
	{"ex03", "Dot product", test_ex03},
	{"ex04", "Norm", test_ex04},
	{"ex05", "Cosine", test_ex05},
	{"ex06", "Cross product", test_ex06},
	{"ex07", "Matrix multiplication", test_ex07},
	{"ex08", "Trace", test_ex08},
	{"ex09", "Transpose", test_ex09},
	{"ex10", "Row-echelon form", test_ex10},
	{"ex11", "Determinant", test_ex11},
	{"ex12", "Inverse", test_ex12},
	{"ex13", "Rank", test_ex13},
	{"ex14", "Projection matrix", test_ex14},
	{"regressions", "Fixed bugs", test_regressions},
};

static const int	g_count = sizeof(g_suites) / sizeof(g_suites[0]);

static void	usage(std::ostream &out)
{
	out << "Usage: ./matrix [-q|--quiet] [--no-bench] [--no-color] [suite ...]" << std::endl
		<< "Suites:";
	for (int i = 0; i < g_count; ++i)
		out << " " << g_suites[i].name;
	out << " bench" << std::endl;
}

static bool	selected(const char *name, const std::vector<const char *> &names)
{
	if (names.empty())
		return true;
	for (size_t i = 0; i < names.size(); ++i)
		if (std::strcmp(names[i], name) == 0)
			return true;
	return false;
}

static result	run_suite(const suite &s)
{
	using namespace test;

	const counters	before = stats();
	double			start = now_ns();

	try
	{
		s.run();
	}
	catch (const std::exception &e)
	{
		report(false, std::string("unexpected exception in ") + s.name, e.what(), "no exception");
	}

	result	r = {&s, stats().passed - before.passed, stats().failed - before.failed, now_ns() - start};
	int		total = r.passed + r.failed;

	std::cout << "  " << color::dim() << repeat("─", 3) << color::reset() << " "
			  << (r.failed ? color::red() : color::green()) << color::bold()
			  << r.passed << "/" << total << " passed" << color::reset()
			  << color::dim() << " in " << duration(r.ns) << color::reset() << std::endl;
	return r;
}

static void	summary(const std::vector<result> &results, double total_ns)
{
	using namespace test;

	int		passed = 0;
	int		failed = 0;
	double	slowest = 0;

	for (size_t i = 0; i < results.size(); ++i)
	{
		passed += results[i].passed;
		failed += results[i].failed;
		if (results[i].ns > slowest)
			slowest = results[i].ns;
	}

	section("summary - Results by exercise");
	std::cout << "  " << color::bold() << pad("suite", 14) << pad("", 26) << pad("checks", 9, true)
			  << "    " << pad("time", 9, true) << color::reset() << std::endl;

	for (size_t i = 0; i < results.size(); ++i)
	{
		const result	&r = results[i];
		std::string		checks = std::to_string(r.passed) + "/" + std::to_string(r.passed + r.failed);

		std::cout << "  " << (r.failed ? color::red() : color::green())
				  << (r.failed ? "✘ " : "✔ ") << color::reset()
				  << pad(r.s->name, 12) << color::dim() << pad(r.s->title, 26) << color::reset()
				  << (r.failed ? color::red() : "") << pad(checks, 9, true) << color::reset()
				  << "    " << pad(duration(r.ns), 9, true) << "  "
				  << color::cyan() << bar(slowest > 0 ? r.ns / slowest : 0, 20) << color::reset() << std::endl;
	}

	int		total = passed + failed;
	double	rate = total ? static_cast<double>(passed) / total : 1;
	int		width = 50;
	int		green = static_cast<int>(rate * width);
	if (failed && green == width)
		green = width - 1;

	std::cout << std::endl << "  " << color::green() << repeat("█", green) << color::reset()
			  << color::red() << repeat("█", width - green) << color::reset()
			  << "  " << color::bold() << static_cast<int>(rate * 100) << "%" << color::reset() << std::endl
			  << "  " << color::green() << passed << " passed" << color::reset() << ", "
			  << (failed ? color::red() : "") << failed << " failed" << color::reset()
			  << ", " << total << " checks in " << duration(total_ns) << std::endl;

	if (failed)
	{
		std::cout << "  " << color::red() << color::bold() << "✘ Failing suites:" << color::reset();
		for (size_t i = 0; i < results.size(); ++i)
			if (results[i].failed)
				std::cout << " " << results[i].s->name;
		std::cout << std::endl;
	}
	else
		std::cout << "  " << color::green() << color::bold() << "✔ All checks passed" << color::reset() << std::endl;
}

int	main(int argc, char **argv)
{
	std::vector<const char *>	names;
	bool						bench = true;
	bool						color = isatty(STDOUT_FILENO) && std::getenv("NO_COLOR") == NULL;

	for (int i = 1; i < argc; ++i)
	{
		const char	*arg = argv[i];

		if (!std::strcmp(arg, "-q") || !std::strcmp(arg, "--quiet"))
			test::opts().quiet = true;
		else if (!std::strcmp(arg, "--no-color"))
			color = false;
		else if (!std::strcmp(arg, "--no-bench"))
			bench = false;
		else if (!std::strcmp(arg, "-h") || !std::strcmp(arg, "--help"))
		{
			usage(std::cout);
			return 0;
		}
		else
		{
			bool	known = !std::strcmp(arg, "bench");
			for (int j = 0; j < g_count; ++j)
				known = known || !std::strcmp(arg, g_suites[j].name);
			if (!known)
			{
				std::cerr << "Unknown suite: " << arg << std::endl;
				usage(std::cerr);
				return 2;
			}
			names.push_back(arg);
		}
	}
	test::opts().color = color;

	std::vector<result>	results;
	double				start = test::now_ns();

	for (int i = 0; i < g_count; ++i)
		if (selected(g_suites[i].name, names))
			results.push_back(run_suite(g_suites[i]));
	double	tests_ns = test::now_ns() - start;

	if (bench && selected("bench", names))
		test_bench();
	if (!results.empty())
		summary(results, tests_ns);

	if (bench && selected("bench", names) && bench_warnings())
		std::cout << "  " << test::color::yellow() << "⚠ " << bench_warnings()
				  << " operation(s) grow faster than the subject allows (see the benchmark)"
				  << test::color::reset() << std::endl;

	return test::stats().failed == 0 ? 0 : 1;
}
