/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 14:39:02 by monabati          #+#    #+#             */
/*   Updated: 2025/08/29 16:46:57 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	check_wall_hit(t_mlx *mlx, double x, double y)
{
	int	x_map;
	int	y_map;

	x_map = (int)x;
	y_map = (int)y;
	if (x_map / TILE_SIZE <= mlx->map_x_max && x_map >= 0
		&& y_map / TILE_SIZE < mlx->map_y_max && y_map >= 0)
	{
		if (mlx->map[y_map / TILE_SIZE][x_map / TILE_SIZE] == '1')
		{
			return (1);
		}
	}
	return (0);
}

static void	find_horizontal_hit2(t_mlx *mlx, double angle,
	double *x_intercept, double *y_intercept)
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
		x_step = -x_step;

	*x_intercept += x_step;
	*y_intercept += y_step;

	while (1)
	{
		if (check_wall_hit(mlx, *x_intercept, *y_intercept)
			|| *x_intercept < 0 || (int)*x_intercept / TILE_SIZE > mlx->map_x_max
			|| *x_intercept < 0 || ((int)*y_intercept / TILE_SIZE > mlx->map_y_max))
			break ;
		*x_intercept += x_step;
		*y_intercept += y_step;
	}
}

void	find_horizontal_hit(t_mlx *mlx, double angle, int *x, int *y)
{
	double	x_intercept;
	double	y_intercept;

	if (sin(angle) < 0)
		y_intercept = floor(mlx->player->y / TILE_SIZE) * TILE_SIZE - 1e-6;
	else if (sin(angle) > 0)
		y_intercept = floor(mlx->player->y / TILE_SIZE) * TILE_SIZE + TILE_SIZE;
	else
	{
		(1) && (*x = -1), (*y = -1);
		return ;
	}
	if (fabs(tan(angle)) > 1e-6)
		x_intercept = mlx->player->x
			+ (y_intercept - mlx->player->y) / tan(angle);
	else
	{
		(1) && (*x = -1), (*y = -1);
		return ;
	}
	if (check_wall_hit(mlx, x_intercept, y_intercept) == 1)
	{
		(1) && (*x = (int)x_intercept), (*y = (int)y_intercept);
		return ;
	}
	find_horizontal_hit2(mlx, angle, &x_intercept, &y_intercept);
	(1) && (*x = (int)x_intercept), (*y = (int)y_intercept);
}

static void	find_vertical_hit2(t_mlx *mlx, double angle, double *x_intercept,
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
	// if sin(angle) < 0 so the player facing up
	// but the corrdination is down so need to change sign (and ves ver ca)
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

// to change to other file later
void ray_casting(t_mlx *mlx, double angle, int *x, int *y)
{
	t_ray_cast *ray_cast;

	ray_cast = malloc(sizeof(t_ray_cast));
	if (!ray_cast)
	{
		free_game_data(mlx);
		exit(1);
	}

	find_horizontal_hit(mlx, angle, &ray_cast->x_hor, &ray_cast->y_hor);
	find_vertical_hit(mlx, angle, &ray_cast->x_ver, &ray_cast->y_ver);

	ray_cast->hor_dx = ray_cast->x_hor - mlx->player->x;
	ray_cast->hor_dy = ray_cast->y_hor - mlx->player->y;
	ray_cast->hor_dr = sqrt(pow(ray_cast->hor_dx, 2) + pow(ray_cast->hor_dy, 2));

	ray_cast->ver_dx = ray_cast->x_ver - mlx->player->x;
	ray_cast->ver_dy = ray_cast->y_ver - mlx->player->y;
	ray_cast->ver_dr = sqrt(pow(ray_cast->ver_dx, 2) + pow(ray_cast->ver_dy, 2));

	ray_cast->hor_ray = (int)ray_cast->hor_dr;
	ray_cast->ver_ray = (int)ray_cast->ver_dr;

	if (ray_cast->x_hor == -1 && ray_cast->y_hor == -1)
	{
		*x = ray_cast->x_ver;
		*y = ray_cast->y_ver;
		free(ray_cast);
		return;
	}
	else if (ray_cast->x_ver == -1 && ray_cast->y_ver == -1)
	{
		*x = ray_cast->x_hor;
		*y = ray_cast->y_hor;
		free(ray_cast);
		return;
	}
	else if (ray_cast->hor_ray > ray_cast->ver_ray)
	{
		*x = ray_cast->x_ver;
		*y = ray_cast->y_ver;
		free(ray_cast);
		return;
	}
	else if (ray_cast->hor_ray < ray_cast->ver_ray)
	{
		*x = ray_cast->x_hor;
		*y = ray_cast->y_hor;
		free(ray_cast);
		return;
	}
	else if (ray_cast->hor_ray == ray_cast->ver_ray)
	{
		*x = ray_cast->x_hor;
		*y = ray_cast->y_hor;
		free(ray_cast);
		return;
	}
	else
	{
		free_game_data(mlx);
		free(ray_cast);
		write(2, "An error has occurred!\n", 23);
		exit(1);
	}
}
