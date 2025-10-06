/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 10:11:04 by hdazia            #+#    #+#             */
/*   Updated: 2025/10/06 10:19:38 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

int	check_line_char_parsing(t_mlx *data)
{
	char	**lines;
	int		i;

	lines = data->map;
	i = data->line_map;
	if (check_fr_ls_line_map_parsing(lines[0]) == -1
		|| check_fr_ls_line_map_parsing(lines[i]) == -1)
		return (-1);
	if (map_characters_parsing(data) == -1)
		return (-1);
	return (0);
}

void	normalize_map_parsing(t_mlx *data)
{
	t_var	var;

	ft_memset_parsing(&var, 0, sizeof(var));
	while (data->map[var.i])
	{
		var.save = ft_strlen(data->map[var.i]);
		if (var.save > var.max_width)
			var.max_width = var.save;
		var.i++;
	}
	var.i = 0;
	var.str = NULL;
	while (data->map[var.i])
	{
		var.j = -1;
		var.str = ft_alloc_parsing(sizeof(char) * (var.max_width + 1));
		ft_memset(var.str, 32, var.max_width);
		var.str[var.max_width] = '\0';
		while (++var.j < ft_strlen(data->map[var.i]))
			var.str[var.j] = data->map[var.i][var.j];
		data->map[var.i] = var.str;
		var.i++;
	}
}

int	map_parsing_v1(char **map, int i, int j)
{
	if (map[i - 1][j] == ' '
		|| map[i + 1][j] == ' '
		|| map[i][j - 1] == ' '
		|| map[i][j + 1] == ' '
		|| map[i - 1][j] == '\0'
		|| map[i + 1][j] == '\0'
		|| map[i][j - 1] == '\0'
		|| map[i][j + 1] == '\0')
		return (ft_putendl_fd("Error: invalid wall", 2), -1);
	return (0);
}

int	surround_wall_check_parsing(t_mlx *data)
{
	t_var	var;

	ft_memset_parsing(&var, 0, sizeof(t_var));
	var.map = data->map;
	while (var.map[var.i])
	{
		var.j = 0;
		while (var.map[var.i][var.j])
		{
			var.c = var.map[var.i][var.j];
			if (var.c == '0' || var.c == 'N' || var.c == 'S'
				|| var.c == 'E' || var.c == 'W')
			{
				if (var.i == 0 || var.j == 0 || !var.map[var.i + 1]
					|| !var.map[var.i][var.j + 1])
					return (ft_putendl_fd("Error: map open at border", 2), -1);
				if (map_parsing_v1(var.map, var.i, var.j) == -1)
					return (ft_putendl_fd("Error: invalid wall", 2), -1);
			}
			var.j++;
		}
		var.i++;
	}
	return (0);
}

int	check_map_parsing(t_mlx *data)
{
	if (data->fd_cub > 2)
		close(data->fd_cub);
	data->fd_cub = open(data->file_cub, O_RDONLY);
	if (data->fd_cub < 0)
		return (close(data->fd_cub),
			ft_putendl_fd("Error opening .cub file", 2), -1);
	if (check_map_last_parsing(data->fd_cub) == -1)
		return (close(data->fd_cub),
			ft_putendl_fd("Error : MAP is need be the last", 2), -1);
	close(data->fd_cub);
	data->fd_cub = open(data->file_cub, O_RDONLY);
	if (stord_map_parsing(data) == -1)
		return (close(data->fd_cub), -1);
	if (check_line_char_parsing(data) == -1)
		return (close(data->fd_cub), -1);
	normalize_map_parsing(data);
	if (surround_wall_check_parsing(data) == -1)
		return (close(data->fd_cub), -1);
	if (check_dors_parsing(data) == -1)
		return (close(data->fd_cub), -1);
	return (0);
}
