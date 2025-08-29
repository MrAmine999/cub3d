/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_hook.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 10:10:24 by monabati          #+#    #+#             */
/*   Updated: 2025/08/29 15:27:23 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

//msg to me: you can exit from here you just need to send exit code!
void	free_game_data(t_mlx *mlx)
{
	mlx_destroy_window(mlx->mlx, mlx->win);
	if (IS_LINUX)
		mlx_destroy_display(mlx->mlx);
	free_data(mlx);
}

int	key_hook(int keycode, t_mlx *data)
{
	if (keycode == ESC_KEY)
	{
		// mlx_destroy_image(data->mlx, data->img->img);
		free_game_data(data);
		exit(0);
	}



	int x = (int)floor(data->player->x / TILE_SIZE);
	int y = (int)floor(data->player->y / TILE_SIZE);
	if (keycode == W_KEY && data->map[(int)floor((data->player->y - MVT_SPD) / TILE_SIZE)][x] != '1')
	{
		data->player->y -= MVT_SPD;
	}
	if (keycode == S_KEY && data->map[(int)floor((data->player->y + MVT_SPD) / TILE_SIZE)][x] != '1')
	{
		data->player->y += MVT_SPD;
	}
	if (keycode == A_KEY && data->map[y][(int)floor((data->player->x - MVT_SPD) / TILE_SIZE)] == '0')
	{
		data->player->x -= MVT_SPD;
	}
	if (keycode == D_KEY && data->map[y][(int)floor((data->player->x + MVT_SPD) / TILE_SIZE)] == '0')
	{
		data->player->x += MVT_SPD;
	}
	if (keycode == LEFT_ARROW)
		data->player->rotation = normalize_rad(data->player->rotation - deg_to_rad(ROT_ANG));
	if (keycode == RIGHT_ARROW)
		data->player->rotation = normalize_rad(data->player->rotation + deg_to_rad(ROT_ANG));
	if (keycode == UP_ARROW)
		data->player->rotation = 0;

	
	return (0);
}
