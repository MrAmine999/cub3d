/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsin_cub.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdazia <hdazia@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 12:05:41 by hdazia            #+#    #+#             */
/*   Updated: 2025/10/06 05:55:50 by hdazia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int	rbg_parsing(char *line)
{
	int	i;
	int	comma_count;

	i = 0;
	comma_count = 0;
	while (line[i] != '\0')
	{
		if (line[i] == ',')
			comma_count++;
		i++;
	}
	if (comma_count != 2)
		return (-1);
	return (0);
}

int	check_simple(char *line, int i)
{
	if (ft_strncmp_parsing(&line[i], "NO", 2) == 0
		|| ft_strncmp_parsing(&line[i], "SO", 2) == 0
		|| ft_strncmp_parsing(&line[i], "WE", 2) == 0
		|| ft_strncmp_parsing(&line[i], "EA", 2) == 0
		|| ft_strncmp_parsing(&line[i], "F", 1) == 0
		|| ft_strncmp_parsing(&line[i], "C", 1) == 0
		|| ft_strncmp_parsing(&line[i], "1", 1) == 0
		|| ft_strncmp_parsing(&line[i], "0", 1) == 0)
	{
		return (1);
	}
	return (0);
}

int	check_invalide_line_parsing(t_mlx *data)
{
	t_var	var;

	data->fd_cub = open(data->file_cub, O_RDONLY);
	if (data->fd_cub < 0)
		return (ft_putendl_fd("Error opening file", 2), -1);
	var.line = get_next_line_parsing(data->fd_cub);
	while (var.line)
	{
		var.i = 0;
		while (var.line[var.i] && ft_isspace_parsing(var.line[var.i]))
			var.i++;
		if (check_simple(var.line, var.i) == 1)
			var.line = get_next_line_parsing(data->fd_cub);
		else if (var.line[var.i] == '\0' || ft_isspace_parsing(var.line[var.i]))
			var.line = get_next_line_parsing(data->fd_cub);
		else
		{
			printf("Invalid line: %s\n", var.line);
			ft_putendl_fd("Error: Invalid line in .cub file", 2);
			close(data->fd_cub);
			return (-1);
		}
	}
	close(data->fd_cub);
	return (0);
}

int	ft_parsing_cub_parsing(t_mlx *data)
{
	if (check_texture_paths_parsing(data) == -1)
		return (-1);
	if (check_color_floor_ceiling_parsing(data) == -1)
		return (-1);
	if (check_map_parsing(data) == -1)
		return (-1);
	if (check_invalide_line_parsing(data) == -1)
		return (-1);
	return (0);
}
