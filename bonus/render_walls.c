/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_walls.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 15:21:14 by monabati          #+#    #+#             */
/*   Updated: 2025/10/01 13:54:30 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static t_render_walls	*initwall_data(t_mlx *mlx)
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
	rend_wall->src_colunm = 0;
	return (rend_wall);
}

static void	render(t_mlx *mlx, t_render_walls *rend_wall)
{
	while (rend_wall->ceiling < rend_wall->wall_top)
		my_mlx_pixel_put(mlx->img, rend_wall->src_colunm, rend_wall->ceiling++,
			mlx->color_data->color_ceiling);
	rend_wall->tex_step = (double)rend_wall->info->height_image
		/ rend_wall->wall_height;
	rend_wall->tex_y = (rend_wall->wall_top - SCR_HEIGHT / 2
			+ rend_wall->wall_height / 2) * rend_wall->tex_step;
	while (rend_wall->wall < rend_wall->wall_bottom)
	{
		if (rend_wall->tex_y >= rend_wall->info->height_image)
			rend_wall->tex_y = rend_wall->info->height_image - 1;
		if (rend_wall->tex_y < 0)
			rend_wall->tex_y = 0;
		rend_wall->color = get_texture_pixel(rend_wall->info, rend_wall->tex_x,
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
}

void	render_walls(t_mlx *mlx)
{
	t_render_walls	*rend_wall;

	rend_wall = initwall_data(mlx);
	while (rend_wall->src_colunm < SCR_WIDTH)
	{
		calculate(mlx, rend_wall);
		calculate2(mlx, rend_wall);
		calculate3(mlx, rend_wall);
		render(mlx, rend_wall);
		rend_wall->src_colunm++;
	}
	free(rend_wall);
}
