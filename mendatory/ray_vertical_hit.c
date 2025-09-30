/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray_vertical_hit.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 11:54:18 by monabati          #+#    #+#             */
/*   Updated: 2025/09/03 23:05:13 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	check_wall_hit_vert(t_mlx *mlx, double angle, double x, double y)
{
	int	x_map;
	int	y_map;

	x_map = (int)(x / TILE_SIZE);
	y_map = (int)(y / TILE_SIZE);
	
	if (cos(angle) < 0)
		x_map -= 1;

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

// void	find_vertical_hit2(t_mlx *mlx, double angle, double *x_intercept, double *y_intercept)
// {
// 	double	x_step;
// 	double	y_step;

// 	if (cos(angle) < 0)
// 		x_step = -TILE_SIZE;
// 	else
// 		x_step = TILE_SIZE;
// 	y_step = TILE_SIZE * tan(angle);

// 	//this part to fix sign
// 	// if sin(angle) < 0 so the player facing up
// 	// but the corrdination is down so need to change sign (and ves ver ca)
// 	if ((sin(angle) < 0 && y_step > 0) || (sin(angle) > 0 && y_step < 0))
// 		y_step = -y_step;

// 	*x_intercept += x_step;
// 	*y_intercept += y_step;
// 	while (1)
// 	{
// 		if (check_wall_hit_vert(mlx, angle, *x_intercept, *y_intercept)
// 			|| *x_intercept < 0 || ((int)*x_intercept / TILE_SIZE >= mlx->map_x_max)
// 			|| *y_intercept < 0 || ((int)*y_intercept / TILE_SIZE >= mlx->map_y_max))
// 			break ;
// 		*x_intercept += x_step;
// 		*y_intercept += y_step;
// 	}
// }

void	find_vertical_hit(t_mlx *mlx, double angle, double *x, double *y)
{
	double	x_intercept;
	double	y_intercept;
	double	x_step;
	double	y_step;

	if (fabs(cos(angle)) < 1e-6)
	{
		(*x = -1), (*y = -1);
		return ;
	}
	if (cos(angle) < 0)
		x_intercept = floor(mlx->player->x / TILE_SIZE) * TILE_SIZE;
	else if (cos(angle) > 0)
		x_intercept = floor(mlx->player->x / TILE_SIZE) * TILE_SIZE + TILE_SIZE;
	else
	{
		(*x = -1), (*y = -1);
		return ;
	}
	y_intercept = mlx->player->y + (x_intercept - mlx->player->x) * tan(angle);
	if (check_wall_hit_vert(mlx, angle, x_intercept, y_intercept) == 1)
	{
		// if (cos(angle) > 0)
		// 	*x = (int)x_intercept - 1e-6;
		// else
		// 	*x = (int)x_intercept;
		*x = x_intercept;
		*y = y_intercept;
		return ;
	}
	
	// find_vertical_hit2(mlx, angle, &x_intercept, &y_intercept);

	if (cos(angle) < 0)
		x_step = -TILE_SIZE;
	else
		x_step = TILE_SIZE;
	y_step = TILE_SIZE * tan(angle);

	//this part to fix sign
	// if sin(angle) < 0 so the player facing up
	// but the corrdination is down so need to change sign (and ves ver ca)
	if ((sin(angle) < 0 && y_step > 0) || (sin(angle) > 0 && y_step < 0))
		y_step = -y_step;

	x_intercept += x_step;
	y_intercept += y_step;
	while (1)
	{
		if (check_wall_hit_vert(mlx, angle, x_intercept, y_intercept)
			|| x_intercept < 0 || (int)(x_intercept / TILE_SIZE) >= mlx->map_x_max
			|| y_intercept < 0 || (int)(y_intercept / TILE_SIZE) >= mlx->map_y_max)
			break ;
		x_intercept += x_step;
		y_intercept += y_step;
	}

	// if (cos(angle) > 0)
	// 	*x = (int)x_intercept - 1e-6;
	// else
	// 	*x = (int)x_intercept;

	*x = x_intercept;
	*y = y_intercept;
}
