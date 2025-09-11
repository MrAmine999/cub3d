/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   miniparsing.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 11:03:17 by monabati          #+#    #+#             */
/*   Updated: 2025/09/11 12:19:24 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

char **map_parsing(char *map_name)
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
	while (map_tmp)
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

t_mlx *mini_parsing(char *av)
{
	t_mlx *mlx;
	int i; //those for map to find player they are inversed because i will act as y axe 
	int j; // j act as x axe

	mlx = malloc(sizeof(t_mlx));
	if (!mlx)
		return (perror("malloc"), NULL);
	
	mlx->player = malloc(sizeof(t_player));
	if (!mlx->player)
		return (perror("malloc"), free(mlx), NULL);

	mlx->img = malloc(sizeof(t_img));
	if (!mlx->img)
		return (perror("malloc"), free(mlx->player), free(mlx), NULL);
	
	mlx->map = map_parsing(av);
	// to check after merge if failed!
	
	i = 0;
	while (mlx->map[i])
	{
		j = 0;
		while (mlx->map[i][j])
		{
			if (mlx->map[i][j] == 'E' || mlx->map[i][j] == 'S' || mlx->map[i][j] == 'W' || mlx->map[i][j] == 'N')
			{
				mlx->player->x = (j * TILE_SIZE) + TILE_SIZE / 2;
				mlx->player->y = (i * TILE_SIZE) + TILE_SIZE / 2;
				if (mlx->map[i][j] == 'E')
					mlx->player->rotation = deg_to_rad(0);
				else if (mlx->map[i][j] == 'S')
					mlx->player->rotation = deg_to_rad(90);
				else if (mlx->map[i][j] == 'W')
					mlx->player->rotation = deg_to_rad(180);
				else if (mlx->map[i][j] == 'N')
					mlx->player->rotation = deg_to_rad(270);
				mlx->map[i][j] = '0';
				break;
			}
			j++;
		}
		i++;
	}
	
	// to add map_x_max && map_y_max
	int y_max = 0;
	int x_max;
	while(mlx->map[y_max])
	{
		x_max = 0;
		while(mlx->map[y_max][x_max])
			x_max++;
		y_max++;
	}
	mlx->map_x_max = x_max;
	mlx->map_y_max = y_max;

	mlx->w_press = 0;
	mlx->a_press = 0;
	mlx->s_press = 0;
	mlx->d_press = 0;
	mlx->lft_press = 0;
	mlx->rgt_press = 0;

	return (mlx);
}

// void	free_data(t_mlx *mlx)
// {
// 	//free allocated data	
// 	for(int i = 0; mlx->map[i]; i++)
// 		free(mlx->map[i]);
// 	free(mlx->map);
// 	free(mlx->img);
// 	free(mlx->player);
// 	free(mlx->mlx);
// 	free(mlx);
// }
