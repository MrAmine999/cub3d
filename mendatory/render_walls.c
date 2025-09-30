/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_walls.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 15:21:14 by monabati          #+#    #+#             */
/*   Updated: 2025/09/30 18:27:33 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static t_render_walls	*initwalls_data(t_mlx *mlx)
{
	t_render_walls	*rend_wall;

	rend_wall = malloc(sizeof(t_render_walls));
	if (!rend_wall)
	{
		free_game_data(mlx);
		perror("malloc");
		exit(1);
	}
	rend_wall->img_x = 0;
	rend_wall->color = 0;
	rend_wall->rays_angle = normalize_rad(mlx->player->rotation
			- deg_to_rad(FOV / 2));
	rend_wall->rot_angl = deg_to_rad((double)FOV / SCR_WIDTH);
	rend_wall->dis_proj_plan = (SCR_WIDTH / 2) / tan(deg_to_rad(FOV / 2));
	if (uplode_all_textures(mlx))
	{
		free_game_data(mlx);
		perror("malloc");
		exit(1);
	}
	rend_wall->src_colunm = 0;
	return (rend_wall);
}

static void	calculate(t_mlx *mlx, t_render_walls *rend_wall)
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
	if (mlx->wall->wall_orientation == HORZIONTAL)
	{
		if (sin(rend_wall->rays_angle) < 0)
			rend_wall->info = mlx->wall->info_no;
		else
			rend_wall->info = mlx->wall->info_so;
	}
	else
	{
		if (cos(rend_wall->rays_angle) < 0)
			rend_wall->info = mlx->wall->info_we;
		else
			rend_wall->info = mlx->wall->info_ea;
	}
}

static void	calculate2(t_render_walls *rend_wall, t_img_info *info)
{
	rend_wall->tex_x = (rend_wall->img_x * info->weight_image);
	if (rend_wall->tex_x >= info->weight_image)
		rend_wall->tex_x = info->weight_image - 1;
	if (rend_wall->wall_bottom > SCR_HEIGHT)
		rend_wall->wall_bottom = SCR_HEIGHT;
	if (rend_wall->wall_top < 0)
		rend_wall->wall_top = 0;
	rend_wall->ceiling = 0;
	rend_wall->floor = rend_wall->wall_bottom;
	rend_wall->wall = rend_wall->wall_top;
}

static void	render(t_mlx *mlx, t_render_walls *rend_wall, t_img_info *info)
{
	while (rend_wall->ceiling < rend_wall->wall_top)
		my_mlx_pixel_put(mlx->img, rend_wall->src_colunm, rend_wall->ceiling++,
			mlx->color_data->color_ceiling);
	rend_wall->tex_step = (double)info->height_image / rend_wall->wall_height;
	rend_wall->tex_y = (rend_wall->wall_top - SCR_HEIGHT / 2
			+ rend_wall->wall_height / 2) * rend_wall->tex_step;
	while (rend_wall->wall < rend_wall->wall_bottom)
	{
		if (rend_wall->tex_y >= info->height_image)
			rend_wall->tex_y = info->height_image - 1;
		if (rend_wall->tex_y < 0)
			rend_wall->tex_y = 0;
		rend_wall->color = get_texture_pixel(info, rend_wall->tex_x,
				rend_wall->tex_y);
		my_mlx_pixel_put(mlx->img, rend_wall->src_colunm, rend_wall->wall,
			rend_wall->color);
		rend_wall->tex_y += rend_wall->tex_step;
		rend_wall->wall++;
	}
	while (rend_wall->floor < SCR_HEIGHT)
		my_mlx_pixel_put(mlx->img, rend_wall->src_colunm, rend_wall->floor++,
			mlx->color_data->color_floor);
	rend_wall->rays_angle = normalize_rad(rend_wall->rays_angle
			+ rend_wall->rot_angl);
	rend_wall->src_colunm++;
}

void	render_walls(t_mlx *mlx)
{
	t_render_walls	*rend_wall;

	rend_wall = initwalls_data(mlx);
	while (rend_wall->src_colunm < SCR_WIDTH)
	{
		calculate(mlx, rend_wall);
		calculat_img_x(&rend_wall->img_x, rend_wall,
			mlx->wall->wall_orientation);
		calculate2(rend_wall, rend_wall->info);
		render(mlx, rend_wall, rend_wall->info);
	}
	free(rend_wall);
}
