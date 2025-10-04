/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsin.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdazia <hdazia@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 11:08:36 by hdazia            #+#    #+#             */
/*   Updated: 2025/10/04 15:54:03 by hdazia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

int	check_extension(char *filename, char *ext)
{
	int	i;
	int	j;

	(1) && (i = 0, j = 0);
	while (filename[i])
	{
		if (filename[i] == '.')
		{
			i++;
			if (filename[i] == '\0')
				return (-1);
			while (ext[j])
			{
				if (ext[j] != filename[i])
					return (-1);
				j++;
				i++;
			}
			if (filename[i] == '\0')
				return (0);
			return (-1);
		}
		i++;
	}
	return (-1);
}

int	check_argc_parsing(int ac, char **av)
{
	if (ac > 2)
		return (-1);
	return (check_extension(av[1], "cub"));
}

t_wall	*init_wall_info(t_wall *wall)
{
	wall->info_no = ft_alloc_parsing(sizeof(t_img_info));
	wall->info_so = ft_alloc_parsing(sizeof(t_img_info));
	wall->info_we = ft_alloc_parsing(sizeof(t_img_info));
	wall->info_ea = ft_alloc_parsing(sizeof(t_img_info));
	wall->info_door = ft_alloc_parsing(sizeof(t_img_info));
	ft_memset_parsing(wall->info_no, 0, sizeof(t_img_info));
	ft_memset_parsing(wall->info_so, 0, sizeof(t_img_info));
	ft_memset_parsing(wall->info_we, 0, sizeof(t_img_info));
	ft_memset_parsing(wall->info_ea, 0, sizeof(t_img_info));
	ft_memset_parsing(wall->info_door, 0, sizeof(t_img_info));
	return (wall);
}

t_img	*init_img(void)
{
	t_img	*img;

	img = ft_alloc_parsing(sizeof(t_img));
	ft_memset_parsing(img, 0, sizeof(t_img));
	return (img);
}

t_mlx	*parsing_parsing(char **av)
{
	t_mlx	*data;

	data = ft_alloc_parsing((sizeof(t_mlx)));
	ft_memset_parsing(data, 0, sizeof(t_mlx));
	data->color = ft_alloc_parsing(sizeof(t_color));
	data->player = ft_alloc_parsing(sizeof(t_player));
	data->img = init_img();
	data->wall = ft_alloc_parsing(sizeof(t_wall));
	ft_memset_parsing(data->player, 0, sizeof(t_player));
	ft_memset_parsing(data->color, 0, sizeof(t_color));
	ft_memset_parsing(data->wall, 0, sizeof(t_wall));
	data->wall = init_wall_info(data->wall);
	data->file_cub = ft_strdup_parsing(av[1]);
	data->fd_cub = open(av[1], O_RDONLY);
	if (data->fd_cub == -1)
	{
		ft_gc_free_all_parsing();
		return (ft_putendl_fd("Error opening file", 2), NULL);
	}
	if (ft_parsing_cub_parsing(data) == -1)
	{
		ft_gc_free_all_parsing();
		return (NULL);
	}
	return (data);
}
