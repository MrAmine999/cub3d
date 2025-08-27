/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   horizontal_hit.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 13:26:21 by monabati          #+#    #+#             */
/*   Updated: 2025/08/27 14:24:33 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
/*
void find_horizontal_hit(t_mlx *mlx, int *x, int *y)
{
	double y_intercept;
	double x_intercept;


	if (sin(mlx->player->rotation) < 0) //up
	{
		y_intercept = floor(mlx->player->y / TILE_SIZE) * TILE_SIZE - 1e-6;
	}
	else if (sin(mlx->player->rotation) > 0) //down
	{
		y_intercept = floor(mlx->player->y / TILE_SIZE) * TILE_SIZE + TILE_SIZE;
	}
	else //is sin(angle) == 0 >>> angle is 0 or 180 (360?)
	{
		*x = -1;
		*y = -1;
		printf("\001\x1b[34m\002sin(%f) == 0\n\001\x1b[0m\002", mlx->player->rotation);
		return ;
	}

	if (fabs(tan(mlx->player->rotation)) > 1e-6)
		x_intercept = mlx->player->x + (y_intercept - mlx->player->y) / tan(mlx->player->rotation);
	else
	{
		*x = -1;
		*y = -1;
		return ;
	}
	
	if (check_wall_hit(mlx, x_intercept, y_intercept) == 1)
    {
        *x = (int)x_intercept;
	    *y = (int)y_intercept;
        return ;
    }

	
	double x_step;
	double y_step;
	
	if (sin(mlx->player->rotation) < 0)
		y_step = -TILE_SIZE;
	else
		y_step = TILE_SIZE;
    
    x_step = TILE_SIZE / tan(mlx->player->rotation);

    // if (sin(mlx->player->rotation) < 0)
    //     x_step = -x_step;
    
    //to fix sign
    // if cos is positif so it facing right (and ves ver ca) but the step is negatif so need to change sign!!
    if ((cos(mlx->player->rotation) < 0 && x_step > 0) || (cos(mlx->player->rotation) > 0 && x_step < 0))
    {
        x_step = -x_step;
    }

    
	
	// printf("\001\x1b[31m\002next check x_step = %f  |  y_step = %f\n\001\x1b[0m\002", x_intercept + x_step, y_intercept + y_step);

    x_intercept += x_step;
    y_intercept += y_step;
    while (1)
    {
        if (check_wall_hit(mlx, x_intercept, y_intercept)
            || (int)x_intercept/TILE_SIZE > mlx->map_x_max || x_intercept < 0
            || ((int)y_intercept/TILE_SIZE > mlx->map_y_max) || x_intercept < 0)
            break;
        x_intercept += x_step;
        y_intercept += y_step;
        printf("increament x= %f y= %f\n", x_intercept, y_intercept);
    }
    
    t_circle crr;
    crr.radius = 3;
    crr.x = (int)x_intercept;
    crr.y = (int)y_intercept;

    draw_circle(mlx->img, crr, 0x0000FF);
	

	
	*x = (int)x_intercept;
	*y = (int)y_intercept;
}*/


void find_horizontal_hit(t_mlx *mlx, double angle, int *x, int *y)
{
	double x_intercept;
	double y_intercept;
	double x_step;
	double y_step;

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
	{
		x_intercept = mlx->player->x + (y_intercept - mlx->player->y) / tan(angle);
		// printf("x_inter %f\n", x_intercept);
	}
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
	
	if (sin(angle) < 0)
		y_step = -TILE_SIZE;
	else
		y_step = TILE_SIZE;
	
	x_step = TILE_SIZE / tan(angle);

    //to fix sign
    // if cos is positif so it facing right (and ves ver ca) but the step is negatif so need to change sign!!
    if ((cos(mlx->player->rotation) < 0 && x_step > 0) || (cos(mlx->player->rotation) > 0 && x_step < 0))
    {
        x_step = -x_step;
    }

	x_intercept += x_step;
    y_intercept += y_step;
	
	while (1)
    {
        if (check_wall_hit(mlx, x_intercept, y_intercept)
            || (int)x_intercept/TILE_SIZE > mlx->map_x_max || x_intercept < 0
            || ((int)y_intercept/TILE_SIZE > mlx->map_y_max) || x_intercept < 0)
            break;
        x_intercept += x_step;
        y_intercept += y_step;
        // printf("increament x= %f y= %f\n", x_intercept, y_intercept);
    }

	*x = (int)x_intercept;
	*y = (int)y_intercept;
}
