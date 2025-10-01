/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 14:39:02 by monabati          #+#    #+#             */
/*   Updated: 2025/10/01 13:54:21 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static int	ray_casting4(t_mlx *mlx, t_ray_cast *ray_cast, t_var *var)
{
	if (ray_cast->hor_ray == ray_cast->ver_ray)
	{
		var->x = ray_cast->x_hor;
		var->y = ray_cast->y_hor;
		mlx->wall->wall_orientation = HORZIONTAL;
		if (var->hor_is_door)
			mlx->hit_door = HIT_DOOR;
		else
			mlx->hit_door = 0;
		free(ray_cast);
		return (0);
	}
	else
	{
		free_game_data(mlx);
		free(ray_cast);
		write(2, "An error has occurred!\n", 23);
		exit(1);
	}
}

static int	ray_casting3(t_mlx *mlx, t_ray_cast *ray_cast, t_var *var)
{
	if (ray_cast->hor_ray > ray_cast->ver_ray)
	{
		var->x = ray_cast->x_ver;
		var->y = ray_cast->y_ver;
		mlx->wall->wall_orientation = VERTICAL;
		if (var->ver_is_door)
			mlx->hit_door = HIT_DOOR;
		else
			mlx->hit_door = 0 ;
		return (free(ray_cast), 0);
	}
	else if (ray_cast->hor_ray < ray_cast->ver_ray)
	{
		var->x = ray_cast->x_hor;
		var->y = ray_cast->y_hor;
		mlx->wall->wall_orientation = HORZIONTAL;
		if (var->hor_is_door)
			mlx->hit_door = HIT_DOOR;
		else
			mlx->hit_door = 0;
		return (free(ray_cast), 0);
	}
	else
		return (ray_casting4(mlx, ray_cast, var));
}

static int	ray_casting2(t_mlx *mlx, t_ray_cast *ray_cast, t_var *var)
{
	if ((ray_cast->x_hor == -1 && ray_cast->y_hor == -1))
	{
		var->x = ray_cast->x_ver;
		var->y = ray_cast->y_ver;
		mlx->wall->wall_orientation = VERTICAL;
		if (var->ver_is_door)
			mlx->hit_door = HIT_DOOR ;
		else
			mlx->hit_door = 0;
		return (free(ray_cast), 0);
	}
	else if (ray_cast->x_ver == -1 && ray_cast->y_ver == -1)
	{
		var->x = ray_cast->x_hor;
		var->y = ray_cast->y_hor;
		mlx->wall->wall_orientation = HORZIONTAL;
		if (var->hor_is_door)
			mlx->hit_door = HIT_DOOR;
		else
			mlx->hit_door = 0;
		return (free(ray_cast), 0);
	}
	else
		return (ray_casting3(mlx, ray_cast, var));
}

void	ray_casting(t_mlx *mlx, double angle, double *x, double *y)
{
	t_ray_cast	*ray_cast;
	t_var		var;

	(1) && (var.hor_is_door = 0, var.ver_is_door = 0);
	var.angle = angle;
	ray_cast = malloc(sizeof(t_ray_cast));
	if (!ray_cast)
	{
		free_game_data(mlx);
		perror("malloc");
		exit(1);
	}
	find_horizontal_hit(mlx, &var, &ray_cast->x_hor, &ray_cast->y_hor);
	find_vertical_hit(mlx, &var, &ray_cast->x_ver, &ray_cast->y_ver);
	ray_cast->hor_dx = ray_cast->x_hor - mlx->player->x;
	ray_cast->hor_dy = ray_cast->y_hor - mlx->player->y;
	ray_cast->hor_dr = sqrt(pow(ray_cast->hor_dx, 2)
			+ pow(ray_cast->hor_dy, 2));
	ray_cast->ver_dx = ray_cast->x_ver - mlx->player->x;
	ray_cast->ver_dy = ray_cast->y_ver - mlx->player->y;
	ray_cast->ver_dr = sqrt(pow(ray_cast->ver_dx, 2)
			+ pow(ray_cast->ver_dy, 2));
	ray_cast->hor_ray = ray_cast->hor_dr;
	ray_cast->ver_ray = ray_cast->ver_dr;
	(1) && (ray_casting2(mlx, ray_cast, &var), *x = var.x, *y = var.y);
}
