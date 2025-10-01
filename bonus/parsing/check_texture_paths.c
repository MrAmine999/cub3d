/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_texture_paths.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 20:41:25 by hdazia            #+#    #+#             */
/*   Updated: 2025/10/01 13:55:19 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

static int ends_with_xpm_parsing(char *path)
{
    int len = ft_strlen(path);
    char *ext;

    if (len < 5)
        return (0);

    ext = path + len - 4;
    return (ft_strncmp_parsing(ext, ".xpm", 4) == 0);
}

static int handle_texture_path_parsing(char *line, char *id, int *flag, char **path)
{
    int i = 0;
    int id_len = ft_strlen(id);
    char *texture_path;
    int fd;

    while (line[i] && ft_isspace_parsing(line[i]))
        i++;

    if (ft_strncmp_parsing(&line[i], id, id_len) != 0)
        return (1);

    if (*flag == 1)
        return (ft_putendl_fd("Error: Duplicate texture definition", 2), -1);

    i += id_len;

    while (line[i] && ft_isspace_parsing(line[i]))
        i++;

    if (!line[i])
            return (ft_putendl_fd("Error: Missing texture path", 2), -1);

    texture_path = ft_strtrim_parsing(&line[i], " \t\n\r");
    if (!texture_path)
        return (ft_putendl_fd("Error: Memory allocation failed", 2), -1);

    if (!ends_with_xpm_parsing(texture_path))
    {
        return (ft_putendl_fd("Error: Texture must be .xpm file", 2), -1);
    }
    fd = open(texture_path, O_RDONLY);
    if (fd == -1)
    {
        return (ft_putendl_fd("Error: Cannot access texture file", 2), -1);
    }
    close(fd);
    *flag = 1;
    *path = texture_path;
    return (0);
}

int check_texture_paths_parsing(t_mlx *data)
{
	char *line;
	int ret;

	while ((line = get_next_line_parsing(data->fd_cub)))
	{
        ft_gc_add_parsing(line);
		ret = handle_texture_path_parsing(line, "NO", &data->flag_no, &data->wall->path_no);
		if (ret == -1) 
            return (-1);
		if (ret == 0)
            continue;

		ret = handle_texture_path_parsing(line, "SO", &data->flag_so, &data->wall->path_so);
		if (ret == -1) 
            return ( -1);
		if (ret == 0)
            continue;

		ret = handle_texture_path_parsing(line, "WE", &data->flag_we, &data->wall->path_we);
		if (ret == -1) 
            return (-1);
		if (ret == 0)
            continue;

		ret = handle_texture_path_parsing(line, "EA", &data->flag_ea, &data->wall->path_ea);
		if (ret == -1) 
            return (-1);
		if (ret == 0)
            continue;
	}
	if (!(data->flag_no && data->flag_so && data->flag_we && data->flag_ea))
		return (ft_putendl_fd("Error: Missing one or more texture definitions", 2), -1);
	return (0);
}