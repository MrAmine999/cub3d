/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vertical_hit.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 14:08:58 by monabati          #+#    #+#             */
/*   Updated: 2025/08/27 22:57:43 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	find_vertical_hit(t_mlx *mlx, double angle, int *x, int *y)
{
	(void)x;
	(void)y;
	double	x_intercept;
	double	y_intercept;
	double	x_step;
	double	y_step;


	if (fabs(cos(angle)) < 1e-6)
	{
	    *x = -1;
	    *y = -1;
	    return;
	}

	if (cos(angle) < 0)
		x_intercept = floor(mlx->player->x / TILE_SIZE) * TILE_SIZE - 1e-6;
	else if (cos(angle) > 0)
		x_intercept = floor(mlx->player->x / TILE_SIZE) * TILE_SIZE + TILE_SIZE;
	else
	{
		*x = -1; 
		*y = -1;
		return ;
	}

	y_intercept = mlx->player->y + (x_intercept - mlx->player->x) * tan(angle);
	
	if (check_wall_hit(mlx, x_intercept, y_intercept) == 1)
	{
		*x = x_intercept;
		*y = y_intercept;
		return;
	}
	
	if (cos(angle) < 0)
		x_step = -TILE_SIZE;
	else
		x_step = TILE_SIZE;
	
	y_step = TILE_SIZE * tan(angle);
	
	if ((sin(angle) < 0 && y_step > 0) || (sin(angle) > 0 && y_step < 0))
	{
		y_step = -y_step;
	}

	x_intercept += x_step;
	y_intercept += y_step;
	while (1)
    {
        if (check_wall_hit(mlx, x_intercept, y_intercept)                                                           // !!
            || (int)x_intercept/TILE_SIZE > mlx->map_x_max || x_intercept < 0 //need to do ((int)x_intercept/TILE_SIZE >= mlx->map_x_max)
            || ((int)y_intercept/TILE_SIZE > mlx->map_y_max) || x_intercept < 0)
            break;
        x_intercept += x_step;
        y_intercept += y_step;
    }
	
	*x = (int)x_intercept;
	*y = (int)y_intercept;
}
