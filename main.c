/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 09:57:23 by monabati          #+#    #+#             */
/*   Updated: 2025/08/19 18:24:35 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	key_hook(int keycode, t_mlx *data)
{
	(void)data;
	if (keycode == ESC_KEY)
	{
		// mlx_destroy_image(data->mlx, data->img->img);
		mlx_destroy_window(data->mlx, data->win);
		#ifdef __linux__
		mlx_destroy_display(data->mlx);
		#endif
		free_data(data);
		exit(0);
	}

// 	int map_x = (int)floor(data->player->x / 32);
// int map_y = (int)floor(data->player->y / 32);

// if (keycode == W_KEY && data->map[(int)floor((data->player->y - MVT_SPD) / 32)][map_x] != '1')
//     data->player->y -= MVT_SPD;

// if (keycode == S_KEY && data->map[(int)floor((data->player->y + MVT_SPD) / 32)][map_x] != '1')
//     data->player->y += MVT_SPD;

// if (keycode == A_KEY && data->map[map_y][(int)floor((data->player->x - MVT_SPD) / 32)] == '0')
//     data->player->x -= MVT_SPD;

// if (keycode == D_KEY && data->map[map_y][(int)floor((data->player->x + MVT_SPD) / 32)] == '0')
//     data->player->x += MVT_SPD;

	int x = (int)floor(data->player->x / 32);
	int y = (int)floor(data->player->y / 32);
	if (keycode == W_KEY && data->map[(int)floor((data->player->y - MVT_SPD) / 32)][x] != '1')
	{
		data->player->y -= MVT_SPD;
	}
	if (keycode == S_KEY && data->map[(int)floor((data->player->y + MVT_SPD) / 32)][x] != '1')
	{
		data->player->y += MVT_SPD;
	}
	if (keycode == A_KEY && data->map[y][(int)floor((data->player->x - MVT_SPD) / 32)] == '0')
	{
		data->player->x -= MVT_SPD;
	}
	if (keycode == D_KEY && data->map[y][(int)floor((data->player->x + MVT_SPD) / 32)] == '0')
	{
		data->player->x += MVT_SPD;
	}
	if (keycode == LEFT_ARROW)
		data->player->rotation -= deg_to_rad(10);
	if (keycode == RIGHT_ARROW)
		data->player->rotation += deg_to_rad(10);
	if (keycode == UP_ARROW)
		data->player->rotation = 0;

	// x = floor(data->player->x / 32);
	// y = floor(data->player->y / 32);
	// printf("x = %d y = %d   x= %d y= %d   '%c' %c\n", x, y, data->player->x, data->player->y, data->map[x][y], data->map[x][(int)floor((data->player->y + MVT_SPD) / 32)]);
	return (0);
}

int scene(t_mlx *mlx)
{
	mlx->img->img = mlx_new_image(mlx->mlx, SCR_WIDTH, SCR_HEIGHT);
	mlx->img->addr = mlx_get_data_addr(mlx->img->img, &mlx->img->bits_per_pixel, &mlx->img->line_length, &mlx->img->endian);
	if (!mlx->img->addr)
		exit(42);
	

	for(int i = 0; mlx->map[i]; i++)
	{
		for(int j = 0; mlx->map[i][j]; j++)
		{
			if (mlx->map[i][j] == '1')
			{
				t_square sq;

				sq.size = 32;
				sq.x = j * 32;
				sq.y = i * 32;
				draw_square(mlx->img, sq, 0xFFFFFF);
			}
		}
	}
	
	t_line ln;

	ln.x_start = mlx->player->x;
	ln.y_start = mlx->player->y;
	ln.x_finish = mlx->player->x + cos(mlx->player->rotation) * 100;
	ln.y_finish = mlx->player->y + sin(mlx->player->rotation) * 100;

	t_circle cr;
	
	cr.x = mlx->player->x;
	cr.y = mlx->player->y;
	cr.radius = 5;
	
	// printf("%d %d\n", cr.x, cr.y);
	draw_circle(mlx->img, cr, 0x00FF00);
	draw_line(mlx->img, ln, 0xFF0000);

	for (int i = 1; i <= 30; i++)
	{
		ln.x_finish = mlx->player->x + cos(mlx->player->rotation - deg_to_rad(i)) * 100;
		ln.y_finish = mlx->player->y + sin(mlx->player->rotation - deg_to_rad(i)) * 100;
		draw_line(mlx->img, ln, 0x0000FFFF);
		ln.x_finish = mlx->player->x + cos(mlx->player->rotation + deg_to_rad(i)) * 100;
		ln.y_finish = mlx->player->y + sin(mlx->player->rotation + deg_to_rad(i)) * 100;
		draw_line(mlx->img, ln, 0x0000FFFF);
	}

	// ln.x_finish = mlx->player->x + cos(mlx->player->rotation + deg_to_rad(30)) * 100;
	// ln.y_finish = mlx->player->y + sin(mlx->player->rotation + deg_to_rad(30)) * 100;
	// draw_line(mlx->img, ln, 0x0000FF);
	
	
	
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