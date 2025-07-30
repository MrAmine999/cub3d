/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 11:08:36 by hdazia            #+#    #+#             */
/*   Updated: 2025/07/30 10:19:55 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int check_argc(int ac, char **av)
{
    int i;
    int j = 0;
    char *str = "cub";
    if (ac > 2 )
        return (-1);
    i = 0;
    while (av[1][i])
    {
        if (av[1][i] == '.')
        {
            i++;
            if (av[1][i] == '\0')
                return (-1);
            else
            {
                while(str[j])
                {
                    if (str[j] != av[1][i])
                        return (-1);
                    else
                    {
                        j++;
                        i++;
                    }
                }
                if (av[1][i] == '\0')
                    return (0);
            }
            return (-1);
                
        }
        i++;
    }
    return (-1);
}

// void f()
// {
//     system("leaks cub3D");
// }

int main(int ac , char **av)
{
    // atexit(f);
    t_data *data;
    
    if (ac != 2)
    {
        ft_putendl_fd("Usage: ./cub3D [.cub file]", 2);
        return (-1);
    }
    if (check_argc(ac ,av) == -1)
    {
        ft_putendl_fd("Usage: ./cub3D [.cub file]", 2);
        return (-1);
    }
    data = ft_alloc((sizeof(t_data)));
    ft_memset(data, 0 , sizeof(t_data));
    data->color_data = ft_alloc(sizeof(t_color));
    data->map = ft_alloc(sizeof(t_data_map));
    ft_memset(data->color_data, 0 , sizeof(t_color));
    ft_memset((data->map), 0, sizeof(t_data_map));
    data->file_cub = ft_strdup(av[1]);
    data->fd_cub = open(av[1], O_RDONLY);
    if (data->fd_cub == -1)
        return( 1);
    if (ft_parsing_cub(data) == -1)
    {
        ft_gc_free_all();
        return (1);
    }
    ft_gc_free_all();
    return (0);
}
