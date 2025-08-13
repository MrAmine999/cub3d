/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main2.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 10:23:04 by monabati          #+#    #+#             */
/*   Updated: 2025/08/13 10:41:54 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int x = SCR_WIDTH / 2;
int y = SCR_HEIGHT / 2;
double rotation = 1.5707963268; //0 hozitan in rghit | 1.57 vertical up | PI horizontal rghith | 4.72 vertical down
// double rotation_angele = M_PI / 2;

char **mini_parsing(char *map_name)
{
	char *map_pre;
	char *map_pretmp;
	char *map_tmp;
	char **map;
	int map_fd;

	map_fd = open(map_name, O_RDONLY);
	if (map_fd == -1)
		return (perror(""), NULL);

	map_pre = ft_strdup("");
	map_tmp = get_next_line(map_fd);
	while(map_tmp)
	{
		map_pretmp = map_pre;
		map_pre = ft_strjoin(map_pre, map_tmp);
		free(map_tmp);
		free(map_pretmp);
		map_tmp = get_next_line(map_fd);
	}
	close(map_fd);
	map = ft_split(map_pre, '\n');
	free(map_pre);
	return (map);
}

void	f()
{
	system("leaks cub3D");
}

// void draw_line(void *mlx, void *win, int x0, int y0, int x1, int y1, int color)
// {
//     int steps;
//     float dx = x1 - x0;
//     float dy = y1 - y0;
//     float x = x0;
//     float y = y0;

//     if (fabs(dx) > fabs(dy))
//         steps = fabs(dx);
//     else
//         steps = fabs(dy);


//     dx = dx / steps;
//     dy = dy / steps;

//     int i = 0;
//     while(i <= steps)
//     {
//         mlx_pixel_put(mlx, win, round(x), round(y), color);
//         x += dx;
//         y += dy;
//         i++;
//     }
// }

// int draw_circle(t_data *data)
// {
// 	// (void)data;
// 	int radius = 6;
// 	mlx_clear_window(data->mlx, data->win);
// 	for (int y1 = -radius; y1 <= radius; y1++)
// 	{
// 		for (int x1 = -radius; x1 <= radius; x1++)
// 		{
// 			if (x1 * x1 + y1 * y1 <= radius * radius)
// 			{
// 				if (!(x1+x < 0) || !(y1+y < 0) || (x1 > SCR_WIDTH) || (y1 > SCR_HEIGHT))
// 				{
// 					mlx_pixel_put(data->mlx, data->win, x1+x, y1+y, 0x00ff00);
// 				}
					
// 			}
// 		}
// 	}
// 	//for line direction
// 	draw_line(data->mlx, data->win, x, y, x + sin(rotation_angele + rotation) * 100, y + cos(rotation_angele + rotation) * 100, 0xFF0000);
	
// 	printf("x = %d  y = %d  rotation = %f\n", x, y, rotation);
// 	return 0;
// }

int	key_hook(int keycode, t_data *data)
{
	(void)data;
	if (keycode == ESC_KEY)
	{
		// mlx_destroy_window(data->mlx, data->win);
		exit(0);
	}

	if (keycode == W_KEY)
		y -= MVT_SPD;
	if (keycode == S_KEY)
		y += MVT_SPD;
	if (keycode == A_KEY)
		x -= MVT_SPD;
	if (keycode == D_KEY)
		x += MVT_SPD;
	if (keycode == LEFT_ARROW)
		rotation -= 0.1;
	if (keycode == RIGHT_ARROW)
		rotation += 0.1;
	if (keycode == UP_ARROW)
		rotation = 0;
	// printf("Hello from key_hook! %d\n", keycode);
	return (0);
}

int scene(t_data *data)
{
	t_circle circle;
	circle.x = x;
	circle.y = y;
	circle.radius = 10;

	t_line line;
	line.x_start = x;
	line.y_start = y;
	line.x_finish = x + cos(ROTATION_ANG * rotation) * 100;
	line.y_finish = y + sin(ROTATION_ANG * rotation) * 100;
	
	mlx_clear_window(data->mlx, data->win);

	// int i = 0;
	// int j;
	// while(data->map[i])
	// {
	// 	j = 0;
	// 	while(data->map[i][j])
	// 	{
	// 		if (data->map[i][j] == 'N')
			
	// 	}
	// 	i++;
	// }
	draw_circle(data, circle, 0x00FF00);
	draw_line(data, line, 0xFF0000);
	
	// int i = 0;
	// double rays = 0;
	// while(i < SCR_WIDTH / 2)
	// {
	// 	rays += 0.17;
	// 	line.x_finish = x + cos(ROTATION_ANG * (rotation + rays)) * 100;
	// 	line.y_finish = y + sin(ROTATION_ANG * (rotation + rays)) * 100;
	// 	draw_line(data, line, 0x0000FF);
	// 	i++;
	// }
	
	printf("%f %f\n", rotation, floor(rotation));
	usleep(2000);
	return 0;
}

int	main(int ac, char **av)
{
	// atexit(f);
	(void)av;
	if (ac != 2)
		return (write(2, "map needed!\n", 12), 1);
	
	t_data *data = malloc(sizeof(t_data));

	data->mlx = mlx_init();
	data->win = mlx_new_window(data->mlx, SCR_WIDTH, SCR_HEIGHT, "cub3D");
	data->map = mini_parsing(av[1]);

	// for (int i = 0; data->map[i]; i++)
	// 	printf("%s\n", data->map[i]);

	// for (int i = 0; data->map[i]; i++)
	// 	free(data->map[i]);
	// free(data->map);
	// free(data);
	// draw_circle(data);
	mlx_hook(data->win, 2, 1L << 0, key_hook, &data);
	// mlx_key_hook(data->win, key_hook, data);
	mlx_loop_hook(data->mlx, scene, data);
	mlx_loop(data->mlx);
}
