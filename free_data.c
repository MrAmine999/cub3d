/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_data.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdazia <hdazia@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 12:16:05 by monabati          #+#    #+#             */
/*   Updated: 2025/09/27 19:52:14 by hdazia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	free_data(t_mlx *mlx)
{
    int	i;

	i = 0;
	while (mlx->map[i])
		free(mlx->map[i++]);
	free(mlx->map);
	free(mlx->img);
	free(mlx->player);
	free(mlx->mlx);
	free(mlx);
}

void free_game_data(t_mlx *mlx)
{
    int i;

    // Destroy wall textures
    if (mlx->wall->info_no && mlx->wall->info_no->img_p)
    {
        mlx_destroy_image(mlx->mlx, mlx->wall->info_no->img_p);
        ft_memset(mlx->wall->info_no, 0, sizeof(t_img_info));
    }
    if (mlx->wall->info_so && mlx->wall->info_so->img_p)
    {
        mlx_destroy_image(mlx->mlx, mlx->wall->info_so->img_p);
        ft_memset(mlx->wall->info_so, 0, sizeof(t_img_info));
    }
    if (mlx->wall->info_we && mlx->wall->info_we->img_p)
    {
        mlx_destroy_image(mlx->mlx, mlx->wall->info_we->img_p);
        ft_memset(mlx->wall->info_we, 0, sizeof(t_img_info));
    }
    if (mlx->wall->info_ea && mlx->wall->info_ea->img_p)
    {
        mlx_destroy_image(mlx->mlx, mlx->wall->info_ea->img_p);
        ft_memset(mlx->wall->info_ea, 0, sizeof(t_img_info));
    }

    // Destroy gun frames
    i = 0;
    if (mlx->wall->info_guns)
    {
        while (i < mlx->wall->frames_gun)
        {
            if (mlx->wall->info_guns[i])
            {
                if (mlx->wall->info_guns[i]->img_p)
                    mlx_destroy_image(mlx->mlx, mlx->wall->info_guns[i]->img_p);
                free(mlx->wall->info_guns[i]);
                mlx->wall->info_guns[i] = NULL;
            }
            i++;
        }
        free(mlx->wall->info_guns);
        mlx->wall->info_guns = NULL;
    }

    mlx_destroy_window(mlx->mlx, mlx->win);
    if (IS_LINUX)
        mlx_destroy_display(mlx->mlx);
    ft_gc_free_all_parsing();
}

//for the cross in window
int exit_game(t_mlx *mlx)
{
	free_game_data(mlx);
	exit(0);
	return (0);
}
