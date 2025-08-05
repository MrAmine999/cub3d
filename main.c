/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/30 10:24:45 by monabati          #+#    #+#             */
/*   Updated: 2025/08/05 13:17:23 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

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

// void f()
// {
// 	system("leaks cub3D");
// }

// void key_hook(struct mlx_key_data key_data, void* param)
// {
//     printf("yes\n");
// }

// int main(int ac, char **av)
// {
// 	// atexit(f);
// 	// char **map;
// 	(void)ac, (void)av;
// 	// map = mini_parsing(av[1]);

// 	mlx_t *mlx = mlx_init(420, 420 , "test", 0);
// 	mlx_key_hook(mlx, key_hook, NULL);
//     mlx_loop(mlx);
	

// 	// mlx_terminate(mlx);

// 	// for (int i = 0; map[i]; i++)
// 	// 	free(map[i]);
// 	// free(map);
	
// 	return 0;
// }

// #include <MLX42/MLX42.h>

// void key_hook(struct mlx_key_data key_data, void* param)
// {
//     // Your key handling logic here
//     if (key_data.key == MLX_KEY_ESCAPE)
//         mlx_close_window((mlx_t*)param);
// 	else
// 		printf("key = %d  |  action = %d  |  os_key = %d  |  midifier = %d\n", key_data.key, key_data.action, key_data.os_key, key_data.modifier);
// }

void f()
{
	system("leaks cub3D");
}

// int main(void)
// {
// 	atexit(f);
//     mlx_t *mlx = mlx_init(420, 420 , "test", 0);
//     mlx_key_hook(mlx, key_hook, mlx);  // Pass mlx as parameter if needed
// 	// for(int i = 0; i < 420; i++)
// 	// {
// 	// 	for(int j = 0; j < 420; j++)
// 	// 		mlx_put_pixel(mlx, i, j, 000);	
// 	// }
//     mlx_loop(mlx);
// 	mlx_terminate(mlx);
//     return 0;
// }

int	key_hook(int keycode, t_data *data)
{
	// (void)data;
	if (keycode == ESC_KEY)
	{
		mlx_destroy_window(data->mlx, data->win);
		exit(0);
	}

	printf("Hello from key_hook! %d\n", keycode);
	return (0);
}

int	mouse_hook(int mousecode, t_data *data)
{
	(void)data;
	printf("Hello from key_hook! %d\n", mousecode);
	return (0);
}

int func(t_data data)
{

	for(int i = 0; i <= 16777215; i++)
	{
		for(int x = 0; x <= 1080; x++)
		{
			for(int j = 0; j <= 420; j++)
			{
				mlx_pixel_put(data.mlx, data.win, x, j, i);
				
			}
		}
		
	}
	return 0;
}

void draw_filled_rect(void *mlx, void *win, int x, int y, int width, int height, int color)
{
	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			mlx_pixel_put(mlx, win, x + j, y + i, color);
		}
	}
}


void draw_circle(void *mlx, void *win, int cx, int cy, int radius, int color)
{
	for (int y = -radius; y <= radius; y++)
	{
		for (int x = -radius; x <= radius; x++)
		{
			if (x * x + y * y <= radius * radius)
				mlx_pixel_put(mlx, win, cx + x, cy + y, color);
		}
	}
}

void draw_square(char **map, t_data *data, int map_big)
{
	int i = 0;
	int j = 0;
	
	while(map[i])
		printf("%s\n", map[i++]);
	i = 0;
	while(map[i])
	{
		j = 0;
		while(map[i][j])
		{
			if (map[i][j] == '1')
			{
				
				for(int i1 = i*map_big; i1 < (i*map_big)+map_big; i1++)
				{
					for(int j1 = j*map_big; j1 < (j*map_big)+map_big; j1++)	
						mlx_pixel_put(data->mlx, data->win, j1, i1, 0x00ffffff);
				}
				
			}
			if (map[i][j] == 'N')
			{
				draw_circle(data->mlx, data->win, j*map_big, i*map_big, 4, 0x00ff0000);
				// draw_filled_rect(data->mlx, data->win, j*map_big, i*map_big, 5, 5, 0x00ff0000);
				mlx_pixel_put(data->mlx, data->win, j*map_big, i*map_big, 0x00ffff00);
			}
			j++;
		}
		i++;
	}
}

int main(int ac, char **av)
{
	// atexit(f);
	// (void)ac, (void)av;
	if (ac < 2)
	{
		printf("map needed\n");
		exit(1);
	}
	t_data data;

	data.mlx = mlx_init();
	data.win = mlx_new_window(data.mlx, 1920, 1080, "test");
	
	
	char **map = mini_parsing(av[1]);
	

	draw_square(map, &data, 32);
	// for(int x = 0; x <= 1080; x++)
	// {
	// 	for(int j = 0; j <= 420; j++)
	// 	{
	// 		mlx_pixel_put(data.mlx, data.win, x, j, 16777215);
			
	// 	}
	// }
	mlx_key_hook(data.win, key_hook, &data);
	mlx_mouse_hook(data.win, mouse_hook, &data);
	// mlx_hook()
	// mlx_loop_hook(data.mlx, func, &data);
	mlx_loop(data.mlx);

}