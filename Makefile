NAME = matrix

CXX = clang++

CXXFLAGS = -Wall -Werror -Wextra -Wpedantic -Wshadow
CXXFLAGS += $(INC)

SRCS = main.cpp

OBJS = $(SRCS:.cpp=.o)

INC = -I .

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

clean:
	rm -f $(OBJS)

fclean:	clean
	rm -f $(NAME)

re:	fclean all

.PHONY: all clean fclean re
