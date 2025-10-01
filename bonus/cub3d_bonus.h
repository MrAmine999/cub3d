/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdazia <hdazia@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/30 10:24:50 by monabati          #+#    #+#             */
/*   Updated: 2025/10/01 23:18:29 by hdazia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_BONUS_H
# define CUB3D_BONUS_H

# include <unistd.h>
# include <stdio.h>
# include <fcntl.h>
# include "../libft/libft.h"
# include "../minilibx-linux/mlx.h"
# include <math.h>
# include <limits.h>

# define W_KEY 119
# define S_KEY 115
# define A_KEY 97
# define D_KEY 100
# define ESC_KEY 65307
# define UP_ARROW 65362
# define DOWN_ARROW 65364
# define LEFT_ARROW 65361
# define RIGHT_ARROW 65363
# define SPACE 32

# define HIT_DOOR 404
# define NUMBER_FRAMES_GUN 33

# define SCR_WIDTH 1920
# define SCR_HEIGHT 1080

# define HORZIONTAL 1
# define VERTICAL 2

//MVT_SPD in pixels
# define MVT_SPD 10

//FOV is in deg convert it to rad to use it
# define FOV 60

//ROT_ANG is in deg convert it to rad to use it
# define ROT_ANG 3

# define FPS 3
# define TILE_SIZE 64

# ifndef M_PI
#  define M_PI 3.14159265358979323846264338327950288
# endif

typedef struct s_player
{
	int		x;
	int		y;
	double	rotation;
}	t_player;

typedef struct s_img
{
	void	*img;
	char	*addr;
	int		bits_per_pixel;
	int		line_length;
	int		endian;
}	t_img;

typedef struct s_color
{
	int	floor;
	int	ceiling;
	int	flag_floor;
	int	flag_ceiling;
}	t_color;

typedef struct s_varibles
{
	char	*line;
	char	*range;
	int		save;
	char	**map;
	size_t	i;
	size_t	j;
	int		max_width;
	char	**lines;
	char	c;
	int		id_len;
	char	*texture_path;
	char	*str;
	int		fd;
	int		res;
		int			hor_is_door;
	int			ver_is_door;
	double		angle;
	double		x;
	double		y;
	int			local_door;
	int			floor;
}	t_var;

typedef struct texters_info
{
	int		weight_image;
	int		height_image;
	void	*img_p;
	void	*img_data;
	int		bits_per_pixel;
	int		size_line;
	int		endian;
}	t_img_info;

typedef struct texters_wall
{
	char		*path_so;
	char		*path_no;
	char		*path_we;
	char		*path_ea;
	t_img_info	*info_no;
	t_img_info	*info_so;
	t_img_info	*info_we;
	t_img_info	*info_ea;
	t_img_info	*info_door;
	int			wall_orientation;
	int			frames_gun;
	int			conter_fps;
	int			tmp_fps;
	t_img_info	**info_guns;
}	t_wall;

typedef struct s_mlx
{
	char		*file_cub;
	int			flag_no;
	int			flag_so;
	int			flag_we;
	int			flag_ea;
	int			fd_cub;
	int			hit_door;
	int			line_map;
	void		*mlx;
	void		*win;
	char		**map;
	int			map_x_max;
	int			map_y_max;
	int			w_press;
	int			a_press;
	int			s_press;
	int			d_press;
	int			lft_press;
	int			rgt_press;
	t_img		*img;
	t_color		*color;
	t_wall		*wall;
	t_player	*player;
}	t_mlx;

typedef struct s_ray_cast
{
	double	x_hor;
	double	y_hor;
	double	x_ver;
	double	y_ver;
	double	hor_dx;
	double	hor_dy;
	double	hor_dr;
	double	ver_dx;
	double	ver_dy;
	double	ver_dr;
	double	hor_ray;
	double	ver_ray;
}	t_ray_cast;

typedef struct s_render_walls
{
	double		rays_angle;
	double		rot_angl;
	double		ray_x;
	double		ray_y;
	double		dis_proj_plan;
	double		wall_height;
	double		ray_distance;
	double		corrected_ray_dis;
	double		wall_top;
	double		wall_bottom;
	int			src_colunm;
	int			ceiling;
	int			wall;
	int			floor;
	double		img_x;
	int			color;
	t_img_info	*info;
	int			tex_x;
	double		tex_step;
	double		tex_y;
}	t_render_walls;

typedef struct s_line
{
	double		x_start;
	double		y_start;
	double		x_finish;
	double		y_finish;
	float		distance_x;
	float		distance_y;
}	t_line;

typedef struct s_square
{
	int	x;
	int	y;
	int	size;
}	t_square;

typedef struct s_minimap
{
	int	mini_map_x;
	int	mini_map_y;
	int	x_map;
	int	x_tmp;
	int	y_map;
}	t_minimap;

int				key_press(int keycode, t_mlx *data);
int				key_realease(int keycode, t_mlx *mlx);
void			player_movement(t_mlx *mlx);

//key action
void			w_key_action(t_mlx *mlx);
void			s_key_action(t_mlx *mlx);
void			a_key_action(t_mlx *mlx);
void			d_key_action(t_mlx *mlx);
void			key_get_sign(int *d_xy, int *sign);
int				mouse_move(int x, int y, t_mlx *mlx);
void			open_doors(t_mlx *mlx);
void			minimap(t_mlx *mlx);

void			free_game_data(t_mlx *mlx);
int				exit_game(t_mlx *mlx);

double			deg_to_rad(double deg);
double			rad_to_deg(double rad);

double			normalize_deg(double angle);
double			normalize_rad(double angle);

void			my_mlx_pixel_put(t_img *img, int x, int y, int color);

void			draw_line(t_img *img, t_line line, int color);
void			draw_square(t_img *img, t_square square, int color);

int				find_horizontal_hit(t_mlx *mlx, t_var *var,
					double *x, double *y);
int				find_vertical_hit(t_mlx *mlx, t_var *var, double *x, double *y);
void			ray_casting(t_mlx *mlx, double angle, double *x, double *y);
void			render_walls(t_mlx *mlx);
void			calculate(t_mlx *mlx, t_render_walls *rend_wall);
void			calculate2(t_mlx *mlx, t_render_walls *rend_wall);
void			calculate3(t_mlx *mlx, t_render_walls *rend_wall);

// fonction of hdazia

typedef struct s_gc
{
	void		*ptr;
	struct s_gc	*next;
}	t_gc;

// t_mlx *parsing(int ac , char **av);
// int check_argc(int ac, char **av);

void			ft_putendl_fd(char *s, int fd);
void			*ft_memset(void *b, int c, size_t len);

char			*get_next_line_parsing(int fd);
char			*ft_strdup_parsing(const char *s1);
char			*ft_strjoin_parsing(char *s1, char *s2);
// int	ft_strlen_parsing(const char *str);
char			*ft_substr_parsing(const char *s, unsigned int start,
					size_t len);
char			*ft_stored_string_parsing(char **str, int place_nline);
char			*ft_get_parsing(char **storing, int place_nline);
int				ft_find_parsing(const char *str);
void			*check_null_parsing(char **buffer, char **storing);
int				check_texture_paths_parsing(t_mlx *data);
int				ft_parsing_cub_parsing(t_mlx *data);
void			*ft_alloc_parsing(size_t size);
void			ft_gc_free_all_parsing(void);
int				check_color_floor_ceiling_parsing(t_mlx *data);
char			*ft_strchr_parsing(const char *s, int c);
int				ft_strncmp_parsing(const char *s1, const char *s2, size_t n);
int				ft_isspace_parsing(int c);
char			*ft_strtrim_parsing(char *s1, char *set);
int				ft_isdigit_parsing(int c);
unsigned long	ft_atoi_parsing(char *str);
char			**ft_split_parsing(char const *s, char c);
void			ft_gc_add_parsing(void *ptr);
int				check_map_parsing(t_mlx *data);
int				ftt_counter_word_parsing(char *str);
size_t			ft_strlcpy_parsing(char *dst, const char *src, size_t dstsize);
int				check_argc_parsing(int ac, char **av);
t_mlx			*parsing_parsing(int ac, char **av);
char			**ft_split_parsing(char const *s, char c);
void			*ft_memset_parsing(void *b, int c, size_t len);
int				is_not_number_or_comma_parsing(char *line);
int				check_file_descriptore(t_mlx *data);
int				ft_isdigit_parsing(int c);
int				ftt_counter_word_parsing(char *str);

// void free_data_game(t_mlx *mlx);

// texture
char			*choose_texture(t_mlx *mlx, double ray_angle);
int				uplode_all_textures(t_mlx *mlx);
void			calculat_img_x(double *img_x, t_render_walls *rend_wall,
					int wall_orientation);
// void calculat_img_y(int *img_y, int *start, int *step, t_img_info *info);
int				get_texture_pixel(t_img_info *texture, int tex_x, int tex_y);
int	ends_with_xpm_parsing(char *path);
int	check_fd_texter(char *texture_path);
int	check_door_parsing(t_mlx *data);
int	map_characters_parsing(t_mlx *data);
int	check_fr_ls_line_map_parsing(char *line);
int	surround_wall_check_parsing(t_mlx *data);
int	check_map_last_parsing(int fd);
int	stord_map_parsing(t_mlx *data);
int	check_line_char_parsing(t_mlx *data);
void	normalize_map_parsing(t_mlx *data);
// gun texture
int				uplode_all_guns(t_mlx *mlx);	
void			render_gun(t_mlx *mlx);
//end
//end 
#endif