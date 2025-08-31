/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 16:11:23 by monabati          #+#    #+#             */
/*   Updated: 2025/08/31 22:13:31 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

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
	
	while (i < SCR_WIDTH)
	{
		ray_casting(mlx, rays_angle, &line.x_finish, &line.y_finish);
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

    //draw grid (empty square!)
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

	// t_line ln;
	// ln.x_start = mlx->player->x;
	// ln.y_start = mlx->player->y;

	
	// for(double f = -FOV/2; f <= 0; f += 0.1)
	// {
	// 	ray_casting(mlx, mlx->player->rotation + deg_to_rad(f), &ln.x_finish, &ln.y_finish);
	// 	draw_line(mlx->img, ln, 0xFF0000);

	// 	ray_casting(mlx, mlx->player->rotation - deg_to_rad(f), &ln.x_finish, &ln.y_finish);
	// 	draw_line(mlx->img, ln, 0xFF0000);
	// }

	// double startt = mlx->player->rotation - deg_to_rad(FOV / 2);
	// double rot_ang = deg_to_rad((double)FOV/SCR_WIDTH);
	// int xx=0;
	// while(xx < SCR_WIDTH)
	// {
	// 	ray_casting(mlx, startt, &ln.x_finish, &ln.y_finish);
	// 	draw_line(mlx->img, ln, 0xFF0000);
	// 	startt += rot_ang;
	// 	xx++;
	// }
	
	// printf("%f\n", deg_to_rad(tmp));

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
