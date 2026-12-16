
NAME = webserv

CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -Wconversion -std=c++98 -g -O0 -fsanitize=address,undefined -I include

SRC = main.cpp \
      TcpServer/ServerSocket.cpp

OBJ = $(SRC:%.cpp=build/%.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CXX) $(CXXFLAGS) $(OBJ) -o $(NAME)

build/%.o: %.cpp
	mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf build

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
