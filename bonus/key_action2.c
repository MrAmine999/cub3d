/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_action2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 10:10:05 by monabati          #+#    #+#             */
/*   Updated: 2025/10/01 13:53:56 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static void	a_move(t_mlx *mlx, int dx, int dy)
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

void	a_key_action(t_mlx *mlx)
{
	int	dx;
	int	dy;

	dx = (int)round(cos(mlx->player->rotation - deg_to_rad(90)) * MVT_SPD);
	dy = (int)round(sin(mlx->player->rotation - deg_to_rad(90)) * MVT_SPD);
	a_move(mlx, dx, dy);
}

static void	d_move(t_mlx *mlx, int dx, int dy)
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

void	d_key_action(t_mlx *mlx)
{
	int	dx;
	int	dy;

	dx = (int)round(cos(mlx->player->rotation + deg_to_rad(90)) * MVT_SPD);
	dy = (int)round(sin(mlx->player->rotation + deg_to_rad(90)) * MVT_SPD);
	d_move(mlx, dx, dy);
}
