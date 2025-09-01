/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/30 10:24:50 by monabati          #+#    #+#             */
/*   Updated: 2025/09/01 18:33:05 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <unistd.h>
# include <stdio.h>
# include <fcntl.h>
# include "libft/libft.h"
# include "minilibx-linux/mlx.h"
# include "shapes.h"
# include <math.h>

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
#define IS_LINUX 0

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
#define IS_LINUX 1

#endif

#define SCR_WIDTH  1920
#define SCR_HEIGHT 1080
#define MVT_SPD 10
#define FOV 60
#define ROT_ANG 1

//to delete later
#define TILE_SIZE 64

#ifndef M_PI
#define M_PI 3.14159265358979323846264338327950288
#endif

// #define ROTATION_ANG (M_PI / 2)

typedef struct s_player
{
    int x;
    int y;
    double rotation;
}   t_player;

typedef struct	s_img
{
	void	*img;
	char	*addr;
	int		bits_per_pixel;
	int		line_length;
	int		endian;
}				t_img;

typedef struct s_mlx
{
    void *mlx;
    void *win;
    char **map;
    int map_x_max;
    int map_y_max;
    
    t_img *img;

	t_player *player;
} t_mlx;

typedef struct s_ray_cast
{
	int	x_hor; // x coordinate for horizontal ray
	int	y_hor; // y coordinate for horizontal ray

	int	x_ver; // x coordinate for vertical ray
	int	y_ver; // y coordinate for vertical ray

	double	hor_dx; // horizontal distance along x-axis
	double	hor_dy; // horizontal distance along y-axis
	double	hor_dr; // total horizontal ray distance

	double	ver_dx; // vertical distance along x-axis
	double	ver_dy; // vertical distance along y-axis
	double	ver_dr; // total vertical ray distance

	int hor_ray; // hor_dr to int type
	int ver_ray; // ver_dr to int type

}	t_ray_cast;

char	**map_parsing(char *map_name);
t_mlx	*mini_parsing(char *av);
int		key_hook(int keycode, t_mlx *data);
void	free_data(t_mlx *mlx);

void	free_game_data(t_mlx *mlx);

char	*get_next_line(int fd);
double	deg_to_rad(double deg);
double	rad_to_deg(double rad);

double normalize_deg(double angle);
double normalize_rad(double angle);

void	my_mlx_pixel_put(t_img *img, int x, int y, int color);
void	draw_line(t_img *img, t_line line, int color);
void	draw_circle(t_img *img, t_circle circle, int color);
void	draw_rectangle(t_img *img, t_rectangle rectangle, int color);
void	draw_square(t_img *img, t_square square, int color);
void	draw_empty_square(t_img *img, t_square square, int color);

// void find_horizontal_hit(t_mlx *mlx, int *x, int *y);
void find_horizontal_hit(t_mlx *mlx, double angle, int *x, int *y);
void	find_vertical_hit(t_mlx *mlx, double angle, int *x, int *y);
// int check_wall_hit(t_mlx *mlx, double x, double y);
void ray_casting(t_mlx *mlx, double angle, int *x, int *y);

// void	draw_line(t_data *data, t_line line, int color);
// void	draw_circle(t_data *data, t_circle circle, int color);
// void	draw_rectangle(t_data *data, t_rectangle rectangle, int color);
// void	draw_square(t_data *data, t_square square, int color);

#endif