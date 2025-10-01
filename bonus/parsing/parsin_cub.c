/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsin_cub.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 12:05:41 by hdazia            #+#    #+#             */
/*   Updated: 2025/10/01 13:56:00 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"


int check_invalide_line_parsing(t_mlx *data)
{
    data->fd_cub = open(data->file_cub, O_RDONLY);
    if (data->fd_cub < 0)
        return (ft_putendl_fd("Error opening file", 2), -1);
    char *line = NULL;
    int i;
    while ((line = get_next_line_parsing(data->fd_cub)))
    {
        i = 0;
        while(line[i] && ft_isspace_parsing(line[i]))
            i++;
        if (ft_strncmp_parsing(&line[i], "NO", 2) == 0 ||
            ft_strncmp_parsing(&line[i], "SO", 2) == 0 ||
            ft_strncmp_parsing(&line[i], "WE", 2) == 0 ||
            ft_strncmp_parsing(&line[i], "EA", 2) == 0 ||
            ft_strncmp_parsing(&line[i], "F", 1) == 0 ||
            ft_strncmp_parsing(&line[i], "C", 1) == 0 || 
            ft_strncmp_parsing(&line[i], "1", 1) == 0 ||
            ft_strncmp_parsing(&line[i], "0", 1) == 0 )
        {
            continue;
        }
        else if (line[i] == '\0' || ft_isspace_parsing(line[i]))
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
    close(data->fd_cub);
    return (0);
}

int ft_parsing_cub_parsing(t_mlx *data)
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
