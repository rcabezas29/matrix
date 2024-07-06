NAME = matrix

CXX = g++

CXXFLAGS = -Wall -Werror -Wextra -Wpedantic -Wshadow -g3 -fsanitize=address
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
