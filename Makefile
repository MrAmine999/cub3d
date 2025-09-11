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
			free_data.c \
			main.c
OBJS		= $(SRCS:.c=.o)
NAME		= cub3D
CC			= cc
RM			= rm -f
CFLAGS		= -Wall -Wextra -Werror
LIBFT_DIR	= libft
LIBFT_CFILE	= libft/ft_atoi.c libft/ft_bzero.c libft/ft_isalnum.c libft/ft_isalpha.c libft/ft_isascii.c libft/ft_isdigit.c \
			libft/ft_isprint.c  libft/ft_memchr.c libft/ft_memcmp.c libft/ft_memcpy.c libft/ft_memmove.c libft/ft_memset.c \
			libft/ft_strchr.c libft/ft_strlen.c  libft/ft_tolower.c libft/ft_toupper.c libft/ft_strlcat.c libft/ft_strlcpy.c \
			libft/ft_strncmp.c libft/ft_strnstr.c libft/ft_strrchr.c  libft/ft_calloc.c libft/ft_strdup.c libft/ft_substr.c \
			libft/ft_strjoin.c libft/ft_strtrim.c libft/ft_split.c libft/ft_itoa.c libft/ft_strmapi.c  libft/ft_striteri.c \
			libft/ft_putchar_fd.c libft/ft_putstr_fd.c libft/ft_putendl_fd.c libft/ft_putnbr_fd.c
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
$(LIBFT): $(LIBFT_CFILE) libft/libft.h
	$(MAKE) -C $(LIBFT_DIR)

$(NAME): $(LIBFT) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(LIBS) -o $(NAME)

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
