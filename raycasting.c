/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 14:39:02 by monabati          #+#    #+#             */
/*   Updated: 2025/09/10 11:25:09 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	ray_casting(t_mlx *mlx, double angle, double *x, double *y)
{
	t_ray_cast	*ray_cast;

	ray_cast = malloc(sizeof(t_ray_cast));
	if (!ray_cast)
	{
		free_game_data(mlx);
		perror("malloc");
		exit(1);
	}
	// get_ray_values(mlx, ray_cast, angle);
	find_horizontal_hit(mlx, angle, &ray_cast->x_hor, &ray_cast->y_hor);
	find_vertical_hit(mlx, angle, &ray_cast->x_ver, &ray_cast->y_ver);

	ray_cast->hor_dx = ray_cast->x_hor - mlx->player->x;
	ray_cast->hor_dy = ray_cast->y_hor - mlx->player->y;
	ray_cast->hor_dr = sqrt(pow(ray_cast->hor_dx, 2) + pow(ray_cast->hor_dy, 2));

	ray_cast->ver_dx = ray_cast->x_ver - mlx->player->x;
	ray_cast->ver_dy = ray_cast->y_ver - mlx->player->y;
	ray_cast->ver_dr = sqrt(pow(ray_cast->ver_dx, 2) + pow(ray_cast->ver_dy, 2));

	ray_cast->hor_ray = ray_cast->hor_dr;
	ray_cast->ver_ray = ray_cast->ver_dr;
	
	// compare_value(mlx, ray_cast, x, y);
	if (ray_cast->x_hor == -1 && ray_cast->y_hor == -1)
	{
		*x = ray_cast->x_ver;
		*y = ray_cast->y_ver;
		mlx->wall->wall_orientation = VERTICAL;
		free(ray_cast);
		
		return ;
	}
	else if (ray_cast->x_ver == -1 && ray_cast->y_ver == -1)
	{
		*x = ray_cast->x_hor;
		*y = ray_cast->y_hor;
		mlx->wall->wall_orientation = HORZIONTAL;
		free(ray_cast);
		return ;
	}
	else if (ray_cast->hor_ray > ray_cast->ver_ray)
	{
		*x = ray_cast->x_ver;
		*y = ray_cast->y_ver;
		mlx->wall->wall_orientation = VERTICAL;
		free(ray_cast);
		return ;
	}
	else if (ray_cast->hor_ray < ray_cast->ver_ray)
	{
		*x = ray_cast->x_hor;
		*y = ray_cast->y_hor;
		mlx->wall->wall_orientation = HORZIONTAL;
		free(ray_cast);
		return ;
	}
	else if (ray_cast->hor_ray == ray_cast->ver_ray)
	{
		*x = ray_cast->x_hor;
		*y = ray_cast->y_hor;
		mlx->wall->wall_orientation = HORZIONTAL;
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
