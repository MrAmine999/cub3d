/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_color_floor_ceiling.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdazia <hdazia@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 09:16:10 by hazia             #+#    #+#             */
/*   Updated: 2025/10/05 18:24:00 by hdazia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

int	check_valide_range_parsing(char *line)
{
	if (is_not_number_or_comma_parsing(line) == -1)
		return (-1);
	return (0);
}

static int	check_range_parsing(char *str)
{
	int	res;

	res = ft_atoi_parsing(str);
	if (res >= 0 && res <= 255)
		return (0);
	return (-1);
}

static int	save_color(t_mlx *data, char *line, char c)
{
	char	**rgb;
	int		r;
	int		g;
	int		b;

	if (!line)
		return (ft_putendl_fd("Error: Missing RGB values", 2), -1);
	if (line[0] == ',' || rbg_parsing(line) == -1)
		return (ft_putendl_fd("Error: Invalid RGB values", 2), -1);
	rgb = ft_split_parsing(line, ',');
	if (!rgb || !rgb[0] || !rgb[1] || !rgb[2] || rgb[3])
		return (ft_putendl_fd("Error: Color must have 3 values", 2), -1);
	if (check_range_parsing(rgb[0]) == -1 || check_range_parsing(rgb[1]) == -1
		|| check_range_parsing(rgb[2]) == -1)
		return (ft_putendl_fd("Error: RGB values must be in 0-255", 2), -1);
	r = ft_atoi_parsing(rgb[0]);
	g = ft_atoi_parsing(rgb[1]);
	b = ft_atoi_parsing(rgb[2]);
	if (c == 'F')
		data->color->floor_c = (r << 16) | (g << 8) | b;
	else if (c == 'C')
		data->color->ceiling_c = (r << 16) | (g << 8) | b;
	return (0);
}

static int	handle_clr(char *line, char *id, int *flag, char **range)
{
	int	i;
	int	id_len;

	(1) && (i = 0, id_len = ft_strlen(id), *range = NULL);
	while (line[i] && ft_isspace_parsing(line[i]))
		i++;
	if (ft_strncmp_parsing(&line[i], id, id_len) != 0)
		return (1);
	if (*flag == 1)
		return (ft_putendl_fd("Error: Duplicate identifier", 2), -1);
	i += id_len;
	if (line[i] && !ft_isspace_parsing(line[i]))
		return (ft_putendl_fd("Error: Identifier must be followed by space", 2),
			-1);
	while (line[i] && ft_isspace_parsing(line[i]))
		i++;
	if (!line[i])
		return (ft_putendl_fd("Error: Missing RGB values", 2), -1);
	*range = ft_strtrim_parsing(&line[i], " \t");
	if (!*range)
		return (ft_putendl_fd("Error: Memory allocation failed", 2), -1);
	if (check_valide_range_parsing(*range) == -1)
		return (ft_putendl_fd("Error: Invalid RGB characters", 2), -1);
	*flag = 1;
	return (0);
}

int	check_color_floor_ceiling_parsing(t_mlx *data)
{
	t_var	var;

	ft_memset(&var, 0, sizeof(var));
	if (check_file_descriptore(data) < 0)
		return (ft_putendl_fd("Error: Cannot open .cub file", 2), -1);
	var.line = get_next_line_parsing(data->fd_cub);
	while (var.line)
	{
		ft_gc_add_parsing(var.line);
		var.save = handle_clr(var.line, "F", &data->color->floor_f, &var.range);
		if (var.save == -1)
			return (close(data->fd_cub), -1);
		if (var.save == 0 && save_color(data, var.range, 'F') == -1)
			return (close(data->fd_cub), -1);
		var.range = NULL;
		var.save = handle_clr(var.line, "C", &data->color->ceiling_f,
				&var.range);
		if (var.save == -1)
			return (close(data->fd_cub), -1);
		if (var.save == 0 && save_color(data, var.range, 'C') == -1)
			return (close(data->fd_cub), -1);
		var.line = get_next_line_parsing(data->fd_cub);
		var.save = 0;
	}
	return (close(data->fd_cub), check_value_range_parsing(data));
}
