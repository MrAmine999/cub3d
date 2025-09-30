/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_data.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 12:16:05 by monabati          #+#    #+#             */
/*   Updated: 2025/09/30 16:51:26 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// Destroy wall textures
void	free_game_data(t_mlx *mlx)
{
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
	mlx_destroy_window(mlx->mlx, mlx->win);
	if (IS_LINUX)
		mlx_destroy_display(mlx->mlx);
	free(mlx->mlx);
	ft_gc_free_all_parsing();
}

// for the cross in window
int	exit_game(t_mlx *mlx)
{
	free_game_data(mlx);
	exit(0);
	return (0);
}
