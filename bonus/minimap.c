/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 12:19:26 by monabati          #+#    #+#             */
/*   Updated: 2025/10/01 14:32:14 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

#define MINI_TILE 18
#define MINI_MAP_WIDTH 30
#define MINI_MAP_HEIGHT 16

static void	render_map2(t_mlx *mlx, t_minimap minimap, t_square sq)
{
	if (mlx->map[minimap.y_map][minimap.x_map] == '1')
	{
		sq.size = MINI_TILE;
		sq.x = minimap.mini_map_x * MINI_TILE;
		sq.y = minimap.mini_map_y * MINI_TILE;
		draw_square(mlx->img, sq, 0xFFFFFF);
	}
	if (mlx->map[minimap.y_map][minimap.x_map] == 'D')
	{
		sq.size = MINI_TILE;
		sq.x = minimap.mini_map_x * MINI_TILE;
		sq.y = minimap.mini_map_y * MINI_TILE;
		draw_square(mlx->img, sq, 0x00FFFF);
	}
	if (mlx->map[minimap.y_map][minimap.x_map] == 'd')
	{
		sq.size = MINI_TILE;
		sq.x = minimap.mini_map_x * MINI_TILE;
		sq.y = minimap.mini_map_y * MINI_TILE;
		draw_square(mlx->img, sq, 0xFFFF00);
	}
}

static void	render_map(t_mlx *mlx, t_minimap minimap, t_square sq)
{
	while (minimap.mini_map_y <= MINI_MAP_HEIGHT)
	{
		minimap.mini_map_x = 1;
		minimap.x_map = minimap.x_tmp;
		while (minimap.mini_map_x <= MINI_MAP_WIDTH)
		{
			if (minimap.x_map >= 0 && minimap.x_map <= mlx->map_x_max
				&& minimap.y_map >= 0 && minimap.y_map < mlx->map_y_max)
			{
				render_map2(mlx, minimap, sq);
			}
			minimap.mini_map_x++;
			minimap.x_map++;
		}
		minimap.y_map++;
		minimap.mini_map_y++;
	}
}

static void	player(t_mlx *mlx, t_square sq)
{
	t_line	ln;

	sq.size = MINI_TILE;
	sq.x = ((MINI_MAP_WIDTH / 2) + 1) * MINI_TILE;
	sq.y = ((MINI_MAP_HEIGHT / 2) + 1) * MINI_TILE;
	draw_square(mlx->img, sq, 0xFF0000);
	sq.x += MINI_TILE / 2;
	sq.y += MINI_TILE / 2;
	ln.x_start = sq.x;
	ln.y_start = sq.y;
	ln.x_finish = sq.x + cos(mlx->player->rotation) * 50;
	ln.y_finish = sq.y + sin(mlx->player->rotation) * 50;
	draw_line(mlx->img, ln, 0xff0000);
}

void	minimap(t_mlx *mlx)
{
	t_square	sq;
	t_minimap	minimap;

	minimap.mini_map_y = 1;
	minimap.x_map = (mlx->player->x / TILE_SIZE) - (MINI_MAP_WIDTH / 2);
	minimap.x_tmp = (mlx->player->x / TILE_SIZE) - (MINI_MAP_WIDTH / 2);
	minimap.y_map = (mlx->player->y / TILE_SIZE) - (MINI_MAP_HEIGHT / 2);
	while (minimap.mini_map_y <= MINI_MAP_HEIGHT)
	{
		minimap.mini_map_x = 1;
		while (minimap.mini_map_x <= MINI_MAP_WIDTH)
		{
			sq.size = MINI_TILE;
			sq.x = minimap.mini_map_x * MINI_TILE;
			sq.y = minimap.mini_map_y * MINI_TILE;
			draw_square(mlx->img, sq, 0x0);
			minimap.mini_map_x++;
		}
		minimap.mini_map_y++;
	}
	minimap.mini_map_y = 1;
	render_map(mlx, minimap, sq);
	player(mlx, sq);
}
