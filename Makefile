SRCS 		= get_next_line/get_next_line.c \
			get_next_line/get_next_line_utils.c \
			shapes.c \
			rad_deg.c \
			miniparsing.c \
			key_hook.c \
			normalize_deg_rad.c \
			ray_horizontal_hit.c \
			ray_vertical_hit.c \
			raycasting.c \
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
	@echo "\n\e[33mif you run cub3d in linux with valgrind it will be laggy !!!\n\e[0m"

libmlx:
	@$(MAKE) -C $(LIBMLX)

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



#===========================================================
# SRCS 		= get_next_line/get_next_line.c \
# 			get_next_line/get_next_line_utils.c \
# 			main2.c
# OBJS		= ${SRCS:.c=.o}
# NAME		= cub3D
# CC			= cc
# RM			= rm -f
# CFLAGS		= -Wall -Wextra -Werror -fsanitize=address
# LIBFT_DIR	= libft
# LIBFT		= ${LIBFT_DIR}/libft.a

# # LIBMLX		= ./minilibx_opengl_20191021
# # INCLUDES	= -Imlx
# # LIBS		= -Lmlx -lmlx -framework OpenGL -framework AppKit

# ifeq ($(shell uname -s), Linux)
# 	LIBMLX		= ./minilibx-linux
# 	INCLUDES	= -Imlx
# 	LIBS		= -L./minilibx-linux -lmlx -lX11 -lXext -lm
# else ifeq ($(shell uname -s), Darwin)
# 	LIBMLX		= ./minilibx_opengl_20191021
# 	INCLUDES	= -Imlx
# 	LIBS		= -Lminilibx_opengl_20191021 -lmlx -framework OpenGL -framework AppKit
# else
# $(error Unsupported OS: $(shell uname -s))
# endif


# all: libmlx ${LIBFT} ${NAME}

# libmlx:
# 	@${MAKE} -C ${LIBMLX}

# ${LIBFT}: ${wildcard ${LIBFT_DIR}/*.c} libft/libft.h
# 	${MAKE} -C ${LIBFT_DIR}

# ${NAME}: ${LIBFT} ${OBJS}
# 	${CC} ${CFLAGS} ${OBJS} ${LIBFT} ${LIBS} -o ${NAME} -g -fsanitize=address

# %.o: %.c cub3d.h
# 	${CC} ${CFLAGS} ${INCLUDES} -c $< -o $@

# clean:
# 	# ${MAKE} clean -C ${LIBMLX}
# 	${MAKE} clean -C $(LIBFT_DIR)
# 	${RM} ${OBJS}

# fclean: clean
# 	${MAKE} fclean -C $(LIBFT_DIR)
# 	${RM} ${NAME}

# re: fclean all

#=====================================================
#new mlx makefile
# SRCS 		= get_next_line/get_next_line.c \
# 			get_next_line/get_next_line_utils.c \
# 			main.c
# OBJS		= ${SRCS:.c=.o}
# NAME		= cub3D
# CC			= cc
# RM			= rm -f
# CFLAGS		= -Wall -Wextra -Werror
# LIBFT_DIR	= libft
# LIBFT		= ${LIBFT_DIR}/libft.a
# LIBMLX		= ./MLX
# INCLUDES	= -I$(LIBFT_DIR) -I $(LIBMLX)/include
# LIBS		= $(LIBMLX)/build/libmlx42.a -ldl -L/mnt/homes/monabati/.brew/lib -lglfw -pthread -lm

# all: libmlx ${LIBFT} ${NAME}

# ${LIBFT}: ${wildcard ${LIBFT_DIR}/*.c} libft/libft.h
# 	make -C ${LIBFT_DIR}

# ${NAME}: ${LIBFT} ${OBJS}
# 	${CC} ${CFLAGS} ${LIBFT} ${OBJS} ${LIBS} -o ${NAME}

# libmlx:
# 	cd MLX && cmake -B build && make -C build -j4

# %.o: %.c cub3d.h
# 	${CC} ${CFLAGS} ${INCLUDES} -c $< -o $@

# clean:
# 	$(MAKE) clean -C $(LIBFT_DIR)
# 	${RM} ${OBJS}

# fclean: clean
# 	$(MAKE) fclean -C $(LIBFT_DIR)
# 	${RM} ${NAME}

# re: fclean all

#==========================================================

# SRCS 		= get_next_line/get_next_line.c \
# 			get_next_line/get_next_line_utils.c \
# 			main.c
# OBJS		= ${SRCS:.c=.o}
# NAME		= cub3D
# CC			= cc
# RM			= rm -f
# CFLAGS		= -Wall -Wextra -Werror
# LIBFT_DIR	= libft
# LIBFT		= ${LIBFT_DIR}/libft.a
# INCLUDES	= -I$(LIBFT_DIR)

# all: ${LIBFT} ${NAME}

# ${LIBFT}: ${wildcard ${LIBFT_DIR}/*.c} libft/libft.h
# 	@make -C ${LIBFT_DIR}

# ${NAME}: ${LIBFT} ${OBJS}
# 	${CC} ${CFLAGS} ${LIBFT} ${OBJS} -o ${NAME}

# %.o: %.c cub3d.h
# 	${CC} ${CFLAGS} ${INCLUDES} -c $< -o $@

# clean:
# 	${RM} ${OBJS}
# 	$(MAKE) clean -C $(LIBFT_DIR)

# fclean: clean
# 	${RM} ${NAME}
# 	$(MAKE) fclean -C $(LIBFT_DIR)

# re: fclean all

# LIBFT_SRC	= libft/ft_atoi.c libft/ft_bzero.c libft/ft_isalnum.c libft/ft_isalpha.c libft/ft_isascii.c libft/ft_isdigit.c libft/ft_isprint.c \
# 			libft/ft_memchr.c libft/ft_memcmp.c libft/ft_memcpy.c libft/ft_memmove.c libft/ft_memset.c libft/ft_strchr.c libft/ft_strlen.c \
# 			libft/ft_tolower.c libft/ft_toupper.c libft/ft_strlcat.c libft/ft_strlcpy.c libft/ft_strncmp.c libft/ft_strnstr.c libft/ft_strrchr.c \
# 			libft/ft_calloc.c libft/ft_strdup.c libft/ft_substr.c libft/ft_strjoin.c libft/ft_strtrim.c libft/ft_split.c libft/ft_itoa.c libft/ft_strmapi.c \
# 			libft/ft_striteri.c libft/ft_putchar_fd.c libft/ft_putstr_fd.c libft/ft_putendl_fd.c libft/ft_putnbr_fd.c
