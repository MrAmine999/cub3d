/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_map1.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdazia <hdazia@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 13:31:34 by hdazia            #+#    #+#             */
/*   Updated: 2025/10/02 17:45:59 by hdazia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int	check_map_last_parsing(int fd)
{
	t_var	var;

	var.line = get_next_line_parsing(fd);
	while (var.line)
	{
		var.i = 0;
		while (ft_isspace_parsing(var.line[var.i]))
			var.i++;
		if (var.line[var.i] && var.line[var.i] == '1')
		{
			var.line = get_next_line_parsing(fd);
			while (var.line)
			{
				var.i = 0;
				while (ft_isspace_parsing(var.line[var.i]))
					var.i++; // flage space bash tchecki mochkil dyal map m3a spaces
				if (var.line[var.i] && (var.line[var.i] == '1'))
					var.line = get_next_line_parsing(fd);
				else
					return (-1);
			}
		}
		var.line = get_next_line_parsing(fd);
	}
	return (0);
}

int	this_is_fist_line_parsing(char *line)
{
	int	i;

	i = 0;
	while (ft_isspace_parsing(line[i]))
		i++;
	if (line[i] && line[i] == '1')
		return (0);
	else
		return (-1);
}

int	return_line_map(t_mlx *data)
{
	char	*line;
	int		line_map;

	line_map = 0;
	line = NULL;
	line = get_next_line_parsing(data->fd_cub);
	while (line)
	{
		if (this_is_fist_line_parsing(line) == 0)
		{
			line_map++;
			line = get_next_line_parsing(data->fd_cub);
			while (line)
			{
				line_map++;
				line = get_next_line_parsing(data->fd_cub);
			}
			break ;
		}
		line = get_next_line_parsing(data->fd_cub);
	}
	return (line_map);
}

void	save_map(t_mlx *data, int line_map)
{
	char	*line;
	int		j;

	line = NULL;
	j = 0;
	line = get_next_line_parsing(data->fd_cub);
	while (line)
	{
		if (this_is_fist_line_parsing(line) == 0)
		{
			data->map[j++] = ft_strtrim_parsing(line, "\n");
			line = get_next_line_parsing(data->fd_cub);
			while (line && j < line_map)
			{
				data->map[j++] = ft_strtrim_parsing(line, "\n");
				line = get_next_line_parsing(data->fd_cub);
			}
			data->map[j] = NULL;
			break ;
		}
		line = get_next_line_parsing(data->fd_cub);
	}
}

int	stord_map_parsing(t_mlx *data)
{
	int	line_map;

	line_map = return_line_map(data);
	if (line_map == 0)
		return (ft_putendl_fd("Error : Map must not be empty", 2), -1);
	data->line_map = line_map - 1;
	data->map = ft_alloc_parsing(sizeof(char *) * (line_map + 1));
	close(data->fd_cub);
	data->fd_cub = open(data->file_cub, O_RDONLY);
	if (data->fd_cub < 0)
		return (ft_putendl_fd("Error : Failed to reopen .cub file", 2), -1);
	save_map(data, line_map);
	close(data->fd_cub);
	data->fd_cub = -1;
	return (0);
}
