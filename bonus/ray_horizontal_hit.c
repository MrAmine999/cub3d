/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray_horizontal_hit.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 11:52:38 by monabati          #+#    #+#             */
/*   Updated: 2025/10/01 13:54:09 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static int	check_wall_hit_horz(t_mlx *mlx, t_var *var, double x, double y)
{
	int	x_map;
	int	y_map;

	x_map = (int)(x / TILE_SIZE);
	y_map = (int)(y / TILE_SIZE);
	if (sin(var->angle) < 0)
		y_map -= 1;
	if (x_map <= mlx->map_x_max && x_map >= 0
		&& y_map < mlx->map_y_max && y_map >= 0)
	{
		if (mlx->map[y_map][x_map] == '1' || mlx->map[y_map][x_map] == 'D')
		{
			if (mlx->map[y_map][x_map] == 'D')
			{
				var->local_door = 1;
				return (1);
			}
			else
				return (1);
		}
	}
	return (0);
}

static void	find_horizontal_hit2(t_mlx *mlx, t_var *var,
double *x_intercept, double *y_intercept)
{
	double	x_step;
	double	y_step;

	if (sin(var->angle) < 0)
		y_step = -TILE_SIZE;
	else
		y_step = TILE_SIZE;
	x_step = TILE_SIZE / tan(var->angle);
	if ((cos(var->angle) < 0 && x_step > 0)
		|| (cos(var->angle) > 0 && x_step < 0))
		x_step = -x_step;
	(1) && (*x_intercept += x_step, *y_intercept += y_step);
	while (1)
	{
		if (check_wall_hit_horz(mlx, var, *x_intercept, *y_intercept)
			|| *x_intercept < 0 || *y_intercept < 0
			|| (int)(*x_intercept / TILE_SIZE) > mlx->map_x_max
			|| (int)(*y_intercept / TILE_SIZE) > mlx->map_y_max)
		{
			if (var->local_door)
				var->hor_is_door = 1;
			break ;
		}
		(1) && (*x_intercept += x_step, *y_intercept += y_step);
	}
}

int	find_horizontal_hit(t_mlx *mlx, t_var *var, double *x, double *y)
{
	double	x_intercept;
	double	y_intercept;

	var->local_door = 0;
	if (sin(var->angle) < 0)
		y_intercept = floor(mlx->player->y / TILE_SIZE) * TILE_SIZE;
	else if (sin(var->angle) > 0)
		y_intercept = floor(mlx->player->y / TILE_SIZE) * TILE_SIZE + TILE_SIZE;
	else
		return (var->hor_is_door = 0, *x = -1, *y = -1, 0);
	if (fabs(tan(var->angle)) > 1e-6)
		x_intercept = mlx->player->x + (y_intercept - mlx->player->y)
			/ tan(var->angle);
	else
		return (var->hor_is_door = 0, *x = -1, *y = -1, 0);
	if (check_wall_hit_horz(mlx, var, x_intercept, y_intercept) == 1)
	{
		*x = x_intercept;
		*y = y_intercept;
		if (var->local_door)
			var->hor_is_door = 1;
		return (0);
	}
	find_horizontal_hit2(mlx, var, &x_intercept, &y_intercept);
	return (*x = x_intercept, *y = y_intercept, 0);
}
