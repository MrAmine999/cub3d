/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calculation_imge.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdazia <hdazia@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 15:25:07 by hdazia            #+#    #+#             */
/*   Updated: 2025/10/02 15:00:18 by hdazia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

void	calculat_img_x(double *img_x, t_render_walls *rend_wall,
			int wall_orientation)
{
	if (wall_orientation == HORZIONTAL)
		*img_x = ((rend_wall->ray_x / TILE_SIZE)
				- floor(rend_wall->ray_x / TILE_SIZE));
	else
		*img_x = ((rend_wall->ray_y / TILE_SIZE)
				- floor(rend_wall->ray_y / TILE_SIZE));
}

int	get_texture_pixel(t_img_info *texture, int tex_x, int tex_y)
{
	char	*pixel;
	int		color;

	pixel = texture->img_data + (tex_y * texture->size_line
			+ tex_x * (texture->bits_per_pixel / 8));
	color = *(int *)pixel;
	return (color);
}
