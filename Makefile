SRCS 		= get_next_line/get_next_line.c \
			get_next_line/get_next_line_utils.c \
			shapes.c \
			rad_deg.c \
			miniparsing.c \
			key_hook.c \
			key_action.c \
			normalize_deg_rad.c \
			ray_horizontal_hit.c \
			ray_vertical_hit.c \
			raycasting.c \
			render_walls.c \
			main.c
OBJS		= $(SRCS:.c=.o)
NAME		= cub3D
CC			= cc
RM			= rm -f
CFLAGS		= -Wall -Wextra -Werror #-fsanitize=address
LIBFT_DIR	= libft
LIBFT		= $(LIBFT_DIR)/libft.a

ifeq ($(shell uname -s), Linux)
	LIBMLX		= ./minilibx-linux
	INCLUDES	= -Imlx
	LIBS		= -L./minilibx-linux -lmlx -lX11 -lXext -lm
else ifeq ($(shell uname -s), Darwin)
	LIBMLX		= ./minilibx_opengl_20191021
	INCLUDES	= -Imlx
	LIBS		= -Lminilibx_opengl_20191021 -lmlx -framework OpenGL -framework AppKit
else
$(error Unsupported OS: $(shell uname -s))
endif


all: libmlx $(LIBFT) $(NAME)
	@echo "\n\e[33mps: if you run cub3d in linux with valgrind it will be laggy !!!\n\e[0m"

libmlx:
	@$(MAKE) -C $(LIBMLX)

#to remove wildcard !!!
$(LIBFT): $(wildcard $(LIBFT_DIR)/*.c) libft/libft.h
	$(MAKE) -C $(LIBFT_DIR)

$(NAME): $(LIBFT) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(LIBS) -o $(NAME) #-g -fsanitize=address

%.o: %.c cub3d.h shapes.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	# $(MAKE) clean -C $(LIBMLX)
	$(MAKE) clean -C $(LIBFT_DIR)
	$(RM) $(OBJS)

fclean: clean
	$(MAKE) fclean -C $(LIBFT_DIR)
	$(RM) $(NAME)

re: fclean all
