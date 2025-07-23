/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsin_cub.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdazia <hdazia@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 12:05:41 by hdazia            #+#    #+#             */
/*   Updated: 2025/07/23 15:42:12 by hdazia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"


int check_invalide_line(t_data *data)
{
    data->fd_cub = open(data->file_cub, O_RDONLY);
    if (data->fd_cub < 0)
        return (ft_putendl_fd("Error opening file", 2), -1);
    char *line = NULL;
    int i = 0;
    while ((line = get_next_line(data->fd_cub)))
    {
        while(line[i] && ft_isspace(line[i]))
            i++;
        if (ft_strncmp(line, "NO", 2) == 0 ||
            ft_strncmp(line, "SO", 2) == 0 ||
            ft_strncmp(line, "WE", 2) == 0 ||
            ft_strncmp(line, "EA", 2) == 0 ||
            ft_strncmp(line, "F", 1) == 0 ||
            ft_strncmp(line, "C", 1) == 0 || 
            ft_strncmp(line, "1", 1) == 0 ||
            ft_strncmp(line, "0", 1) == 0 )
        {
            continue;
        }
        else if (line[i] == '\0' || ft_isspace(line[i]))
        {
            continue;
        }
        else 
        {
            printf("Invalid line: %s\n", line);
            ft_putendl_fd("Error: Invalid line in .cub file", 2);
            close(data->fd_cub);
            return (-1);
        }
    }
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
