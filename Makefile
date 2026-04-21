NAME 	=	ircserv
CXX 		=	c++

HEADER 	=	./Myserverserver/server.hpp \
			./client/client.hpp \
			./channel/channel.hpp \
			

CXXFLAGS 	= 	 -Wall -Wextra -Werror -std=c++98 -fsanitize=address -g3

SRC 	=	./Myserver/server.cpp \
			./Myserver/Authentication.cpp \
			./Myserver/server_utils.cpp \
			./client/client.cpp \
			./channel/channel.cpp \
			./channel/utils_channel.cpp \
			./join/join.cpp \
			./mode/mode.cpp \
			./mode/topic.cpp \
			./mode/privmsg.cpp \
			./parsing/parsing.cpp \
			./invite/invite.cpp \
			./invite/utils.cpp \
			./kick/kick.cpp \
			main.cpp \

#./Myserver/Bot.cpp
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