/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_map2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdazia <hdazia@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 13:31:34 by hdazia            #+#    #+#             */
/*   Updated: 2025/10/03 13:43:23 by hdazia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

int	check_fr_ls_line_map_parsing(char *line)
{
	int	i;

	i = 0;
	line = ft_strtrim_parsing(line, " \t\n");
	while (line[i])
	{
		if (line[i] != '1' && !(ft_isspace_parsing(line[i])))
			return (ft_putendl_fd("Error : Invalid Map !", 2), -1);
		else
			i++;
	}
	return (0);
}

void	stord_palyer_rotation(char c, t_mlx *data)
{
	if (c == 'N')
		data->player->rotation = deg_to_rad(270);
	else if (c == 'S')
		data->player->rotation = deg_to_rad(90);
	else if (c == 'E')
		data->player->rotation = deg_to_rad(0);
	else if (c == 'W')
		data->player->rotation = deg_to_rad(180);
}

void	stord_paramter_raycasthing(t_mlx *data)
{
	int	real_x_max;
	int	y_max;
	int	x_max;

	real_x_max = 0;
	y_max = 0;
	while (data->map[y_max])
	{
		x_max = 0;
		while (data->map[y_max][x_max])
		{
			if (x_max > real_x_max)
				real_x_max++;
			x_max++;
		}
		y_max++;
	}
	data->map_x_max = real_x_max;
	data->map_y_max = y_max;
	data->w_press = 0;
	data->a_press = 0;
	data->s_press = 0;
	data->d_press = 0;
	data->lft_press = 0;
	data->rgt_press = 0;
}

int	check_doboul_palayer(t_mlx *data, int i, int j, char *str)
{
	if (str[i] == 'N' || str[i] == 'S'
		|| str[i] == 'E' || str[i] == 'W')
	{
		data->flag_player++;
		if (data->player->x != 0 || data->player->y != 0)
			return (ft_putendl_fd("Err: player more than one", 2), -1);
		data->player->x = (i * TILE_SIZE) + TILE_SIZE / 2;
		data->player->y = (j * TILE_SIZE) + TILE_SIZE / 2;
		stord_palyer_rotation(str[i], data);
	}
	return (0);
}

int	map_characters_parsing(t_mlx *data)
{
	t_var	var;

	ft_memset_parsing(&var, 0, sizeof(var));
	var.lines = data->map;
	while (var.lines[var.j])
	{
		var.i = 0;
		var.str = var.lines[var.j];
		while (var.str[var.i])
		{
			if (var.str[var.i] != '1' && var.str[var.i] != '0'
				&& var.str[var.i] != 'N' && var.str[var.i] != 'S'
				&& var.str[var.i] != 'E' && var.str[var.i] != 'W'
				&& var.str[var.i] != ' ' && var.str[var.i] != 'D')
				return (ft_putendl_fd("Error: Invalid char in Map", 2), -1);
			if (check_doboul_palayer(data, var.i, var.j, var.str) == -1)
				return (-1);
			var.i++;
		}
		var.j++;
	}
	stord_paramter_raycasthing(data);
	if (data->flag_player != 1)
		return (ft_putendl_fd("Error : we need player position", 2), -1);
	return (0);
}
