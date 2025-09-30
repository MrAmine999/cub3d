SRCS		= mendatory/get_next_line/get_next_line.c \
			mendatory/get_next_line/get_next_line_utils.c \
			mendatory/parsing/check_color_floor_ceiling.c \
			mendatory/parsing/check_map.c \
			mendatory/parsing/check_texture_paths.c \
			mendatory/parsing/ft_malloc.c \
			mendatory/parsing/ft_memset.c \
			mendatory/parsing/ft_putendl_fd.c \
			mendatory/parsing/ft_split.c \
			mendatory/parsing/ft_strlcpy.c \
			mendatory/parsing/parsin.c \
			mendatory/parsing/parsin_cub.c \
			mendatory/parsing/utlite_fonction.c \
			mendatory/calculation_imge.c \
			mendatory/free_data.c \
			mendatory/key_action.c \
			mendatory/key_action2.c \
			mendatory/key_hook.c \
			mendatory/my_mlx_pixel_put.c \
			mendatory/normalize_deg_rad.c \
			mendatory/rad_deg.c \
			mendatory/ray_horizontal_hit.c \
			mendatory/ray_vertical_hit.c \
			mendatory/raycasting.c \
			mendatory/render_walls.c \
			mendatory/texture_cub.c \
			mendatory/main.c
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

all: libmlx $(NAME)
	@clear
	@echo "              __   _____ ____ "
	@echo "  _______  __/ /_ |__  // __ \\"
	@echo " / ___/ / / / __ \ /_ </ / / /"
	@echo "/ /__/ /_/ / /_/ /__/ / /_/ / "
	@echo "\___/\__,_/_.___/____/_____/  \n"

libmlx:
	@$(MAKE) -C $(LIBMLX)

$(LIBFT): $(LIBFT_CFILE) libft/libft.h
	$(MAKE) -C $(LIBFT_DIR)

$(NAME): $(LIBFT) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(LIBS) -o $(NAME)

%.o: %.c cub3d.h shapes.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	$(MAKE) clean -C $(LIBMLX)
	$(MAKE) clean -C $(LIBFT_DIR)
	$(RM) $(OBJS)

fclean: clean
	$(MAKE) fclean -C $(LIBFT_DIR)
	$(RM) $(NAME)

re: fclean all
