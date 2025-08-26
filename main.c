/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 09:57:23 by monabati          #+#    #+#             */
/*   Updated: 2025/08/25 22:55:56 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

//normalize deg
double normalize_deg(double angle)
{
    angle = fmod(angle, 360.0);
    if (angle < 0)
        angle += 360.0;
    return angle;
}

double normalize_rad(double angle)
{
    angle = fmod(angle, 2.0 * M_PI);
    if (angle < 0)
        angle += 2.0 * M_PI;
    return angle;
}

int	key_hook(int keycode, t_mlx *data)
{
	if (keycode == ESC_KEY)
	{
		// mlx_destroy_image(data->mlx, data->img->img);
		mlx_destroy_window(data->mlx, data->win);
		if (IS_LINUX)
			mlx_destroy_display(data->mlx);
		free_data(data);
		exit(0);
	}



	int x = (int)floor(data->player->x / TILE_SIZE);
	int y = (int)floor(data->player->y / TILE_SIZE);
	if (keycode == W_KEY && data->map[(int)floor((data->player->y - MVT_SPD) / TILE_SIZE)][x] != '1')
	{
		data->player->y -= MVT_SPD;
	}
	if (keycode == S_KEY && data->map[(int)floor((data->player->y + MVT_SPD) / TILE_SIZE)][x] != '1')
	{
		data->player->y += MVT_SPD;
	}
	if (keycode == A_KEY && data->map[y][(int)floor((data->player->x - MVT_SPD) / TILE_SIZE)] == '0')
	{
		data->player->x -= MVT_SPD;
	}
	if (keycode == D_KEY && data->map[y][(int)floor((data->player->x + MVT_SPD) / TILE_SIZE)] == '0')
	{
		data->player->x += MVT_SPD;
	}
	if (keycode == LEFT_ARROW)
		data->player->rotation = normalize_rad(data->player->rotation - deg_to_rad(ROT_ANG));
	if (keycode == RIGHT_ARROW)
		data->player->rotation = normalize_rad(data->player->rotation + deg_to_rad(ROT_ANG));
	if (keycode == UP_ARROW)
		data->player->rotation = 0;

	
	return (0);
}

void find_horizontal_inter(t_mlx *mlx, int *x, int *y)
{
	double y_intercept;
	double x_intercept;


	if (sin(mlx->player->rotation) < 0)
	{
		printf("1\n");
		y_intercept = floor(mlx->player->y / TILE_SIZE) * TILE_SIZE - 1e-6;
	}
	else if (sin(mlx->player->rotation) > 0)
	{
		printf("2\n");
		y_intercept = floor(mlx->player->y / TILE_SIZE) * TILE_SIZE + TILE_SIZE;
	}
	else
		y_intercept = -1;

	if (fabs(tan(mlx->player->rotation)) > 1e-6)
		x_intercept = mlx->player->x + (y_intercept - mlx->player->y) / tan(mlx->player->rotation);
	else
		x_intercept = -1;
	
	if (x_intercept < 0 || x_intercept > mlx->map_x_max * TILE_SIZE)
		x_intercept = -1;
	else
	{
		int x1 = (int) x_intercept;
		int y1 = (int) y_intercept;
		if (x1 / TILE_SIZE <= mlx->map_x_max && y1 / TILE_SIZE <= mlx->map_y_max)
		{
			if (mlx->map[y1 / TILE_SIZE][x1 / TILE_SIZE] == '1')
			{
				printf("\001\x1b[33m\002HITTT!!! in x = %d  y = %d\n\001\x1b[0m\002", x1 / TILE_SIZE, y1 / TILE_SIZE);
			}
			printf("map == %c\n", mlx->map[y1 / TILE_SIZE][x1 / TILE_SIZE]);
		}
		printf("x = %d  y = %d\n", x1 / TILE_SIZE, y1 / TILE_SIZE);
	}

	
	int y_step;
	int x_step;
	
	if (sin(mlx->player->rotation) < 0)
		y_step = -TILE_SIZE;
	else
		y_step = TILE_SIZE;
	
	x_step = TILE_SIZE / tan(mlx->player->rotation);
	
	printf("x_step %d  y_step %d\n", x_step/TILE_SIZE, y_step/TILE_SIZE);
	
	*x = (int)x_intercept;
	*y = (int)y_intercept;
	printf("find_horizontal_inter   x = %f | y = %f\n", x_intercept, y_intercept);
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

	for(int i = 0; mlx->map[i]; i++)
	{
		for(int j = 0; mlx->map[i][j]; j++)
		{
			sq.x = j * TILE_SIZE;
			sq.y = i * TILE_SIZE;
			draw_empty_square(mlx->img, sq, 0xFFFFFF);
		}
	}
	
	// t_line ln;

	// ln.x_start = mlx->player->x;
	// ln.y_start = mlx->player->y;
	// ln.x_finish = mlx->player->x + cos(mlx->player->rotation) * 100;
	// ln.y_finish = mlx->player->y + sin(mlx->player->rotation) * 100;

	t_circle cr;
	
	cr.x = mlx->player->x;
	cr.y = mlx->player->y;
	cr.radius = 3;
	
	
	draw_circle(mlx->img, cr, 0x00FF00);
	// draw_line(mlx->img, ln, 0xFF0000);

	
	// for (int i = -(FOV / 2); i <= FOV / 2; i++)
	// {
	// 	ln.x_finish = mlx->player->x + cos(mlx->player->rotation - deg_to_rad(i)) * 100;
	// 	ln.y_finish = mlx->player->y + sin(mlx->player->rotation - deg_to_rad(i)) * 100;
	// 	draw_line(mlx->img, ln, 0x0000FFFF);
	// 	// ln.x_finish = mlx->player->x + cos(mlx->player->rotation + deg_to_rad(i)) * 100;
	// 	// ln.y_finish = mlx->player->y + sin(mlx->player->rotation + deg_to_rad(i)) * 100;
	// 	// draw_line(mlx->img, ln, 0x0000FFFF);
	// }

	
	//this part from chatgpt ofc to calculate horizontal hit
	// double y_intercept;
	// double x_intercept;
	
	// t_line ln;
	
	// if (rad_to_deg(mlx->player->rotation) != 90 && rad_to_deg(mlx->player->rotation) != 270)
	// {
		
	// 	if (fabs(tan(mlx->player->rotation)) > 1e-6)
	// 	{
	// 		// Facing up
	// 		if (sin(mlx->player->rotation) < 0)
	// 		y_intercept = floor(mlx->player->y / TILE_SIZE) * TILE_SIZE;
	// 		// Facing down
	// 		else
	// 		y_intercept = floor(mlx->player->y / TILE_SIZE) * TILE_SIZE + TILE_SIZE;
			
	// 		x_intercept = mlx->player->x + (y_intercept - mlx->player->y) / tan(mlx->player->rotation);
	// 	}
	// 	else
	// 	{
	// 		//tmp handle for 0 && 180 degs
	// 		fprintf(stderr, "%f not defined!\n",rad_to_deg(mlx->player->rotation));
	// 		x_intercept = mlx->player->x + cos(mlx->player->rotation) * 100;
	// 		y_intercept = mlx->player->y + sin(mlx->player->rotation) * 100;
	// 	}

	// 	// finish here
	// }
	// else {
	// 	fprintf(stderr, "%f not defined!\n",rad_to_deg(mlx->player->rotation));
	// 	x_intercept = mlx->player->x + cos(mlx->player->rotation) * 100;
	// 	y_intercept = mlx->player->y + sin(mlx->player->rotation) * 100;
	// }
	
	
	// printf("%f   (x %f  |  y %f)\n", sin(mlx->player->rotation), x_intercept / TILE_SIZE, y_intercept / TILE_SIZE);
	
	// printf("%f  %f \n", rad_to_deg(mlx->player->rotation), tan(mlx->player->rotation));

	// printf("hit at (x= %f  |y= %f)\n", x_intercept, y_intercept);
	int x9,y9;
	find_horizontal_inter(mlx, &x9, &y9);
	if (x9 == -1 || y9 == -1)
	{
		x9 = mlx->player->x + cos(mlx->player->rotation) * 20;
		y9 = mlx->player->y + sin(mlx->player->rotation) * 20;
	}
	
	//this part suck
	// if (((int)floor(x_intercept / 32) <= mlx->map_x_max)
	// 	&& ((int)floor(x_intercept / 32) >= 0)
	// 	&& ((int)floor(y_intercept / 32) <= mlx->map_y_max)
	// 	&& ((int)floor(y_intercept / 32) >= 0))
	// {
	// 	printf("%c in range (x = %d y = %d)\n", mlx->map[(int)floor(x_intercept / 32)][(int)floor(y_intercept / 32)], (int)floor(x_intercept / 32), (int)floor(y_intercept / 32));
	// }
	// else
	// 	printf("%d %d\n", (int)floor(x_intercept), (int)floor(y_intercept));
	t_line ln;
	
	ln.x_start = mlx->player->x;
	ln.y_start = mlx->player->y;
	ln.x_finish = x9;
	ln.y_finish = y9;
	draw_line(mlx->img, ln, 0xFF0000);

	// printf("%f\n", rad_to_deg(mlx->player->rotation));
	// printf("%f  --> %f\n", rad_to_deg(mlx->player->rotation), normalize_deg(rad_to_deg(mlx->player->rotation)));
	
	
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