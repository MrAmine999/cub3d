/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsin_cub.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Hamza <Hamza@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 12:05:41 by hdazia            #+#    #+#             */
/*   Updated: 2025/07/23 14:46:32 by Hamza            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int ft_only_space(char *line)
{
	int i = 0;
	while (line[i])
	{
		if (!ft_isspace(line[i]))
			return (0); 
		i++;
	}
	return (1);
}

int check_invalide_line(t_data *data)
{
    data->fd_cub = open(data->file_cub, O_RDONLY);
    if (data->fd_cub < 0)
        return (ft_putendl_fd("Error opening file", 2), -1);
    char *line = NULL;
    while ((line = get_next_line(data->fd_cub)))
    {
        if (ft_only_space(line))
            continue;

        if (!(ft_strncmp(line, "NO ", 3) == 0 || ft_strncmp(line, "SO ", 3) == 0 ||
              ft_strncmp(line, "WE ", 3) == 0 || ft_strncmp(line, "EA ", 3) == 0 ||
              ft_strncmp(line, "F ", 2) == 0  || ft_strncmp(line, "C ", 2) == 0 ||
              line[0] == '1' || line[0] == '0'))
        {
            ft_putendl_fd("salam ; Error: Invalid line in .cub file", 2);
            close(data->fd_cub);
            return (-1);
        }
    }
    close(data->fd_cub);
    return (0);
}

int ft_parsing_cub(t_data *data)
{

    if (check_texture_paths(data) == -1)
        return (-1);
    if (check_color_floor_ceiling(data) == -1)
        return (-1);
    if (check_map(data) == -1)
        return (-1);
    if (check_invalide_line(data) == -1)
        return (-1);
    return (0);
}
