NAME = IRC

CPP = c++

CPPFLAGS = #-Wall -Wextra -Werror -std=c++98

SRC = irc.cpp Authentication.cpp client.cpp server.cpp \

OBJC = $(SRC:.cpp=.o)

all : $(NAME)

%.o : %.cpp %.hpp
	$(CPP) -c $(CPPFLAGS) $< -o $@

$(NAME) : $(OBJC)
	$(CPP) $(CPPFLAGS) $(OBJC) -o $(NAME)

clean : 
	rm -rf $(OBJC)

fclean : clean
	rm -rf $(NAME)

re : fclean all 