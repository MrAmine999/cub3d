/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/30 10:24:45 by monabati          #+#    #+#             */
/*   Updated: 2025/08/01 14:41:42 by monabati         ###   ########.fr       */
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

void f()
{
	system("leaks cub3D");
}

int main(int ac, char **av)
{
	atexit(f);
	// char **map;
	(void)ac, (void)av;
	// map = mini_parsing(av[1]);

	mlx_t *mlx = mlx_init(420, 420 , "test", 0);
    mlx_loop(mlx);

	// mlx_terminate(mlx);

	// for (int i = 0; map[i]; i++)
	// 	free(map[i]);
	// free(map);
	
	return 0;
}
