#include <cstring>
#include "tests/tester.hpp"
#include "tests/tests.hpp"

//
//	Test suite for every exercise of the subject (ex00 to ex13), plus
//	regression cases for the bugs fixed after the subject audit.
//
//	Usage:
//		./matrix               run everything
//		./matrix ex04 ex12     run only the listed exercises
//		./matrix regressions   run only the regression cases
//
//	The exit status is 0 when every check passes and 1 otherwise.
//

struct	suite
{
	const char	*name;
	void		(*run)(void);
};

static const suite	g_suites[] = {
	{"ex00", test_ex00},
	{"ex01", test_ex01},
	{"ex02", test_ex02},
	{"ex03", test_ex03},
	{"ex04", test_ex04},
	{"ex05", test_ex05},
	{"ex06", test_ex06},
	{"ex07", test_ex07},
	{"ex08", test_ex08},
	{"ex09", test_ex09},
	{"ex10", test_ex10},
	{"ex11", test_ex11},
	{"ex12", test_ex12},
	{"ex13", test_ex13},
	{"regressions", test_regressions},
};

static const int	g_count = sizeof(g_suites) / sizeof(g_suites[0]);

static bool	selected(const char *name, int argc, char **argv)
{
	if (argc < 2)
		return true;
	for (int i = 1; i < argc; ++i)
		if (std::strcmp(argv[i], name) == 0)
			return true;
	return false;
}

int	main(int argc, char **argv)
{
	for (int i = 1; i < argc; ++i)
	{
		bool	known = false;
		for (int j = 0; j < g_count; ++j)
			known = known || std::strcmp(argv[i], g_suites[j].name) == 0;
		if (!known)
		{
			std::cerr << "Unknown suite: " << argv[i] << std::endl << "Available:";
			for (int j = 0; j < g_count; ++j)
				std::cerr << " " << g_suites[j].name;
			std::cerr << std::endl;
			return 2;
		}
	}

	for (int i = 0; i < g_count; ++i)
		if (selected(g_suites[i].name, argc, argv))
			g_suites[i].run();

	const test::counters	&s = test::stats();
	std::cout << std::endl << "== Summary ==" << std::endl
			  << "  " << s.passed << " passed, " << s.failed << " failed" << std::endl;
	return s.failed == 0 ? 0 : 1;
}
