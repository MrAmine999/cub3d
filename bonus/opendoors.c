/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   opendoors.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 16:56:52 by monabati          #+#    #+#             */
/*   Updated: 2025/10/01 13:57:01 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

void	open_doors(t_mlx *mlx)
{
	int	player_x;
	int	player_y;

	player_x = mlx->player->x / TILE_SIZE;
	player_y = mlx->player->y / TILE_SIZE;
	if (mlx->map[player_y - 1][player_x] == 'D')
		mlx->map[player_y - 1][player_x] = 'd';
	else if (mlx->map[player_y - 1][player_x] == 'd')
		mlx->map[player_y - 1][player_x] = 'D';
	if (mlx->map[player_y + 1][player_x] == 'D')
		mlx->map[player_y + 1][player_x] = 'd';
	else if (mlx->map[player_y + 1][player_x] == 'd')
		mlx->map[player_y + 1][player_x] = 'D';
	if (mlx->map[player_y][player_x - 1] == 'D')
		mlx->map[player_y][player_x - 1] = 'd';
	else if (mlx->map[player_y][player_x - 1] == 'd')
		mlx->map[player_y][player_x - 1] = 'D';
	if (mlx->map[player_y][player_x + 1] == 'D')
		mlx->map[player_y][player_x + 1] = 'd';
	else if (mlx->map[player_y][player_x + 1] == 'd')
		mlx->map[player_y][player_x + 1] = 'D';
}
