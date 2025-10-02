/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_gun.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdazia <hdazia@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 10:31:36 by hdazia            #+#    #+#             */
/*   Updated: 2025/10/02 14:50:21 by hdazia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static void	cleanup_gun_frames(t_mlx *mlx, int loaded)
{
	while (loaded-- > 0)
	{
		if (mlx->wall->info_guns[loaded])
		{
			if (mlx->wall->info_guns[loaded]->img_p)
				mlx_destroy_image(mlx->mlx,
					mlx->wall->info_guns[loaded]->img_p);
			free(mlx->wall->info_guns[loaded]);
			mlx->wall->info_guns[loaded] = NULL;
		}
	}
}

static char	*build_gun_path(int index)
{
	char	*frame_id;
	char	*prefix_path;
	char	*full_path;

	frame_id = ft_itoa(index + 1);
	if (!frame_id)
		return (NULL);
	prefix_path = ft_strjoin("textures/gun/", frame_id);
	free(frame_id);
	if (!prefix_path)
		return (NULL);
	full_path = ft_strjoin(prefix_path, ".xpm");
	free(prefix_path);
	return (full_path);
}

static int	init_gun_frame(t_mlx *mlx, int index, char *full_path)
{
	int	fd;

	fd = open(full_path, O_RDONLY);
	if (fd < 0)
		return (ft_putendl_fd("ERROR : OPEN FAILS", 2), 1);
	close(fd);
	mlx->wall->info_guns[index] = malloc(sizeof(t_img_info));
	if (!mlx->wall->info_guns[index])
		return (1);
	ft_memset(mlx->wall->info_guns[index], 0, sizeof(t_img_info));
	mlx->wall->info_guns[index]->img_p = mlx_xpm_file_to_image(mlx->mlx,
			full_path, &mlx->wall->info_guns[index]->weight_image,
			&mlx->wall->info_guns[index]->height_image);
	if (!mlx->wall->info_guns[index]->img_p)
	{
		free(mlx->wall->info_guns[index]);
		mlx->wall->info_guns[index] = NULL;
		return (1);
	}
	mlx->wall->info_guns[index]->img_data = mlx_get_mlx_addr(
			mlx->wall->info_guns[index]->img_p,
			&mlx->wall->info_guns[index]->bits_per_pixel,
			&mlx->wall->info_guns[index]->size_line,
			&mlx->wall->info_guns[index]->endian);
	if (!mlx->wall->info_guns[index]->img_data)
	{
		mlx_destroy_image(mlx->mlx, mlx->wall->info_guns[index]->img_p);
		free(mlx->wall->info_guns[index]);
		mlx->wall->info_guns[index] = NULL;
		return (1);
	}
	return (0);
}

static int	load_gun_frame(t_mlx *mlx, int index)
{
	char	*full_path;
	int		result;

	full_path = build_gun_path(index);
	if (!full_path)
		return (1);
	result = init_gun_frame(mlx, index, full_path);
	free(full_path);
	return (result);
}

int	uplode_all_guns(t_mlx *mlx)
{
	int	index;

	mlx->wall->frames_gun = NUMBER_FRAMES_GUN;
	mlx->wall->conter_fps = 0;
	mlx->wall->tmp_fps = 0;
	if (mlx->wall->info_guns)
		return (0);
	mlx->wall->info_guns = malloc(sizeof(t_img_info *) * mlx->wall->frames_gun);
	if (!mlx->wall->info_guns)
		return (1);
	index = 0;
	while (index < mlx->wall->frames_gun)
	{
		if (load_gun_frame(mlx, index))
		{
			cleanup_gun_frames(mlx, index);
			free(mlx->wall->info_guns);
			mlx->wall->info_guns = NULL;
			return (1);
		}
		index++;
	}
	return (0);
}