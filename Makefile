SRCS		= mendatory/get_next_line/get_next_line.c \
			mendatory/get_next_line/get_next_line_utils.c \
			mendatory/parsing/check_color_floor_ceiling.c \
			mendatory/parsing/check_map.c \
			mendatory/parsing/check_map1.c \
			mendatory/parsing/check_map2.c \
			mendatory/parsing/parsing_helper.c\
			mendatory/parsing/check_texture_paths.c \
			mendatory/parsing/check_texture_paths1.c\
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
			main.c

SRCS_BONUS	= bonus/calculation_imge.c \
			bonus/free_data.c \
			bonus/get_next_line/get_next_line.c \
			bonus/get_next_line/get_next_line_utils.c \
			bonus/key_action2.c \
			bonus/key_action.c \
			bonus/key_hook.c \
			bonus/minimap.c \
			bonus/my_mlx_pixel_put.c \
			bonus/normalize_deg_rad.c \
			bonus/opendoors.c \
			bonus/parsing/check_color_floor_ceiling.c \
			bonus/parsing/check_map.c \
			bonus/parsing/check_map1.c \
			bonus/parsing/check_map2.c \
			bonus/parsing/check_map3.c \
			bonus/parsing/check_texture_paths.c \
			bonus/parsing/check_texture_paths1.c \
			bonus/parsing/ft_malloc.c \
			bonus/parsing/ft_memset.c \
			bonus/parsing/ft_putendl_fd.c \
			bonus/parsing/ft_split.c \
			bonus/parsing/ft_strlcpy.c \
			bonus/parsing/parsin.c \
			bonus/parsing/parsin_cub.c \
			bonus/parsing/parsing_helper.c \
			bonus/parsing/utlite_fonction.c \
			bonus/parsing/utlite_fonction1.c\
			bonus/rad_deg.c \
			bonus/raycasting.c \
			bonus/ray_horizontal_hit.c \
			bonus/ray_vertical_hit.c \
			bonus/render_gun.c \
			bonus/render_walls.c \
			bonus/render_walls_calc.c \
			bonus/texture_cub.c \
			bonus/texture_gun.c \
			bonus/texture_gun1.c \
			main_bonus.c

OBJS		= $(SRCS:.c=.o)
OBJS_BONUS	= $(SRCS_BONUS:.c=.o)
NAME		= cub3D
BONUS		= cub3D_bonus
CC			= cc
RM			= rm -f
CFLAGS		= -Wall -Wextra -Werror -g -fsanitize=address
LIBFT_DIR	= libft
LIBFT_CFILE	= libft/ft_atoi.c libft/ft_bzero.c libft/ft_isalnum.c libft/ft_isalpha.c libft/ft_isascii.c libft/ft_isdigit.c \
			libft/ft_isprint.c  libft/ft_memchr.c libft/ft_memcmp.c libft/ft_memcpy.c libft/ft_memmove.c libft/ft_memset.c \
			libft/ft_strchr.c libft/ft_strlen.c  libft/ft_tolower.c libft/ft_toupper.c libft/ft_strlcat.c libft/ft_strlcpy.c \
			libft/ft_strncmp.c libft/ft_strnstr.c libft/ft_strrchr.c  libft/ft_calloc.c libft/ft_strdup.c libft/ft_substr.c \
			libft/ft_strjoin.c libft/ft_strtrim.c libft/ft_split.c libft/ft_itoa.c libft/ft_strmapi.c  libft/ft_striteri.c \
			libft/ft_putchar_fd.c libft/ft_putstr_fd.c libft/ft_putendl_fd.c libft/ft_putnbr_fd.c
LIBFT		= $(LIBFT_DIR)/libft.a
LIBMLX		= ./minilibx-linux
INCLUDES	= -Imlx
LIBS		= -L./minilibx-linux -lmlx -lX11 -lXext -lm

all: libmlx $(LIBFT) $(NAME)
# 	@clear
	@echo "              __   _____ ____ "
	@echo "  _______  __/ /_ |__  // __ \\"
	@echo " / ___/ / / / __ \ /_ </ / / /"
	@echo "/ /__/ /_/ / /_/ /__/ / /_/ / "
	@echo "\___/\__,_/_.___/____/_____/  \n"

bonus: libmlx $(LIBFT) $(BONUS)
# 	@clear
	@echo "              __   _____     __     __                          "
	@echo "  _______  __/ /_ |__  /____/ /    / /_  ____  ____  __  _______"
	@echo " / ___/ / / / __ \ /_ </ __  /    / __ \/ __ \/ __ \/ / / / ___/"
	@echo "/ /__/ /_/ / /_/ /__/ / /_/ /    / /_/ / /_/ / / / / /_/ (__  ) "
	@echo "\___/\__,_/_.___/____/\__,_/____/_.___/\____/_/ /_/\__,_/____/  "
	@echo "                          /_____/                               \n"

libmlx:
	@$(MAKE) -C $(LIBMLX)

$(LIBFT): $(LIBFT_CFILE) libft/libft.h
	$(MAKE) -C $(LIBFT_DIR)

$(NAME): $(LIBFT) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(LIBS) -o $(NAME)

$(BONUS): $(LIBFT) $(OBJS_BONUS)
	$(CC) $(CFLAGS) $(OBJS_BONUS) $(LIBFT) $(LIBS) -o $(BONUS)

mendatory/%.o: mendatory/%.c mendatory/cub3d.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

bonus/%.o: bonus/%.c bonus/cub3d_bonus.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	$(MAKE) clean -C $(LIBMLX)
	$(MAKE) clean -C $(LIBFT_DIR)
	$(RM) $(OBJS)
	$(RM) $(OBJS_BONUS)

fclean: clean
	$(MAKE) fclean -C $(LIBFT_DIR)
	$(RM) $(NAME)
	$(RM) $(BONUS)

re: fclean all

bre: fclean bonus
