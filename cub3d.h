/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 11:08:47 by hdazia            #+#    #+#             */
/*   Updated: 2025/07/30 09:53:58 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
#define CUB3D_H

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
# include <limits.h>
# include <unistd.h>
# include <stdlib.h>
// error
#include <string.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1337
# endif
#define Missing 99

#define NORTH 0
#define SOUTH 1
#define WEST 2
#define EAST 3

typedef struct s_color
{
    int color_floor;
    int color_ceiling;
    int flag_floor;
    int flag_ceiling;
} t_color;

typedef struct s_data_map
{
    char **arry_map;
    int player_x;
    int player_y;
    int line_map;
    char player_direction;
} t_data_map;

typedef struct s_data
{
    char *file_cub;
    char *path_no;
    int flag_no;
    char *path_so;
    int flag_so;
    char *path_we;
    int flag_we;
    char *path_ea;
    int flag_ea;
    int fd_cub;
    t_color *color_data;
    t_data_map *map;
} t_data;

typedef struct s_gc
{
	void			*ptr;
	struct s_gc		*next;
}	t_gc;

void	ft_putendl_fd(char *s, int fd);
void	*ft_memset(void *b, int c, size_t len);

char	*get_next_line(int fd);
char	*ft_strdup(const char *s1);
char	*ft_strjoin(char *s1, char *s2);
size_t	ft_strlen(const char *str);
char	*ft_substr(const char *s, unsigned int start, size_t len);
char	*ft_stored_string(char **str, int place_nline);
char	*ft_get(char **storing, int place_nline);
int		ft_find(const char *str);
void	*check_null(char **buffer, char **storing);
int check_texture_paths(t_data *data);
int ft_parsing_cub(t_data *data);
void	*ft_alloc(size_t size);
void	ft_gc_free_all(void);
int check_color_floor_ceiling(t_data *data);
char	*ft_strchr(const char *s, int c);
int	ft_strncmp(const char *s1, const char *s2, size_t n);
int ft_isspace(int c);
char *ft_strtrim(char *s1, char *set);
int	ft_isdigit(int c);
unsigned long	ft_atoi(char *str);
char	**ft_split(char const *s, char c);
void	ft_gc_add(void *ptr);
int check_map(t_data *data);
int ftt_counter_word(char *str);
size_t	ft_strlcpy(char *dst, const char *src, size_t dstsize);

#endif