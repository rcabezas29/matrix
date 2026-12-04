NAME = matrix

CXX = g++

CXXFLAGS = -Wall -Werror -Wextra -Wpedantic -Wshadow -std=c++17 -g3 -fsanitize=address
CXXFLAGS += -MMD -MP
CXXFLAGS += $(INC)

SRCS = main.cpp \
	tests/ex00_02.cpp \
	tests/ex03_06.cpp \
	tests/ex07_09.cpp \
	tests/ex10_13.cpp \
	tests/ex14.cpp \
	tests/regressions.cpp \
	tests/bench.cpp

OBJS = $(SRCS:.cpp=.o)
DEPS = $(SRCS:.cpp=.d)

INC = -I .

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

test: $(NAME)
	./$(NAME)

clean:
	rm -f $(OBJS) $(DEPS)

fclean:	clean
	rm -f $(NAME)

re:	fclean all

-include $(DEPS)

.PHONY: all test clean fclean re
