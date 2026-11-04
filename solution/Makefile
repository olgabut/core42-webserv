NAME = webserv

CXX = c++
DFLAGS = -g -O0 -fsanitize=address,undefined
CXXFLAGS = -Wall -Wextra -Werror -Wconversion -std=c++98 $(DFLAGS)


SRC   = main.cpp


OBJ = $(SRC:.cpp=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CXX) $(CXXFLAGS) $(OBJ) -o $(NAME)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re