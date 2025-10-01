/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_action.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 10:40:45 by monabati          #+#    #+#             */
/*   Updated: 2025/10/01 13:53:25 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

void	key_get_sign(int *d_xy, int *sign)
{
	if (*d_xy > 0)
		*sign = 1;
	else if (*d_xy < 0)
	{
		*sign = -1;
		*d_xy = abs(*d_xy);
	}
	else
		*sign = 0;
}

static void	w_move(t_mlx *mlx, int dx, int dy)
{
	int	x_sign;
	int	y_sign;

	key_get_sign(&dx, &x_sign);
	key_get_sign(&dy, &y_sign);
	while (dx > 0)
	{
		if (mlx->map[(int)((mlx->player->y) / TILE_SIZE)]
			[(int)((mlx->player->x + (x_sign * 5)) / TILE_SIZE)] != '1' &&
			mlx->map[(int)((mlx->player->y) / TILE_SIZE)]
			[(int)((mlx->player->x + (x_sign * 5)) / TILE_SIZE)] != 'D')
			(1) && (mlx->player->x += x_sign, dx--);
		else
			break ;
	}
	while (dy > 0)
	{
		if (mlx->map[(int)((mlx->player->y + (y_sign * 5)) / TILE_SIZE)]
			[(int)((mlx->player->x) / TILE_SIZE)] != '1' &&
			mlx->map[(int)((mlx->player->y + (y_sign * 5)) / TILE_SIZE)]
			[(int)((mlx->player->x) / TILE_SIZE)] != 'D')
			(1) && (mlx->player->y += y_sign, dy--);
		else
			break ;
	}
}

void	w_key_action(t_mlx *mlx)
{
	int	dx;
	int	dy;

	dx = (int)round(cos(mlx->player->rotation) * MVT_SPD);
	dy = (int)round(sin(mlx->player->rotation) * MVT_SPD);
	w_move(mlx, dx, dy);
}

static void	s_move(t_mlx *mlx, int dx, int dy)
{
	int	x_sign;
	int	y_sign;

	key_get_sign(&dx, &x_sign);
	key_get_sign(&dy, &y_sign);
	while (dx > 0)
	{
		if (mlx->map[(int)((mlx->player->y) / TILE_SIZE)]
			[(int)((mlx->player->x - (x_sign * 5)) / TILE_SIZE)] != '1' &&
			mlx->map[(int)((mlx->player->y) / TILE_SIZE)]
			[(int)((mlx->player->x - (x_sign * 5)) / TILE_SIZE)] != 'D')
			(1) && (mlx->player->x -= x_sign, dx--);
		else
			break ;
	}
	while (dy > 0)
	{
		if (mlx->map[(int)((mlx->player->y - (y_sign * 5)) / TILE_SIZE)]
			[(int)((mlx->player->x) / TILE_SIZE)] != '1' &&
			mlx->map[(int)((mlx->player->y - (y_sign * 5)) / TILE_SIZE)]
			[(int)((mlx->player->x) / TILE_SIZE)] != 'D')
			(1) && (mlx->player->y -= y_sign, dy--);
		else
			break ;
	}
}

void	s_key_action(t_mlx *mlx)
{
	int	dx;
	int	dy;

	dx = (int)round(cos(mlx->player->rotation) * MVT_SPD);
	dy = (int)round(sin(mlx->player->rotation) * MVT_SPD);
	s_move(mlx, dx, dy);
}
