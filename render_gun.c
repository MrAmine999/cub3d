/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_gun.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdazia <hdazia@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 11:12:57 by hdazia            #+#    #+#             */
/*   Updated: 2025/09/26 11:17:59 by hdazia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void draw_gun(t_mlx *mlx, t_img_info *gun)
{
    int start_x;
    int start_y;

    start_x = SCR_WIDTH / 2 - (gun->weight_image) / 2;
    start_y = SCR_HEIGHT - gun->height_image; 
    for (int y = 0; y < gun->height_image; y++)
    {
        for (int x = 0; x < gun->weight_image; x++)
        {
            int screen_x = start_x + x;
            int screen_y = start_y + y;

            if (screen_x >= 0 && screen_x < SCR_WIDTH && screen_y >= 0 && screen_y < SCR_HEIGHT)
            {
                int color = get_texture_pixel(gun, x, y);
                // Assuming 0xFF00FF is the transparency color
                if ((color & 0x00FFFFFF) != 0) 
                {
                    my_mlx_pixel_put(mlx->img, screen_x, screen_y, color);
                }
            }
        }
    }
}

void render_gun(t_mlx *mlx)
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
