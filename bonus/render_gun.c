/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_gun.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 11:12:57 by hdazia            #+#    #+#             */
/*   Updated: 2025/10/01 13:56:53 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

void draw_gun(t_mlx *mlx, t_img_info *gun)
{
	int start_x;
	int start_y;
	int screen_x;
	int screen_y;
	int color;
	int y;
	int x;

	y = 0;
	start_x = SCR_WIDTH / 2 - (gun->weight_image) / 2;
	start_y = SCR_HEIGHT - gun->height_image;
	while(y < gun->height_image)
	{
		x = 0;
		while(x < gun->weight_image)
		{
			screen_x = start_x + x;
			screen_y = start_y + y;

			if (screen_x >= 0 && screen_x < SCR_WIDTH && screen_y >= 0 && screen_y < SCR_HEIGHT)
			{
				color = get_texture_pixel(gun, x, y);
				if ((color & 0x00FFFFFF) != 0)
				{
					my_mlx_pixel_put(mlx->img, screen_x, screen_y, color);
				}
			}
			x++;
		}
		y++;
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
