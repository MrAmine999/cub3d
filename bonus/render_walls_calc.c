/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_walls_calc.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 13:39:33 by monabati          #+#    #+#             */
/*   Updated: 2025/10/01 13:57:46 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

void	calculate3(t_mlx *mlx, t_render_walls *rend_wall)
{
	calculat_img_x(&rend_wall->img_x, rend_wall, mlx->wall->wall_orientation);
	rend_wall->tex_x = (rend_wall->img_x * rend_wall->info->weight_image);
	if (rend_wall->tex_x >= rend_wall->info->weight_image)
		rend_wall->tex_x = rend_wall->info->weight_image - 1;
	if (rend_wall->wall_bottom > SCR_HEIGHT)
		rend_wall->wall_bottom = SCR_HEIGHT;
	if (rend_wall->wall_top < 0)
		rend_wall->wall_top = 0;
	rend_wall->ceiling = 0;
	rend_wall->floor = rend_wall->wall_bottom;
	rend_wall->wall = rend_wall->wall_top;
}

void	calculate2(t_mlx *mlx, t_render_walls *rend_wall)
{
	if (mlx->wall->wall_orientation == HORZIONTAL)
	{
		if (mlx->hit_door == HIT_DOOR)
			rend_wall->info = mlx->wall->info_door;
		else
		{
			if (sin(rend_wall->rays_angle) < 0)
				rend_wall->info = mlx->wall->info_no;
			else
				rend_wall->info = mlx->wall->info_so;
		}
	}
	else
	{
		if (mlx->hit_door == HIT_DOOR)
			rend_wall->info = mlx->wall->info_door;
		else
		{
			if (cos(rend_wall->rays_angle) < 0)
				rend_wall->info = mlx->wall->info_we;
			else
				rend_wall->info = mlx->wall->info_ea;
		}
	}
}

void	calculate(t_mlx *mlx, t_render_walls *rend_wall)
{
	ray_casting(mlx, rend_wall->rays_angle, &rend_wall->ray_x,
		&rend_wall->ray_y);
	rend_wall->ray_distance = sqrt(pow(rend_wall->ray_x - mlx->player->x, 2)
			+ pow(rend_wall->ray_y - mlx->player->y, 2));
	rend_wall->corrected_ray_dis = rend_wall->ray_distance
		* cos(rend_wall->rays_angle - mlx->player->rotation);
	rend_wall->wall_height = (TILE_SIZE / rend_wall->corrected_ray_dis)
		* rend_wall->dis_proj_plan;
	rend_wall->wall_top = (SCR_HEIGHT / 2) - (rend_wall->wall_height / 2);
	rend_wall->wall_bottom = (SCR_HEIGHT / 2) + (rend_wall->wall_height / 2);
}
