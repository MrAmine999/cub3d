/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_data.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 12:16:05 by monabati          #+#    #+#             */
/*   Updated: 2025/09/30 12:00:10 by monabati         ###   ########.fr       */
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
