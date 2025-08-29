/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   horizontal_hit.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 13:26:21 by monabati          #+#    #+#             */
/*   Updated: 2025/08/29 12:20:58 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	find_horizontal_hit2(t_mlx *mlx, double angle, double *x_intercept, double *y_intercept)
{
	double	x_step;
	double	y_step;

	if (sin(angle) < 0)
		y_step = -TILE_SIZE;
	else
		y_step = TILE_SIZE;
	
	x_step = TILE_SIZE / tan(angle);

    //to fix sign
    // if cos is positif so it facing right (and ves ver ca) but the step is negatif so need to change sign!!
    if ((cos(angle) < 0 && x_step > 0) || (cos(angle) > 0 && x_step < 0))
    {
        x_step = -x_step;
    }

	*x_intercept += x_step;
    *y_intercept += y_step;
	
	while (1)
    {
        if (check_wall_hit(mlx, *x_intercept, *y_intercept)
            || (int)*x_intercept/TILE_SIZE > mlx->map_x_max || *x_intercept < 0
            || ((int)*y_intercept/TILE_SIZE > mlx->map_y_max) || *x_intercept < 0)
            break;
        *x_intercept += x_step;
        *y_intercept += y_step;
    }
}

void find_horizontal_hit(t_mlx *mlx, double angle, int *x, int *y)
{
	double x_intercept;
	double y_intercept;

	if (sin(angle) < 0)
		y_intercept = floor(mlx->player->y / TILE_SIZE) * TILE_SIZE - 1e-6;
	else if (sin(angle) > 0)
		y_intercept = floor(mlx->player->y / TILE_SIZE) * TILE_SIZE + TILE_SIZE;
	else
	{
		*x = -1, *y = -1;
		return ;
	}
	
	if (fabs(tan(angle)) > 1e-6)
		x_intercept = mlx->player->x + (y_intercept - mlx->player->y) / tan(angle);
	else
	{
		*x = -1, *y = -1;
		return ;
	}

	if (check_wall_hit(mlx, x_intercept, y_intercept) == 1)
    {
		*x = (int)x_intercept, *y = (int)y_intercept;
        return ;
    }
	
	find_horizontal_hit2(mlx, angle, &x_intercept, &y_intercept);

	*x = (int)x_intercept;
	*y = (int)y_intercept;
}
