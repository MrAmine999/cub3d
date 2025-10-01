/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_hook.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 10:10:24 by monabati          #+#    #+#             */
/*   Updated: 2025/10/01 13:53:17 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	wasd_move(t_mlx *mlx, int keycode)
{
	if (keycode == W_KEY)
		mlx->w_press = 1;
	else if (keycode == S_KEY)
		mlx->s_press = 1;
	else if (keycode == A_KEY)
		mlx->a_press = 1;
	else if (keycode == D_KEY)
		mlx->d_press = 1;
	else if (keycode == LEFT_ARROW)
		mlx->lft_press = 1;
	else if (keycode == RIGHT_ARROW)
		mlx->rgt_press = 1;
	else
		return (-1);
	return (0);
}

void	player_movement(t_mlx *mlx)
{
	if (mlx->w_press)
		w_key_action(mlx);
	if (mlx->a_press)
		a_key_action(mlx);
	if (mlx->s_press)
		s_key_action(mlx);
	if (mlx->d_press)
		d_key_action(mlx);
	if (mlx->lft_press)
	{
		mlx->player->rotation = normalize_rad(mlx->player->rotation
				- deg_to_rad(ROT_ANG));
	}
	if (mlx->rgt_press)
	{
		mlx->player->rotation = normalize_rad(mlx->player->rotation
				+ deg_to_rad(ROT_ANG));
	}
}

int	key_press(int keycode, t_mlx *data)
{
	if (keycode == ESC_KEY)
	{
		free_game_data(data);
		exit(0);
	}
	if (keycode == SPACE)
		open_doors(data);
	wasd_move(data, keycode);
	return (0);
}

int	key_realease(int keycode, t_mlx *mlx)
{
	if (keycode == W_KEY)
		mlx->w_press = 0;
	else if (keycode == S_KEY)
		mlx->s_press = 0;
	else if (keycode == A_KEY)
		mlx->a_press = 0;
	else if (keycode == D_KEY)
		mlx->d_press = 0;
	else if (keycode == LEFT_ARROW)
		mlx->lft_press = 0;
	else if (keycode == RIGHT_ARROW)
		mlx->rgt_press = 0;
	else
		return (-1);
	return (0);
}

int	mouse_move(int x, int y, t_mlx *mlx)
{
	(void)y;
	mlx->player->rotation = normalize_rad(deg_to_rad(x * 360
				/ (SCR_WIDTH / 2)));
	return (0);
}
