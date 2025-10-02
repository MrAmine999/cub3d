/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_gun.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdazia <hdazia@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 11:12:57 by hdazia            #+#    #+#             */
/*   Updated: 2025/10/02 15:08:57 by hdazia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

void	draw_gun(t_mlx *mlx, t_img_info *gun)
{
	t_var	var;

	var.y = 0;
	var.start_x = SCR_WIDTH / 2 - (gun->weight_image) / 2;
	var.start_y = SCR_HEIGHT - gun->height_image;
	while (var.y < gun->height_image)
	{
		var.x = 0;
		while (var.x < gun->weight_image)
		{
			var.screen_x = var.start_x + var.x;
			var.screen_y = var.start_y + var.y;
			if (var.screen_x >= 0 && var.screen_x < SCR_WIDTH
				&& var.screen_y >= 0 && var.screen_y < SCR_HEIGHT)
			{
				var.color = get_texture_pixel(gun, var.x, var.y);
				if ((var.color & 0x00FFFFFF) != 0)
					my_mlx_pixel_put(mlx->img, var.screen_x,
						var.screen_y, var.color);
			}
			var.x++;
		}
		var.y++;
	}
}

void	render_gun(t_mlx *mlx)
{
	mlx->wall->conter_fps++;
	if (mlx->wall->conter_fps >= FPS)
	{
		mlx->wall->conter_fps = 0;
		mlx->wall->tmp_fps++;
		if (mlx->wall->tmp_fps >= mlx->wall->frames_gun)
			mlx->wall->tmp_fps = 0;
	}
	draw_gun(mlx, mlx->wall->info_guns[mlx->wall->tmp_fps]);
}
