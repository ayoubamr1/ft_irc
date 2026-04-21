NAME 	=	bot
CXX 		=	c++

HEADER 	=	Bot.hpp \
			

CXXFLAGS 	= 	 -Wall -Wextra -Werror -std=c++98 -fsanitize=address -g3

SRC 	=	Bot.cpp \
			main.cpp \

OBJ 	= 	${SRC:.cpp=.o}

all: ${NAME}

${NAME} : ${OBJ}
	 ${CXX} $(CXXFLAGS) ${OBJ} -o ${NAME}

%.o : %.cpp $(HEADER) 
	 ${CXX} $(CXXFLAGS)  -c $< -o $@
	
clean :
	@rm -f ${OBJ}

re: fclean all

fclean : clean
	@rm -f ${NAME}
	
.PHONY: all clean fclean re