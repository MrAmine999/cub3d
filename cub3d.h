/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/30 10:24:50 by monabati          #+#    #+#             */
/*   Updated: 2025/08/13 09:54:52 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <unistd.h>
# include <stdio.h>
# include <fcntl.h>
# include "libft/libft.h"
# include "minilibx-linux/mlx.h"
#include <math.h>

#ifdef __APPLE__
#define W_KEY 13
#define S_KEY 1
#define A_KEY 0
#define D_KEY 2
#define ESC_KEY 53
#define UP_ARROW 126
#define DOWN_ARROW 125
#define LEFT_ARROW 123
#define RIGHT_ARROW 124

#elif __linux__
#define W_KEY 119
#define S_KEY 115
#define A_KEY 97
#define D_KEY 100
#define ESC_KEY 65307
#define UP_ARROW 65362
#define DOWN_ARROW 65364
#define LEFT_ARROW 65361
#define RIGHT_ARROW 65363
#endif

#define SCR_WIDTH  1280
#define SCR_HEIGHT 720
#define MVT_SPD 10


#ifndef M_PI
#define M_PI 3.14159265358979323846264338327950288
#endif

#define ROTATION_ANG (M_PI / 2)

typedef struct s_data
{
    void *mlx;
    void *win;
    char **map;
} t_data;

typedef struct s_player
{
    int x;
    int y;
    
    
}   t_player;

/*
this struct is used by draw_line(t_data *data, t_line line, int color),
ofc because of norminette!

 - x_start   : X-coordinate of the line's start point
 - y_start   : Y-coordinate of the line's start point
 - x_finish  : X-coordinate of the line's end point
 - y_finish  : Y-coordinate of the line's end point

the other variable is used in function (norminette ofc!).
*/
typedef struct s_line
{
	int		x_start;
	int		y_start;
	int		x_finish;
	int		y_finish;
	float	distance_x;
	float	distance_y;
}	t_line;

/*
this struct is used by draw_circle(t_data *data, t_circle circle, int color),
ofc because of norminette!

 - x		: X-coordinate of the circle's center on the screen
 - y		: Y-coordinate of the circle's center on the screen
 - radius	: Radius (length) of the circle
*/
typedef struct s_circle
{
	int	x;
	int	y;
	int	radius;
}	t_circle;

char	*get_next_line(int fd);
void	draw_line(t_data *data, t_line line, int color);
void	draw_circle(t_data *data, t_circle circle, int color);


#endif