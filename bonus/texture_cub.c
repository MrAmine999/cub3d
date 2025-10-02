/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_cub.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 15:09:16 by hdazia            #+#    #+#             */
/*   Updated: 2025/10/02 18:20:41 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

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

int	cleanup_textures(t_mlx *mlx, int loaded_count)
{
	if (loaded_count >= 1)
		destroy_texture(mlx, mlx->wall->info_door);
	if (loaded_count >= 2)
		destroy_texture(mlx, mlx->wall->info_no);
	if (loaded_count >= 3)
		destroy_texture(mlx, mlx->wall->info_so);
	if (loaded_count >= 4)
		destroy_texture(mlx, mlx->wall->info_we);
	return (1);
}

int	uplode_all_textures(t_mlx *mlx)
{
	if (!mlx || !mlx->wall || !mlx->wall->info_no || !mlx->wall->info_so
		|| !mlx->wall->info_we || !mlx->wall->info_ea || !mlx->wall->info_door)  //info_door katfaili !!!
		return (1);
	if (load_texture(mlx, mlx->wall->info_door, "./textures/door.xpm"))
		return (1);
	if (load_texture(mlx, mlx->wall->info_no, mlx->wall->path_no) != 0)
		return (cleanup_textures(mlx, 1));
	if (load_texture(mlx, mlx->wall->info_so, mlx->wall->path_so) != 0)
		return (cleanup_textures(mlx, 2));
	if (load_texture(mlx, mlx->wall->info_we, mlx->wall->path_we) != 0)
		return (cleanup_textures(mlx, 3));
	if (load_texture(mlx, mlx->wall->info_ea, mlx->wall->path_ea) != 0)
		return (cleanup_textures(mlx, 4));
	return (0);
}
