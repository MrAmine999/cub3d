/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_walls.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 15:21:14 by monabati          #+#    #+#             */
/*   Updated: 2025/09/10 21:53:28 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	render_walls(t_mlx *mlx)
{
	t_render_walls	*rend_wall;
	int				src_colunm;
	int				ceiling;
	int				wall;
	int				floor;

	rend_wall = malloc(sizeof(t_render_walls));
	if (!rend_wall)
	{
		free_game_data(mlx);
		perror("malloc");
		exit(1);
	}

	rend_wall->rays_angle = normalize_rad(mlx->player->rotation - deg_to_rad(FOV / 2));
	rend_wall->rot_angl = deg_to_rad((double)FOV / SCR_WIDTH);
	rend_wall->dis_proj_plan = (SCR_WIDTH / 2) / tan(deg_to_rad(FOV / 2));

	src_colunm = 0;
	while (src_colunm < SCR_WIDTH)
	{
		ray_casting(mlx, rend_wall->rays_angle, &rend_wall->ray_x, &rend_wall->ray_y);

		rend_wall->ray_distance = sqrt(pow(rend_wall->ray_x - mlx->player->x, 2) + pow(rend_wall->ray_y - mlx->player->y, 2));

		rend_wall->corrected_ray_dis = rend_wall->ray_distance * cos(rend_wall->rays_angle - mlx->player->rotation);

		rend_wall->wall_height = (TILE_SIZE / rend_wall->corrected_ray_dis) * rend_wall->dis_proj_plan;

		rend_wall->wall_top = (SCR_HEIGHT / 2) - (rend_wall->wall_height / 2);
		rend_wall->wall_bottom = (SCR_HEIGHT / 2) + (rend_wall->wall_height / 2);

		if (rend_wall->wall_top < 0)
			rend_wall->wall_top = 0;
		if (rend_wall->wall_bottom > SCR_HEIGHT)
			rend_wall->wall_bottom = SCR_HEIGHT;

		ceiling = 0;
		floor = rend_wall->wall_bottom;
		wall = rend_wall->wall_top;

		while (ceiling < rend_wall->wall_top)
			my_mlx_pixel_put(mlx->img, src_colunm, ceiling++, 0x858585);

		while (wall < rend_wall->wall_bottom)
			my_mlx_pixel_put(mlx->img, src_colunm, wall++, 0xFFEE8C);

		while (floor <= SCR_HEIGHT)
			my_mlx_pixel_put(mlx->img, src_colunm, floor++, 0x444444);

		rend_wall->rays_angle = normalize_rad(rend_wall->rays_angle + rend_wall->rot_angl);
		src_colunm++;
	}
	free(rend_wall);
}

//norm fixed

// static void	render_walls2(t_mlx *mlx, t_render_walls *rend_wall)
// {
// 	ray_casting(mlx, rend_wall->rays_angle, &rend_wall->ray_x,
// 		&rend_wall->ray_y);
// 	rend_wall->ray_distance = sqrt(pow(rend_wall->ray_x - mlx->player->x, 2)
// 			+ pow(rend_wall->ray_y - mlx->player->y, 2));
// 	rend_wall->corrected_ray_dis = rend_wall->ray_distance
// 		* cos(rend_wall->rays_angle - mlx->player->rotation);
// 	rend_wall->wall_height = (TILE_SIZE / rend_wall->corrected_ray_dis)
// 		* rend_wall->dis_proj_plan;
// 	rend_wall->wall_top = (SCR_HEIGHT / 2) - (rend_wall->wall_height / 2);
// 	rend_wall->wall_bottom = (SCR_HEIGHT / 2) + (rend_wall->wall_height / 2);
// 	if (rend_wall->wall_top < 0)
// 		rend_wall->wall_top = 0;
// 	if (rend_wall->wall_bottom > SCR_HEIGHT)
// 		rend_wall->wall_bottom = SCR_HEIGHT;
// }

// static t_render_walls	*render_walls1(t_mlx *mlx)
// {
// 	t_render_walls	*rend_wall;

// 	rend_wall = malloc(sizeof(t_render_walls));
// 	if (!rend_wall)
// 	{
// 		free_game_data(mlx);
// 		perror("malloc");
// 		exit(1);
// 	}
// 	rend_wall->rays_angle = normalize_rad(mlx->player->rotation
// 			- deg_to_rad(FOV / 2));
// 	rend_wall->rot_angl = deg_to_rad((double)FOV / SCR_WIDTH);
// 	rend_wall->dis_proj_plan = (SCR_WIDTH / 2) / tan(deg_to_rad(FOV / 2));
// 	return (rend_wall);
// }

// void	render_walls(t_mlx *mlx)
// {
// 	t_render_walls	*rend_wall;
// 	int				src_colunm;
// 	int				ceiling;
// 	int				wall;
// 	int				floor;

// 	rend_wall = render_walls1(mlx);
// 	src_colunm = 0;
// 	while (src_colunm < SCR_WIDTH)
// 	{
// 		render_walls2(mlx, rend_wall);
// 		ceiling = 0;
// 		floor = rend_wall->wall_bottom;
// 		wall = rend_wall->wall_top;
// 		while (ceiling < rend_wall->wall_top)
// 			my_mlx_pixel_put(mlx->img, src_colunm, ceiling++, 0x858585);
// 		while (wall < rend_wall->wall_bottom)
// 			my_mlx_pixel_put(mlx->img, src_colunm, wall++, 0xFFEE8C);
// 		while (floor <= SCR_HEIGHT)
// 			my_mlx_pixel_put(mlx->img, src_colunm, floor++, 0x444444);
// 		rend_wall->rays_angle = normalize_rad(rend_wall->rays_angle
// 				+ rend_wall->rot_angl);
// 		src_colunm++;
// 	}
// 	free(rend_wall);
// }
