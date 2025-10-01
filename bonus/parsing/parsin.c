/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsin.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 11:08:36 by hdazia            #+#    #+#             */
/*   Updated: 2025/10/01 13:55:54 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"


int check_argc_parsing(int ac, char **av)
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

t_wall *init_wall_info(t_wall *wall)
{
    wall->info_no = ft_alloc_parsing(sizeof(t_img_info));
    wall->info_so = ft_alloc_parsing(sizeof(t_img_info));
    wall->info_we = ft_alloc_parsing(sizeof(t_img_info));
    wall->info_ea = ft_alloc_parsing(sizeof(t_img_info));
    wall->info_door = ft_alloc_parsing(sizeof(t_img_info));

    ft_memset_parsing(wall->info_door, 0, sizeof(t_img_info));
    ft_memset_parsing(wall->info_no, 0, sizeof(t_img_info));
    ft_memset_parsing(wall->info_so, 0, sizeof(t_img_info));
    ft_memset_parsing(wall->info_we, 0, sizeof(t_img_info));
    ft_memset_parsing(wall->info_ea, 0, sizeof(t_img_info));
    return (wall);
}

t_mlx *parsing_parsing(int ac , char **av)
{
    t_mlx *data;
    (void)ac;
    
    data = ft_alloc_parsing((sizeof(t_mlx)));
    ft_memset_parsing(data, 0 , sizeof(t_mlx));
    
    data->color_data = ft_alloc_parsing(sizeof(t_color));
    data->img = ft_alloc_parsing(sizeof(t_img));
    data->player = ft_alloc_parsing(sizeof(t_player));
    data->wall = ft_alloc_parsing(sizeof(t_wall));

    ft_memset_parsing(data->player, 0, sizeof(t_player));
    ft_memset_parsing(data->color_data, 0 , sizeof(t_color));
    ft_memset_parsing((data->img), 0, sizeof(t_img));
    ft_memset_parsing(data->wall, 0, sizeof(t_wall));


    data->wall = init_wall_info(data->wall);
    data->file_cub = ft_strdup_parsing(av[1]);
    data->fd_cub = open(av[1], O_RDONLY);

    if (data->fd_cub == -1)
        exit(1);
    if (ft_parsing_cub_parsing(data) == -1)
    {
        ft_gc_free_all_parsing();
        exit(1);
    }
    return (data);
}
