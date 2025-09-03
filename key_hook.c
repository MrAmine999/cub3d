/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_hook.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 10:10:24 by monabati          #+#    #+#             */
/*   Updated: 2025/09/03 17:48:03 by monabati         ###   ########.fr       */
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

int	check_keycode(int keycode, int *dx, int *dy)
{
	*dx = 0;
	*dy = 0;
	if (keycode == W_KEY)
		*dy = -1;
	else if (keycode == S_KEY)
		*dy = 1;
	else if (keycode == A_KEY)
		*dx = -1;
	else if (keycode == D_KEY)
		*dx = 1;
	else
		return (-1);
	return (0);
}

// int	wasd_move(t_mlx *mlx, int keycode)
// {
// 	int dx;
// 	int dy;
// 	int px;
// 	int py;
// 	int i;

// 	if (check_keycode(keycode, &dx, &dy) == -1)
// 		return (-1);
// 	i = 0;
// 	while (i < MVT_SPD)
// 	{
// 		px = (int)((mlx->player->x + (i * dx)) / TILE_SIZE);
// 		py = (int)((mlx->player->y + (i * dy)) / TILE_SIZE);

// 		if (mlx->map[py][px] == '1')
// 		{
// 			i--;
// 			break ;
// 		}
// 		i++;
// 	}
// 	mlx->player->x += (i * dx);
// 	mlx->player->y += (i * dy);
// 	return (0);
// }

void	rotation_move(t_mlx *mlx, int keycode)
{
	if (keycode == LEFT_ARROW)
		mlx->player->rotation = normalize_rad(mlx->player->rotation - deg_to_rad(ROT_ANG));
	else if (keycode == RIGHT_ARROW)
		mlx->player->rotation = normalize_rad(mlx->player->rotation + deg_to_rad(ROT_ANG));
	else if (keycode == UP_ARROW)
		mlx->player->rotation = 0;
}

int	wasd_move(t_mlx *mlx, int keycode)
{
	double x;
	double y;

	if (keycode == W_KEY)
	{
		x = mlx->player->x + cos(mlx->player->rotation) * MVT_SPD;
		y = mlx->player->y + sin(mlx->player->rotation) * MVT_SPD;
		mlx->player->x = (int)x;
		mlx->player->y = (int)y;
		printf("%d %d\n", (int)x / TILE_SIZE, (int)y / TILE_SIZE);
	}
	else if (keycode == S_KEY)
	{
		x = mlx->player->x - cos(mlx->player->rotation) * MVT_SPD;
		y = mlx->player->y - sin(mlx->player->rotation) * MVT_SPD;
		mlx->player->x = (int)x;
		mlx->player->y = (int)y;
		printf("%d %d\n", (int)x / TILE_SIZE, (int)y / TILE_SIZE);
	}
	else if (keycode == A_KEY)
	{
		x = mlx->player->x + cos(mlx->player->rotation - deg_to_rad(90)) * MVT_SPD;
		y = mlx->player->y + sin(mlx->player->rotation - deg_to_rad(90)) * MVT_SPD;
		mlx->player->x = (int)x;
		mlx->player->y = (int)y;
		printf("%d %d\n", (int)x / TILE_SIZE, (int)y / TILE_SIZE);
	}
	else if (keycode == D_KEY)
	{
		x = mlx->player->x + cos(mlx->player->rotation + deg_to_rad(90)) * MVT_SPD;
		y = mlx->player->y + sin(mlx->player->rotation + deg_to_rad(90)) * MVT_SPD;
		mlx->player->x = (int)x;
		mlx->player->y = (int)y;
		printf("%d %d\n", (int)x / TILE_SIZE, (int)y / TILE_SIZE);
	}
	else
		return -1;
	return (0);
}

int	key_hook(int keycode, t_mlx *data)
{
	if (keycode == ESC_KEY)
	{
		free_game_data(data);
		exit(0);
	}
	if (wasd_move(data, keycode) == 0)
		return (0);
	else
		rotation_move(data, keycode);
	return (0);
}
