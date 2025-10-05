/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_texture_paths.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdazia <hdazia@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 20:41:25 by hdazia            #+#    #+#             */
/*   Updated: 2025/10/05 13:20:23 by hdazia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

static int	validate_and_process_texture(t_var *var, int *flag, char **path)
{
	if (!ends_with_xpm_parsing(var->texture_path))
	{
		free(var->texture_path);
		return (ft_putendl_fd("Error: Texture must be .xpm file", 2), -1);
	}
	if (check_fd_texter(var->texture_path) == -1)
	{
		free(var->texture_path);
		return (-1);
	}
	*flag = 1;
	*path = var->texture_path;
	return (0);
}

static int	texture_parsing(char *line, char *id, int *flag, char **path)
{
	t_var	var;

	var.i = 0;
	var.id_len = ft_strlen(id);
	while (line[var.i] && ft_isspace_parsing(line[var.i]))
		var.i++;
	if (ft_strncmp_parsing(&line[var.i], id, var.id_len) != 0)
		return (1);
	if (*flag == 1)
		return (ft_putendl_fd("Error: Duplicate texture definition", 2), -1);
	var.i += var.id_len;
	while (line[var.i] && ft_isspace_parsing(line[var.i]))
		var.i++;
	if (!line[var.i])
		return (ft_putendl_fd("Error: Missing texture path", 2), -1);
	var.texture_path = ft_strtrim_parsing(&line[var.i], " \t\n\r");
	if (!var.texture_path)
		return (ft_putendl_fd("Error: Memory allocation failed", 2), -1);
	return (validate_and_process_texture(&var, flag, path));
}

static int	process_texture_line(t_mlx *data, char *line)
{
	int	status;

	status = texture_parsing(line, "NO", &data->flag_no, &data->wall->path_no);
	if (status != 1)
		return (status);
	status = texture_parsing(line, "SO", &data->flag_so, &data->wall->path_so);
	if (status != 1)
		return (status);
	status = texture_parsing(line, "WE", &data->flag_we, &data->wall->path_we);
	if (status != 1)
		return (status);
	status = texture_parsing(line, "EA", &data->flag_ea, &data->wall->path_ea);
	return (status);
}

static int	check_path(t_mlx *data)
{
	char	*line;
	int		status;

	if (check_file_descriptore(data) < 0)
		return (ft_putendl_fd("Error: Cannot open .cub file", 2), -1);
	line = get_next_line_parsing(data->fd_cub);
	while (line)
	{
		ft_gc_add_parsing(line);
		status = process_texture_line(data, line);
		if (status == -1)
			return (close(data->fd_cub), -1);
		line = get_next_line_parsing(data->fd_cub);
	}
	close(data->fd_cub);
	return (0);
}

int	check_texture_paths_parsing(t_mlx *data)
{
	if (check_path(data) == -1)
		return (-1);
	if (!(data->flag_no && data->flag_so && data->flag_we && data->flag_ea))
		return (ft_putendl_fd("Error: Missing texture definitions", 2), -1);
	return (0);
}
