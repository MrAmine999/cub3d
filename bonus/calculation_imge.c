/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calculation_imge.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 15:25:07 by hdazia            #+#    #+#             */
/*   Updated: 2025/10/01 16:18:30 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

void calculat_img_x(double *img_x, t_render_walls *rend_wall, int wall_orientation)
{
    if (wall_orientation == HORZIONTAL)
        *img_x = ((rend_wall->ray_x / TILE_SIZE) - floor(rend_wall->ray_x / TILE_SIZE));
    else
         *img_x = ((rend_wall->ray_y / TILE_SIZE) - floor(rend_wall->ray_y / TILE_SIZE));
}

/*void calculat_img_y(int *img_y, int *start, int *step, t_img_info *info)
{
    *step = info->height_image / SCR_HEIGHT;
    if (*start < 0)
    {
        *img_y = 0;
    }
    else
    {
        *img_y = (*start) * (*step);
    }
    if (*img_y >= info->height_image)
        *img_y = info->height_image - 1;
}*/

// Function to get pixel color from texture
int get_texture_pixel(t_img_info *texture, int tex_x, int tex_y)
{
    char *pixel;
    int color;
 
        
    pixel = texture->img_data + (tex_y * texture->size_line + tex_x * (texture->bits_per_pixel / 8));
    color = *(int*)pixel;
    
    return (color);
}