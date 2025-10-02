/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_map3.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdazia <hdazia@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 14:25:11 by hdazia            #+#    #+#             */
/*   Updated: 2025/10/02 14:33:11 by hdazia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

int	check_door_position(char **map, int i, int j)
{
	if (i == 0 || j == 0 || !map[i + 1] || !map[i][j + 1])
		return (ft_putendl_fd("Error: Door can't be at border", 2), -1);
	if ((map[i][j - 1] != '1' && map[i][j + 1] != '1')
		&& map[i - 1][j] != '1' && map[i + 1][j] != '1')
		return (ft_putendl_fd("Error: Door must be between walls", 2), -1);
	if ((map[i][j - 1] == '1' && map[i][j + 1] == '1')
		&& (map[i - 1][j] == '1' || map[i + 1][j] == '1'))
		return (ft_putendl_fd("Error: Invalid door position", 2), -1);
	return (0);
}

int	check_dors_parsing(t_mlx *data)
{
	char	**map;
	int		i;
	int		j;

	map = data->map;
	i = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if (map[i][j] == 'D')
			{
				if (check_door_position(map, i, j) == -1)
					return (-1);
			}
			j++;
		}
		i++;
	}
	return (0);
}
