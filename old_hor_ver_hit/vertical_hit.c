/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vertical_hit.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 14:08:58 by monabati          #+#    #+#             */
/*   Updated: 2025/08/29 14:47:37 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	find_vertical_hit2(t_mlx *mlx, double angle, double *x_intercept,
	double *y_intercept)
{
	double	x_step;
	double	y_step;

	if (cos(angle) < 0)
		x_step = -TILE_SIZE;
	else
		x_step = TILE_SIZE;

	y_step = TILE_SIZE * tan(angle);

	//this part to fix sign
	// if sin(angle) < 0 so the player facing up but the corrdination is down so need to change sign (and ves ver ca)
	if ((sin(angle) < 0 && y_step > 0) || (sin(angle) > 0 && y_step < 0))
		y_step = -y_step;

	*x_intercept += x_step;
	*y_intercept += y_step;

	while (1)
	{
		if (check_wall_hit(mlx, *x_intercept, *y_intercept)
			|| *x_intercept < 0 || ((int)*x_intercept / TILE_SIZE >= mlx->map_x_max)
			|| *x_intercept < 0 || ((int)*y_intercept / TILE_SIZE >= mlx->map_y_max))
			break ;
		*x_intercept += x_step;
		*y_intercept += y_step;
	}
}

void	find_vertical_hit(t_mlx *mlx, double angle, int *x, int *y)
{
	double	x_intercept;
	double	y_intercept;

	if (fabs(cos(angle)) < 1e-6)
	{
		(1) && (*x = -1), (*y = -1);
		return ;
	}
	if (cos(angle) < 0)
		x_intercept = floor(mlx->player->x / TILE_SIZE) * TILE_SIZE - 1e-6;
	else if (cos(angle) > 0)
		x_intercept = floor(mlx->player->x / TILE_SIZE) * TILE_SIZE + TILE_SIZE;
	else
	{
		(1) && (*x = -1), (*y = -1);
		return ;
	}

	y_intercept = mlx->player->y + (x_intercept - mlx->player->x) * tan(angle);

	if (check_wall_hit(mlx, x_intercept, y_intercept) == 1)
	{
		(1) && (*x = x_intercept), (*y = y_intercept);
		return ;
	}

	find_vertical_hit2(mlx, angle, &x_intercept, &y_intercept);
	*x = (int)x_intercept;
	*y = (int)y_intercept;
}

	//to fix sign
	// if cos is positif so it facing right (and ves ver ca)
	// but the step is negatif so need to change sign!!

	//this part to fix sign
	// if sin(angle) < 0 so the player facing up
	// but the corrdination is down so need to change sign (and ves ver ca)