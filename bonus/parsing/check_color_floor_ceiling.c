#include "../cub3d_bonus.h"

int	is_not_number_or_comma_parsing(char *line)
{
	int	i = 0;

	while (line[i] != '\0')
	{
		if (line[i] == '\n')
			break;;
		if ((line[i] >= '0' && line[i] <= '9') || line[i] == ',')
		{
			i++;
		}
		else
			return (-1);
	}
	return (0);
}

int	check_valide_range_parsing(char *line)
{
	if (is_not_number_or_comma_parsing(line) == -1)
		return (-1);
	return (0);
}

int	check_range_parsing(char *str)
{
	int	res = ft_atoi_parsing(str);

	if (res >= 0 && res <= 255)
		return (0);
	return (-1);
}

int	save_parame_color_parsing(t_mlx *data, char *line, char c)
{
	char	**rgb;
	int		r, g, b;

	rgb = ft_split_parsing(line, ',');
	if (!rgb || !rgb[0] || !rgb[1] || !rgb[2] || rgb[3])
		return (ft_putendl_fd("Error: Color must have exactly 3 values", 2), -1);
	if (check_range_parsing(rgb[0]) == -1 || check_range_parsing(rgb[1]) == -1
		|| check_range_parsing(rgb[2]) == -1)
		return (ft_putendl_fd("Error: RGB values must be in 0-255", 2), -1);
	r = ft_atoi_parsing(rgb[0]);
	g = ft_atoi_parsing(rgb[1]);
	b = ft_atoi_parsing(rgb[2]);
	if (c == 'F')
		data->color_data->color_floor = (r << 16) | (g << 8) | b;
	else if (c == 'C')
		data->color_data->color_ceiling = (r << 16) | (g << 8) | b;
	return (0);
}

int	handle_fc_color_parsing(char *line, char *id, int *flag, char **range)
{
	int		i = 0;
	int		id_len = ft_strlen(id);

	while (line[i] && ft_isspace_parsing(line[i]))
		i++;
	if (ft_strncmp_parsing(&line[i], id, id_len) != 0)
		return (1);
	if (*flag == 1)
		return (ft_putendl_fd("Error: Duplicate identifier", 2), -1);
	i += id_len;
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
	char	*line = NULL;
	char	*range = NULL;
	int		save;

	if (data->fd_cub > 2)
		close(data->fd_cub);
	data->fd_cub = open(data->file_cub, O_RDONLY);
	if (data->fd_cub < 0)
		return (ft_putendl_fd("Error: Cannot open .cub file", 2), -1);
	while ((line = get_next_line_parsing(data->fd_cub)))
	{
		ft_gc_add_parsing(line);
		save = handle_fc_color_parsing(line, "F", &data->color_data->flag_floor, &range);
		if (save == -1)
			return ( -1);
		if (save == 0 && save_parame_color_parsing(data, range, 'F') == -1)
			return ( -1);
		range = NULL;

		save = handle_fc_color_parsing(line, "C", &data->color_data->flag_ceiling, &range);
		if (save == -1)
			return ( -1);
		if (save == 0 && save_parame_color_parsing(data, range, 'C') == -1)
			return ( -1);
	}
	return (0);
}
