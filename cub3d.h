/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdazia <hdazia@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/30 10:24:50 by monabati          #+#    #+#             */
/*   Updated: 2025/09/27 18:53:19 by hdazia           ###   ########.fr       */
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
# include <limits.h>

#define NUMBER_FRAMES_GUN 33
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

#define SCR_WIDTH 1920
#define SCR_HEIGHT 1080

#define HORZIONTAL 1
#define VERTICAL 2

//MVT_SPD in pixels
#define MVT_SPD 3

//FOV is in deg convert it to rad to use it
#define FOV 60

//ROT_ANG is in deg convert it to rad to use it
#define ROT_ANG 3

#define FPS 3
#define TILE_SIZE 20

#ifndef M_PI
#define M_PI 3.14159265358979323846264338327950288
#endif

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

typedef struct s_color
{
    int color_floor;
    int color_ceiling;
    int flag_floor;
    int flag_ceiling;
} t_color;

typedef struct texters_info
{
	int  weight_image;
	int  height_image;
	void *img_p;
	void *img_data;
	int  bits_per_pixel;
	int  size_line;
	int  endian;
} t_img_info;

typedef  struct texters_wall
{
	char *path_so;
	char *path_no;
	char *path_we;
	char *path_ea;

	t_img_info *info_no;
	t_img_info *info_so;
	t_img_info *info_we;
	t_img_info *info_ea;
	int wall_orientation;
	
	int frames_gun;
	int conter_fps;
	int tmp_fps;
	t_img_info **info_guns;
	
} t_wall;

typedef struct s_mlx
{
	// strat hdazia pramater
	char *file_cub;
    int flag_no;
    int flag_so;
    int flag_we;
    int flag_ea;
    int fd_cub;

	int line_map;

	//end 
		
    void *mlx;
    void *win;
    char **map;
    int map_x_max;
    int map_y_max;

	//button for player movement
	int w_press;
	int a_press;
	int s_press;
	int d_press;
	int lft_press;
	int rgt_press;
    
    t_img *img;

	t_color *color_data;
	
	t_wall *wall;
	t_player *player;
} t_mlx;

typedef struct s_ray_cast
{
	double	x_hor; // x coordinate for horizontal ray
	double	y_hor; // y coordinate for horizontal ray

	double	x_ver; // x coordinate for vertical ray
	double	y_ver; // y coordinate for vertical ray

	double	hor_dx; // horizontal distance along x-axis
	double	hor_dy; // horizontal distance along y-axis
	double	hor_dr; // total horizontal ray distance

	double	ver_dx; // vertical distance along x-axis
	double	ver_dy; // vertical distance along y-axis
	double	ver_dr; // total vertical ray distance

	double hor_ray; // hor_dr to int type
	double ver_ray; // ver_dr to int type

}	t_ray_cast;

typedef struct s_render_walls
{
	double rays_angle;//this for rays for start to end
	double rot_angl;//for rotation angle betwin rays
	double ray_x;
	double ray_y;
	double dis_proj_plan; //distance betwin the player and the projection plan
	double wall_height; //wall height in projection plan
	double ray_distance;
	double corrected_ray_dis;
	double wall_top;
	double wall_bottom;
} t_render_walls;

char	**map_parsing(char *map_name);
t_mlx	*mini_parsing(char *av);
int	key_press(int keycode, t_mlx *data);
int key_realease(int keycode, t_mlx *mlx);
void player_movement(t_mlx *mlx);

//key action
void	w_key_action(t_mlx *mlx);
void	s_key_action(t_mlx *mlx);
void	a_key_action(t_mlx *mlx);
void	d_key_action(t_mlx *mlx);

void	free_data(t_mlx *mlx);

void	free_game_data(t_mlx *mlx);
int exit_game(t_mlx *mlx);

char	*get_next_line(int fd);
double	deg_to_rad(double deg);
double	rad_to_deg(double rad);

double	normalize_deg(double angle);
double	normalize_rad(double angle);

void	my_mlx_pixel_put(t_img *img, int x, int y, int color);

//to delete need just the line and square for minimap in bonus
void	draw_line(t_img *img, t_line line, int color);
void	draw_circle(t_img *img, t_circle circle, int color);
void	draw_rectangle(t_img *img, t_rectangle rectangle, int color);
void	draw_square(t_img *img, t_square square, int color);
void	draw_empty_square(t_img *img, t_square square, int color);

void	find_horizontal_hit(t_mlx *mlx, double angle, double *x, double *y);
void	find_vertical_hit(t_mlx *mlx, double angle, double *x, double *y);
void	ray_casting(t_mlx *mlx, double angle, double *x, double *y);

void    render_walls(t_mlx *mlx);



// fonction of hdazia


typedef struct s_gc
{
	void			*ptr;
	struct s_gc		*next;
}	t_gc;

t_mlx *parsing(int ac , char **av);
int check_argc(int ac, char **av);

void	ft_putendl_fd(char *s, int fd);
void	*ft_memset(void *b, int c, size_t len);

char	*get_next_line_parsing(int fd);
char	*ft_strdup_parsing(const char *s1);
char	*ft_strjoin_parsing(char *s1, char *s2);
int	ft_strlen_parsing(const char *str);
char	*ft_substr_parsing(const char *s, unsigned int start, size_t len);
char	*ft_stored_string_parsing(char **str, int place_nline);
char	*ft_get_parsing(char **storing, int place_nline);
int		ft_find_parsing(const char *str);
void	*check_null_parsing(char **buffer, char **storing);
int check_texture_paths_parsing(t_mlx *data);
int ft_parsing_cub_parsing(t_mlx *data);
void	*ft_alloc_parsing(size_t size);
void	ft_gc_free_all_parsing(void);
int check_color_floor_ceiling_parsing(t_mlx *data);
char	*ft_strchr_parsing(const char *s, int c);
int	ft_strncmp_parsing(const char *s1, const char *s2, size_t n);
int ft_isspace_parsing(int c);
char *ft_strtrim_parsing(char *s1, char *set);
int	ft_isdigit_parsing(int c);
unsigned long	ft_atoi_parsing(char *str);
char	**ft_split_parsing(char const *s, char c);
void	ft_gc_add_parsing(void *ptr);
int check_map_parsing(t_mlx *data);
int ftt_counter_word_parsing(char *str);
size_t	ft_strlcpy_parsing(char *dst, const char *src, size_t dstsize);
int check_argc_parsing(int ac, char **av);
t_mlx *parsing_parsing(int ac , char **av);
char	**ft_split_parsing(char const *s, char c);
void	*ft_memset_parsing(void *b, int c, size_t len);

void free_data_game(t_mlx *mlx);

// texture
char *choose_texture(t_mlx *mlx, double ray_angle);
int uplode_all_textures(t_mlx *mlx);
void calculat_img_x(double *img_x, t_render_walls *rend_wall, int wall_orientation);
void calculat_img_y(int *img_y, int *start, int *step, t_img_info *info);
int get_texture_pixel(t_img_info *texture, int tex_x, int tex_y);

// gun texture
int uplode_all_guns(t_mlx *mlx);	
void render_gun(t_mlx *mlx);
//end
//end 
#endif