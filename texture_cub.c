#include "cub3d.h"

char	*choose_texture(t_mlx *mlx, double ray_angle)
{
	if (mlx->wall->wall_orientation == VERTICAL)
	{
		if (cos(ray_angle) > 0)
			return (mlx->wall->path_ea);
		else
			return (mlx->wall->path_we);
	}
	else if (mlx->wall->wall_orientation == HORZIONTAL)
	{
		if (sin(ray_angle) > 0)
			return (mlx->wall->path_so);
		else
			return (mlx->wall->path_no);
	}
	return (NULL);
}

static void	destroy_texture(t_mlx *mlx, t_img_info *info)
{
	if (!info || !info->img_p)
		return ;
	mlx_destroy_image(mlx->mlx, info->img_p);
	ft_memset(info, 0, sizeof(t_img_info));
}

static int	load_texture(t_mlx *mlx, t_img_info *info, char *path)
{
	if (!info || !path)
		return (1);
	if (info->img_p)
		return (0);
	info->weight_image = 0;
	info->height_image = 0;
	info->img_p = mlx_xpm_file_to_image(mlx->mlx, path, &info->weight_image,
		&info->height_image);
	if (!info->img_p)
		return (1);
	info->img_data = mlx_get_mlx_addr(info->img_p, &info->bits_per_pixel,
		&info->size_line, &info->endian);
	if (!info->img_data)
	{
		destroy_texture(mlx, info);
		return (1);
	}
	return (0);
}

int	uplode_all_textures(t_mlx *mlx)
{
	int	loaded_no;
	int	loaded_so;
	int	loaded_we;
	int	loaded_ea;

	if (!mlx || !mlx->wall || !mlx->wall->info_no || !mlx->wall->info_so
		|| !mlx->wall->info_we || !mlx->wall->info_ea)
		return (1);
	if (mlx->wall->info_no->img_p && mlx->wall->info_so->img_p
		&& mlx->wall->info_we->img_p && mlx->wall->info_ea->img_p)
		return (0);
	loaded_no = 0;
	loaded_so = 0;
	loaded_we = 0;
	loaded_ea = 0;
	if (load_texture(mlx, mlx->wall->info_no, mlx->wall->path_no))
		goto error;
	loaded_no = 1;
	if (load_texture(mlx, mlx->wall->info_so, mlx->wall->path_so))
		goto error;
	loaded_so = 1;
	if (load_texture(mlx, mlx->wall->info_we, mlx->wall->path_we))
		goto error;
	loaded_we = 1;
	if (load_texture(mlx, mlx->wall->info_ea, mlx->wall->path_ea))
		goto error;
	loaded_ea = 1;
	(void)loaded_no;
	(void)loaded_so;
	(void)loaded_we;
	(void)loaded_ea;
	return (0);
error:
	if (loaded_ea)
		destroy_texture(mlx, mlx->wall->info_ea);
	if (loaded_we)
		destroy_texture(mlx, mlx->wall->info_we);
	if (loaded_so)
		destroy_texture(mlx, mlx->wall->info_so);
	if (loaded_no)
		destroy_texture(mlx, mlx->wall->info_no);
	return (1);
}
