##
## EPITECH PROJECT, 2026
## raytracer
## Makefile
##

NAME = raytracer

CXX = g++
CXXFLAGS = -Wall -Wextra -Werror -std=c++20

SRC = 	src/main.cpp \
		src/Math/Vector3D.cpp \
		src/Math/Point3D.cpp

OBJ = $(SRC:.cpp=.o)

all: $(NAME)

$(NAME): $(OBJ)
	@$(CXX) $(OBJ) -o $(NAME)
	@#run a make clean after to remove the .o files
	@$(MAKE) clean

%.o: %.cpp
	@$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	@rm -f $(OBJ)

fclean: clean
	@rm -f $(NAME)

re: fclean all