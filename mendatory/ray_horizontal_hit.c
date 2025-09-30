/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray_horizontal_hit.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 11:52:38 by monabati          #+#    #+#             */
/*   Updated: 2025/09/30 15:53:18 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	check_wall_hit_horz(t_mlx *mlx, double angle, double x, double y)
{
	int	x_map;
	int	y_map;

	x_map = (int)(x / TILE_SIZE);
	y_map = (int)(y / TILE_SIZE);
	
	if (sin(angle) < 0)
		y_map -= 1;

	if (x_map <= mlx->map_x_max && x_map >= 0
		&& y_map < mlx->map_y_max && y_map >= 0)
	{
		if (mlx->map[y_map][x_map] == '1')
		{
			return (1);
		}
	}
	return (0);
}

// static void	find_horizontal_hit2(t_mlx *mlx, double angle, double *x_intercept, double *y_intercept)
// {
// 	double	x_step;
// 	double	y_step;

// 	if (sin(angle) < 0)
// 		y_step = -TILE_SIZE;
// 	else
// 		y_step = TILE_SIZE;
// 	x_step = TILE_SIZE / tan(angle);

// 	//to fix sign
// 	// if cos is positif so it facing right (and ves ver ca) but the step is negatif so need to change sign!!
// 	if ((cos(angle) < 0 && x_step > 0) || (cos(angle) > 0 && x_step < 0))
// 		x_step = -x_step;

// 	*x_intercept += x_step;
// 	*y_intercept += y_step;
// 	while (1)
// 	{
// 		if (check_wall_hit_horz(mlx, angle, *x_intercept, *y_intercept)
// 			|| *x_intercept < 0 || (int)*x_intercept / TILE_SIZE > mlx->map_x_max
// 			|| *y_intercept < 0 || ((int)*y_intercept / TILE_SIZE > mlx->map_y_max))
// 			break ;
// 		*x_intercept += x_step;
// 		*y_intercept += y_step;
// 	}
// }

void	find_horizontal_hit(t_mlx *mlx, double angle, double *x, double *y)
{
	double	x_intercept;
	double	y_intercept;
	double	x_step;
	double	y_step;

	if (sin(angle) < 0)
		y_intercept = floor(mlx->player->y / TILE_SIZE) * TILE_SIZE;
	else if (sin(angle) > 0)
		y_intercept = floor(mlx->player->y / TILE_SIZE) * TILE_SIZE + TILE_SIZE;
	else
	{
		(*x = -1), (*y = -1);
		return ;
	}
	if (fabs(tan(angle)) > 1e-6)
		x_intercept = mlx->player->x + (y_intercept - mlx->player->y) / tan(angle);
	else
	{
		(*x = -1), (*y = -1);
		return ;
	}
	if (check_wall_hit_horz(mlx, angle, x_intercept, y_intercept) == 1)
	{
		*x = x_intercept;
		*y = y_intercept;

		// if (sin(angle) > 0)
		// 	*y = (int)y_intercept - 1e-6;
		// else
		// 	*y = (int)y_intercept;
		return ;
	}

	// find_horizontal_hit2(mlx, angle, &x_intercept, &y_intercept);

	if (sin(angle) < 0)
		y_step = -TILE_SIZE;
	else
		y_step = TILE_SIZE;
	x_step = TILE_SIZE / tan(angle);

	//to fix sign
	// if cos is positif so it facing right (and ves ver ca) but the step is negatif so need to change sign!!
	if ((cos(angle) < 0 && x_step > 0) || (cos(angle) > 0 && x_step < 0))
		x_step = -x_step;

	x_intercept += x_step;
	y_intercept += y_step;
	while (1)
	{
		if (check_wall_hit_horz(mlx, angle, x_intercept, y_intercept)
			|| x_intercept < 0 || (int)(x_intercept / TILE_SIZE) > mlx->map_x_max
			|| y_intercept < 0 || (int)(y_intercept / TILE_SIZE) > mlx->map_y_max)
			break ;
		x_intercept += x_step;
		y_intercept += y_step;
	}

	*x = x_intercept;
	*y = y_intercept;

	// if (sin(angle) > 0)
	// 	*y = (int)y_intercept - 1e-6;
	// else
	// 	*y = (int)y_intercept;
}
