CC = cc
LIB = libft/libft.a
CFLAGS = -Wall -Werror -Wextra
SERVER = ft_server.c handle_byte.c
CLIENT = ft_client.c
SERVERNM = server
CLIENTNM = client
SERVEROB = $(SERVER:.c=.o)
CLIENTOB = $(CLIENT:.c=.o)

all: libft client server

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

libft:
	$(MAKE) -C libft

client: libft $(CLIENTOB)
	$(CC) $(CFLAGS) $(CLIENTOB) $(LIB) -o $(CLIENTNM)

server: libft $(SERVEROB)
	$(CC) $(CFLAGS) $(SERVEROB) $(LIB) -o $(SERVERNM)

clean:
	$(MAKE) -C libft clean
	rm -f $(SERVEROB) $(CLIENTOB)

fclean: clean
	$(MAKE) -C libft fclean
	rm -f $(SERVERNM) $(CLIENTNM)

re: fclean all

.PHONY: all client server clean fclean re libft