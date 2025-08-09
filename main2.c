/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main2.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 10:23:04 by monabati          #+#    #+#             */
/*   Updated: 2025/08/08 11:53:14 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int x = SCR_WIDTH / 2;
int y = SCR_HEIGHT / 2;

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

int draw_circle(t_data *data)
{
	// (void)data;
	int radius = 4;
	mlx_clear_window(data->mlx, data->win);
	for (int y1 = -radius; y1 <= radius; y1++)
	{
		for (int x1 = -radius; x1 <= radius; x1++)
		{
			if (x1 * x1 + y1 * y1 <= radius * radius)
			{
				if (!(x1+x < 0) || !(y1+y < 0) || (x1 > SCR_WIDTH) || (y1 > SCR_HEIGHT))
				{
					mlx_pixel_put(data->mlx, data->win, x1+x, y1+y, 0x00ff00);
				}
					
			}
		}
	}
	//for line direction
	for(int y2 = 0; y2 < 20; y2++)
	{
		mlx_pixel_put(data->mlx, data->win, x+y2, y, 0xff0000);
	}
	return 0;
}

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
	// printf("Hello from key_hook! %d\n", keycode);
	return (0);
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
	draw_circle(data);
	mlx_hook(data->win, 2, 1L << 0, key_hook, &data);
	// mlx_key_hook(data->win, key_hook, data);
	mlx_loop_hook(data->mlx, draw_circle, data);
	mlx_loop(data->mlx);
}
