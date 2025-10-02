/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_gun1.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdazia <hdazia@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 14:52:58 by hdazia            #+#    #+#             */
/*   Updated: 2025/10/02 15:14:00 by hdazia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

void	cleanup_gun_frames(t_mlx *mlx, int loaded)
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

char	*build_gun_path(int index)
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
