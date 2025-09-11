/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_hook.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 10:10:24 by monabati          #+#    #+#             */
/*   Updated: 2025/09/11 12:02:30 by monabati         ###   ########.fr       */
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

int	wasd_move(t_mlx *mlx, int keycode)
{
	if (keycode == W_KEY)
	{
		// w_key_action(mlx);
		mlx->w_press = 1;
	}
	else if (keycode == S_KEY)
	{
		// s_key_action(mlx);
		mlx->s_press = 1;
	}
	else if (keycode == A_KEY)
	{
		// a_key_action(mlx);
		mlx->a_press = 1;
	}
	else if (keycode == D_KEY)
	{
		// d_key_action(mlx);
		mlx->d_press = 1;	
	}
	else if (keycode == LEFT_ARROW)
	{
		mlx->lft_press = 1;
	}
	else if (keycode == RIGHT_ARROW)
	{
		mlx->rgt_press = 1;
	}
	else
		return (-1);
	return (0);
}

// void	rotation_move(t_mlx *mlx, int keycode)
// {
// 	if (keycode == LEFT_ARROW)
// 		mlx->player->rotation = normalize_rad(mlx->player->rotation - deg_to_rad(ROT_ANG));
	
// 	if (keycode == RIGHT_ARROW)
// 		mlx->player->rotation = normalize_rad(mlx->player->rotation + deg_to_rad(ROT_ANG));
// }


//to be rendred
void player_movement(t_mlx *mlx)
{
	if (mlx->w_press)
	{
		w_key_action(mlx);
	}
	if (mlx->a_press)
	{
		a_key_action(mlx);
	}
	if (mlx->s_press)
	{
		s_key_action(mlx);
	}
	if (mlx->d_press)
	{
		d_key_action(mlx);
	}
	if (mlx->lft_press)
	{
		mlx->player->rotation = normalize_rad(mlx->player->rotation - deg_to_rad(ROT_ANG));
	}
	if (mlx->rgt_press)
	{
		mlx->player->rotation = normalize_rad(mlx->player->rotation + deg_to_rad(ROT_ANG));
	}
}

int	key_hook(int keycode, t_mlx *data)
{
	if (keycode == ESC_KEY)
	{
		free_game_data(data);
		exit(0);
	}
	wasd_move(data, keycode);
	// if (wasd_move(data, keycode) == 0)
	// 	return (0);
	// else
	// 	rotation_move(data, keycode);
	return (0);
}

int key_realease(int keycode, t_mlx *mlx)
{
	if (keycode == W_KEY)
	{
		// w_key_action(mlx);
		mlx->w_press = 0;
	}
	else if (keycode == S_KEY)
	{
		// s_key_action(mlx);
		mlx->s_press = 0;
	}
	else if (keycode == A_KEY)
	{
		// a_key_action(mlx);
		mlx->a_press = 0;
	}
	else if (keycode == D_KEY)
	{
		// d_key_action(mlx);
		mlx->d_press = 0;	
	}
	else if (keycode == LEFT_ARROW)
	{
		mlx->lft_press = 0;
	}
	else if (keycode == RIGHT_ARROW)
	{
		mlx->rgt_press = 0;
	}
	else
		return (-1);
	return (0);
}

int exit_game(t_mlx *mlx)
{
	free_game_data(mlx);
	exit(0);
	return (0);
}