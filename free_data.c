/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_data.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 12:16:05 by monabati          #+#    #+#             */
/*   Updated: 2025/09/11 12:21:33 by monabati         ###   ########.fr       */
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

void	free_game_data(t_mlx *mlx)
{
	mlx_destroy_window(mlx->mlx, mlx->win);
	if (IS_LINUX)
		mlx_destroy_display(mlx->mlx);
	free_data(mlx);
}

//for the cross in window
int exit_game(t_mlx *mlx)
{
	free_game_data(mlx);
	exit(0);
	return (0);
}
