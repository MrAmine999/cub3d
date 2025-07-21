SRC := ft_malloc.c main.c \
	get_next_line-42-main/get_next_line.c get_next_line-42-main/get_next_line_utils.c \
	parsing/check_color_floor_ceiling.c parsing/check_texture_paths.c parsing/ft_memset.c parsing/ft_putendl_fd.c \
	parsing/ft_split.c parsing/parsin_cub.c parsing/utlite_fonction.c parsing/check_map.c parsing/ft_strlcpy.c

OBJS := $(SRC:.c=.o)

CC := cc
CFLAGS := -g
NAME := cub3D

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

run: all clean
	./$(NAME)

lldb: all
	lldb ./$(NAME)

git:
	git pull && git add . && git commit -m "do this shett" && git push
