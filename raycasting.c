/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 14:39:02 by monabati          #+#    #+#             */
/*   Updated: 2025/09/03 11:06:00 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	get_ray_values(t_mlx *mlx, t_ray_cast *ray_cast, double angle)
{
	find_horizontal_hit(mlx, angle, &ray_cast->x_hor, &ray_cast->y_hor);
	find_vertical_hit(mlx, angle, &ray_cast->x_ver, &ray_cast->y_ver);

	ray_cast->hor_dx = ray_cast->x_hor - mlx->player->x;
	ray_cast->hor_dy = ray_cast->y_hor - mlx->player->y;
	ray_cast->hor_dr = sqrt(pow(ray_cast->hor_dx, 2)
			+ pow(ray_cast->hor_dy, 2));

	ray_cast->ver_dx = ray_cast->x_ver - mlx->player->x;
	ray_cast->ver_dy = ray_cast->y_ver - mlx->player->y;
	ray_cast->ver_dr = sqrt(pow(ray_cast->ver_dx, 2)
			+ pow(ray_cast->ver_dy, 2));

	ray_cast->hor_ray = (int)ray_cast->hor_dr;
	ray_cast->ver_ray = (int)ray_cast->ver_dr;
}

static void	compare_value2(t_mlx *mlx, t_ray_cast *ray_cast, int *x, int *y)
{
	if (ray_cast->hor_ray < ray_cast->ver_ray)
	{
		*x = ray_cast->x_hor;
		*y = ray_cast->y_hor;
		free(ray_cast);
		return ;
	}
	else if (ray_cast->hor_ray == ray_cast->ver_ray)
	{
		*x = ray_cast->x_ver;
		*y = ray_cast->y_ver;
		free(ray_cast);
		return ;
	}
	else
	{
		free_game_data(mlx);
		free(ray_cast);
		write(2, "An error has occurred!\n", 23);
		exit(1);
	}
}

static void	compare_value(t_mlx *mlx, t_ray_cast *ray_cast, int *x, int *y)
{
	if (ray_cast->x_hor == -1 && ray_cast->y_hor == -1)
	{
		*x = ray_cast->x_ver;
		*y = ray_cast->y_ver;
		free(ray_cast);
		return ;
	}
	else if (ray_cast->x_ver == -1 && ray_cast->y_ver == -1)
	{
		*x = ray_cast->x_hor;
		*y = ray_cast->y_hor;
		free(ray_cast);
		return ;
	}
	else if (ray_cast->hor_ray > ray_cast->ver_ray)
	{
		*x = ray_cast->x_ver;
		*y = ray_cast->y_ver;
		free(ray_cast);
		return ;
	}
	else
		compare_value2(mlx, ray_cast, x, y);
}

void	ray_casting(t_mlx *mlx, double angle, int *x, int *y)
{
	t_ray_cast	*ray_cast;

	ray_cast = malloc(sizeof(t_ray_cast));
	if (!ray_cast)
	{
		free_game_data(mlx);
		perror("malloc");
		exit(1);
	}
	get_ray_values(mlx, ray_cast, angle);
	compare_value(mlx, ray_cast, x, y);
}
