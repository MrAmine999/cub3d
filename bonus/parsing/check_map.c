/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 10:11:04 by hdazia            #+#    #+#             */
/*   Updated: 2025/10/01 15:54:24 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

int check_map_last_parsing(int fd)
{
    char *line;
    int i;
    while ((line = get_next_line_parsing(fd)))
    {
        i = 0;
        while (ft_isspace_parsing(line[i]))
            i++;
        if (line[i] && line[i] == '1')
        {
            while ((line = get_next_line_parsing(fd)))
            {
                i = 0;
                while (ft_isspace_parsing(line[i])) 
                    i++;
                if (line[i] && (line[i] == '1') )
                    continue;
                else  // hna dok blan dyal tow map mafsolin be new line 
                {
                    return (-1); 
                }
            }
        }
    }
    return (0);
}

int this_is_fist_line_parsing(char *line)
{
    int i;

    i = 0;
    while (ft_isspace_parsing(line[i]))
        i++;
    if (line[i] && line[i] == '1')
    {
        return (0);
    }
    else
        return (-1);
}


int stord_map_parsing(t_mlx *data)
{
    char *line;
    int line_map;
    int j;

    line_map = 0;
    line = NULL;

    while ((line = get_next_line_parsing(data->fd_cub)))
    {
        //if (this_is_fist_line(line) == 0 && is_emty(line) == 0)
        if (this_is_fist_line_parsing(line) == 0 )
        {
            line_map++;

            while ((line = get_next_line_parsing(data->fd_cub)))
            {
                line_map++;
            }
            break;
        }
    }

    if (line_map == 0)
    {
        ft_putendl_fd("Error : Map must not be empty", 2);
        return (-1);
    }

    data->line_map = line_map - 1;
    data->map = ft_alloc_parsing(sizeof(char *) * (line_map + 1));

    close(data->fd_cub);
    data->fd_cub = open(data->file_cub, O_RDONLY);
    if (data->fd_cub < 0)
        return (ft_putendl_fd("Error : Failed to reopen .cub file", 2), -1);

    j = 0;
    while ((line = get_next_line_parsing(data->fd_cub)))
    {
        if (this_is_fist_line_parsing(line) == 0)
        {
            data->map[j++] = ft_strtrim_parsing(line, "\n");

            while ((line = get_next_line_parsing(data->fd_cub)) && j < line_map)
            {
                data->map[j++] = ft_strtrim_parsing(line, "\n");
            }
            data->map[j] = NULL;
            break;
        }
    }
    close(data->fd_cub);
    data->fd_cub = -1;
    return (0);
}

int check_fr_ls_line_map_parsing(char *line)
{
    int i = 0;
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
int map_characters_parsing(t_mlx *data)
{
    char **lines = data->map;
    int i = 0;
    int j = 0;
    char *str;

    while (lines[j])
    {
        i = 0;
        // str = ft_strtrim_parsing(lines[j], " \t\n");
        str = lines[j];
        while (str[i])
        {
            if (str[i] != '1' && str[i] != '0' && str[i] != 'N' &&
                str[i] != 'S' && str[i] != 'E' && str[i] != 'W' && str[i] != ' ' && str[i] != 'D')
                return (ft_putendl_fd("Error s: Invalid character in Map", 2), -1);
            else
            {
                if (str[i] == 'N' || str[i] == 'S' || str[i] == 'E' || str[i] == 'W')
                {
                    if (data->player->x != 0 || data->player->y != 0)
                        return (ft_putendl_fd("Error : player position is more than one", 2), -1);
                    
                    data->player->x = (i * TILE_SIZE) + TILE_SIZE / 2;
				    data->player->y = (j * TILE_SIZE) + TILE_SIZE / 2;
                    if (str[i] == 'N')
                    {
                        data->player->rotation = deg_to_rad(270);
                    }
                    else if (str[i] == 'S')
                    {
                        data->player->rotation = deg_to_rad(90);
                    } 
                    else if (str[i] == 'E')
                    {
                        data->player->rotation = deg_to_rad(0);
                    }
                    else if (str[i] == 'W')
                    {   
                        data->player->rotation = deg_to_rad(180);
                    }
                }
            }
            i++;
        }
        j++;
        
    }

    if (data->player->x == 0 || data->player->y == 0)
        return (ft_putendl_fd("Error : player position is missing", 2), -1);
    int real_x_max = 0;
    int y_max = 0;
    int x_max;
    while(data->map[y_max])
    {
        x_max = 0;
        while(data->map[y_max][x_max])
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
    return (0);
}

int check_line_char_parsing(t_mlx *data)
{
    char **lines = data->map;

    int i = data->line_map;
    if (check_fr_ls_line_map_parsing(lines[0]) == -1 || check_fr_ls_line_map_parsing(lines[i]) == -1)
        return (-1);
    if (map_characters_parsing(data) == -1)
        return (-1);

    return (0);
}

void normalize_map_parsing(t_mlx *data)
{
    int max_width = 0;
    size_t i = 0;
    int save = 0;
    size_t j;

    while (data->map[i])
    {
        save = ft_strlen(data->map[i]);
        if (save > max_width)
            max_width = save;
        i++;
    }
    i = 0;
    char *str;
    str = NULL;

    while (data->map[i])
    {
        j = -1;
        str = ft_alloc_parsing(sizeof(char) * (max_width + 1)); // maybe leak
        ft_memset(str, 32, max_width);
        str[max_width] = '\0';
        while (++j < ft_strlen(data->map[i]))
            str[j] = data->map[i][j];
        data->map[i] = str;
        i++;
    }
}

int surround_wall_check_parsing(t_mlx *data)
{
	char	**map = data->map;
	int		i = 0;
	int		j;

	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			char c = map[i][j];
			if (c == '0' || c == 'N' || c == 'S' || c == 'E' || c == 'W')
			{
				if (i == 0 || j == 0 || !map[i + 1] || !map[i][j + 1])
					ft_putendl_fd("Error: map open at border", 2), exit(1);

				if (map[i - 1][j] == ' ' || map[i + 1][j] == ' ' ||
					map[i][j - 1] == ' ' || map[i][j + 1] == ' ' ||
					map[i - 1][j] == '\0' || map[i + 1][j] == '\0' ||
					map[i][j - 1] == '\0' || map[i][j + 1] == '\0')
				{
					ft_putendl_fd("Error: invalid wall surround", 2);
                    return (-1);
				}
			}
			j++;
		}
		i++;
	}
    return(0);
}


int check_dors_parsing(t_mlx *data)
{
    char **map = data->map;

    int i = 0;
    int j;

    while(map[i])
    {
        j = 0;
        while(map[i][j])
        {
            if (map[i][j] == 'D')
            {
                if (i == 0 || j == 0 || !map[i + 1] || !map[i][j + 1])
                    return (ft_putendl_fd("Error: Door can't be at border", 2), -1);
                if ((map[i][j - 1] != '1' && map[i][j + 1] != '1') && map[i - 1][j] != '1' && map[i + 1][j] != '1')
                    return (ft_putendl_fd("Error: Door must be between walls", 2), -1);
                if ((map[i][j - 1] == '1' && map[i][j + 1] == '1') && (map[i - 1][j] == '1' || map[i + 1][j] == '1'))
                    return (ft_putendl_fd("Error: Invalid door position", 2), -1);
            }
            j++;
        }
        i++;
    }
    return (0);
    
}
int check_map_parsing(t_mlx *data)
{
    if (data->fd_cub > 2)
        close(data->fd_cub);
    data->fd_cub = open(data->file_cub, O_RDONLY);
    if (data->fd_cub < 0)
    {
        ft_putendl_fd("Error opening .cub file",2);
        return -1;
    }
    if (check_map_last_parsing(data->fd_cub) == -1)
    {
        ft_putendl_fd("Error : MAP is need be the last in file .cub", 2);
        return -1;
    }
    close(data->fd_cub);
    data->fd_cub = open(data->file_cub, O_RDONLY);
    if (stord_map_parsing(data) == -1)
        return (-1);

    if (check_line_char_parsing(data) == -1)
        return (-1);


    normalize_map_parsing(data);

    if (surround_wall_check_parsing(data) == -1)
        return (-1);
    
    if (check_dors_parsing(data) == -1)
        return (-1);
    return 0;
}
