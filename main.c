/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 16:11:23 by monabati          #+#    #+#             */
/*   Updated: 2025/09/03 17:51:38 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

double ray_distance(t_mlx *mlx, double x_end, double y_end)
{
	double dx = mlx->player->x - x_end;
	double dy = mlx->player->y - y_end;

	double final_d = sqrt(pow(dx, 2) + pow(dy, 2));
	if (final_d >= 0 && final_d < MVT_SPD )
		return (10);

	return (final_d);
}

// void cast_rays(t_mlx *mlx)
// {
//     double rays_angle;
//     double rot_angl;
//     double dist_to_proj_plane;

//     // Projection plane distance
//     dist_to_proj_plane = SCR_WIDTH / (2 * tan(deg_to_rad(FOV / 2)));

//     // Start ray angle at left edge of FOV
//     rays_angle = normalize_rad(mlx->player->rotation - deg_to_rad(FOV / 2));

//     // Angle between rays
//     rot_angl = deg_to_rad((double)FOV / SCR_WIDTH);

//     for (int i = 0; i < SCR_WIDTH; i++)
//     {
//         int hit_x, hit_y;

//         // Cast the ray
//         ray_casting(mlx, rays_angle, &hit_x, &hit_y);

//         // Raw distance from player to wall
//         double wall_dist = sqrt(
//             (hit_x - mlx->player->x) * (hit_x - mlx->player->x) +
//             (hit_y - mlx->player->y) * (hit_y - mlx->player->y));

//         // Fisheye correction
//         double corrected_dist = wall_dist * cos(rays_angle - mlx->player->rotation);

//         // Projected wall height
//         double wall_height = (TILE_SIZE * dist_to_proj_plane) / corrected_dist;

//         int wall_top = (SCR_HEIGHT / 2) - (wall_height / 2);
//         int wall_bottom = (SCR_HEIGHT / 2) + (wall_height / 2);

//         // Clamp to screen
//         if (wall_top < 0) wall_top = 0;
//         if (wall_bottom > SCR_HEIGHT) wall_bottom = SCR_HEIGHT;

//         // Ceiling
//         // for (int y = 0; y < wall_top; y++)
//         //     my_mlx_pixel_put(mlx->img, i, y, 0x004400);

//         // Wall
//         for (int y = wall_top; y < wall_bottom; y++)
//             my_mlx_pixel_put(mlx->img, i, y, 0xFFFFFF);

//         // Floor
//         // for (int y = wall_bottom; y < SCR_HEIGHT; y++)
//         //     my_mlx_pixel_put(mlx->img, i, y, 0x550000);

//         // Next ray
//         rays_angle = normalize_rad(rays_angle + rot_angl);
//     }
// }

void	cast_rays(t_mlx *mlx)
{
	double rays_angle;//this for rays for start to end
	double rot_angl;//for rotation angle betwin rays
	int i;
	t_line line;

	line.x_start = mlx->player->x;
	line.y_start = mlx->player->y;

	rays_angle = normalize_rad(mlx->player->rotation - deg_to_rad(FOV / 2));
	rot_angl = deg_to_rad((double)FOV / SCR_WIDTH);
	i = 0;

	// double dist_to_proj_plane = SCR_WIDTH / (2 * tan(deg_to_rad(FOV / 2)));
	// double wall_dist;
	// double wall_height;

	while (i < SCR_WIDTH)
	{
		ray_casting(mlx, rays_angle, &line.x_finish, &line.y_finish);

		// wall_dist = ray_distance(mlx, line.x_finish, line.y_finish);
		// wall_height = (TILE_SIZE * dist_to_proj_plane) / wall_dist;
		
		// int wall_top = (SCR_HEIGHT / 2) - (wall_height / 2);
		// int wall_bottom = (SCR_HEIGHT / 2) + (wall_height / 2);
		
		// for (int y = wall_top; y < wall_bottom; y++)
		//     my_mlx_pixel_put(mlx->img, i, y, 0xFFFFFF);
		
		draw_line(mlx->img, line, 0xFF0000);
		rays_angle = normalize_rad(rays_angle + rot_angl);
		i++;
	}
}

int scene(t_mlx *mlx)
{
	mlx->img->img = mlx_new_image(mlx->mlx, SCR_WIDTH, SCR_HEIGHT);
	mlx->img->addr = mlx_get_data_addr(mlx->img->img, &mlx->img->bits_per_pixel, &mlx->img->line_length, &mlx->img->endian);
	if (!mlx->img->addr)
		exit(42);
	
	t_square sq;
	for(int i = 0; mlx->map[i]; i++)
	{
		for(int j = 0; mlx->map[i][j]; j++)
		{
			if (mlx->map[i][j] == '1')
			{
				sq.size = TILE_SIZE;
				sq.x = j * TILE_SIZE;
				sq.y = i * TILE_SIZE;
				draw_square(mlx->img, sq, 0xFFFFFF);
			}
		}
	}

    // draw grid (empty square!)
	// for(int i = 0; mlx->map[i]; i++)
	// {
	// 	for(int j = 0; mlx->map[i][j]; j++)
	// 	{
	// 		sq.x = j * TILE_SIZE;
	// 		sq.y = i * TILE_SIZE;
	// 		draw_empty_square(mlx->img, sq, 0xFFFFFF);
	// 	}
	// }


	t_circle cr;//player

	cr.x = mlx->player->x;
	cr.y = mlx->player->y;
	cr.radius = 3;
	draw_circle(mlx->img, cr, 0x00FF00);

	
	cast_rays(mlx);
	// printf("gg\n");

	// t_square sq;
	// for(int i = 0; mlx->map[i]; i++)
	// {
	// 	for(int j = 0; mlx->map[i][j]; j++)
	// 	{
	// 		if (mlx->map[i][j] == '1')
	// 		{
	// 			sq.size = TILE_SIZE;
	// 			sq.x = j * TILE_SIZE;
	// 			sq.y = i * TILE_SIZE;
	// 			draw_square(mlx->img, sq, 0x00FFFF);
	// 		}
	// 	}
	// }

	// cast_rays2(mlx);
	// t_line ln;
	// ln.x_start = mlx->player->x;
	// ln.y_start = mlx->player->y;
	// ln.x_finish = mlx->player->x + cos(mlx->player->rotation) * 100;
	// ln.y_finish = mlx->player->y + sin(mlx->player->rotation) * 100;

	// draw_line(mlx->img, ln, 0xFF0000);

	mlx_put_image_to_window(mlx->mlx, mlx->win, mlx->img->img, 0, 0);
	mlx_destroy_image(mlx->mlx, mlx->img->img);

	usleep(2000);
	return 0;
}

// void f()
// {
// 	system("leaks cub3D");
// }

int main(int ac, char **av)
{
	// atexit(f);
	t_mlx *mlx;

	if (ac != 2)
		return (write(2, "map needed!\n", 12), 1);

	mlx = mini_parsing(av[1]);
	
	mlx->mlx = mlx_init();
	if (!mlx->mlx)
	{
		// need to free data etc...
		exit(1);
	}
	mlx->win = mlx_new_window(mlx->mlx, SCR_WIDTH, SCR_HEIGHT, "cub3D");
	if (!mlx->win)
	{
		// need to free data etc...
		exit(1);
	}
	// printf("%f\n", round(1.5));
	mlx_hook(mlx->win, 2, 1L << 0, key_hook, mlx);
	mlx_loop_hook(mlx->mlx, scene, mlx);
	mlx_loop(mlx->mlx);
	
}
