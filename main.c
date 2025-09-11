/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 16:11:23 by monabati          #+#    #+#             */
/*   Updated: 2025/09/11 11:44:33 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int game_loop(t_mlx *mlx)
{
	// printf("%d %d %d %d %d %d\n", mlx->w_press,mlx->a_press,mlx->s_press,mlx->d_press,mlx->lft_press,mlx->rgt_press);
	
	player_movement(mlx);

	mlx->img->img = mlx_new_image(mlx->mlx, SCR_WIDTH, SCR_HEIGHT);
	mlx->img->addr = mlx_get_data_addr(mlx->img->img, &mlx->img->bits_per_pixel, &mlx->img->line_length, &mlx->img->endian);
	if (!mlx->img->addr)
		exit(42);
	

	render_walls(mlx);

	
	// t_square sq;
	// for(int i = 0; mlx->map[i]; i++)
	// {
	// 	for(int j = 0; mlx->map[i][j]; j++)
	// 	{
	// 		if (mlx->map[i][j] == '1')
	// 		{
	// 			sq.size = TILE_SIZE;
	// 			sq.x = j * TILE_SIZE;
	// 			sq.y = i * TILE_SIZE;
	// 			draw_square(mlx->img, sq, 0x00FFFF);
	// 		}
	// 	}
	// }

    // draw grid (empty square!)
	// for(int i = 0; mlx->map[i]; i++)
	// {
	// 	for(int j = 0; mlx->map[i][j]; j++)
	// 	{
	// 		sq.x = j * TILE_SIZE;
	// 		sq.y = i * TILE_SIZE;
	// 		draw_empty_square(mlx->img, sq, 0xFFFFFF);
	// 	}
	// }


	// t_circle cr;//player

	// cr.x = mlx->player->x;
	// cr.y = mlx->player->y;
	// cr.radius = 5;
	// draw_circle(mlx->img, cr, 0x00FF00);

	// t_line ln;
	// ln.x_start = mlx->player->x;
	// ln.y_start = mlx->player->y;
	// ln.x_finish = mlx->player->x + cos(mlx->player->rotation) * 50;
	// ln.y_finish = mlx->player->y + sin(mlx->player->rotation) * 50;

	// draw_line(mlx->img, ln, 0xFF0000);

	
	// cast_rays(mlx);


	mlx_put_image_to_window(mlx->mlx, mlx->win, mlx->img->img, 0, 0);
	mlx_destroy_image(mlx->mlx, mlx->img->img);

	// usleep(2000);
	return 0;
}

// void f()
// {
// 	system("leaks cub3D");
// }

int main(int ac, char **av)
{
	// atexit(f);
	t_mlx *mlx;

	if (ac != 2)
		return (write(2, "map needed!\n", 12), 1);

	mlx = mini_parsing(av[1]);
	
	mlx->mlx = mlx_init();
	if (!mlx->mlx)
	{
		// need to free data etc...
		exit(1);
	}
	mlx->win = mlx_new_window(mlx->mlx, SCR_WIDTH, SCR_HEIGHT, "cub3D");
	if (!mlx->win)
	{
		// need to free data etc...
		exit(1);
	}
	// printf("%f\n", round(1.5));
	mlx_hook(mlx->win, 2, 1L << 0, key_hook, mlx);
	mlx_hook(mlx->win, 3, 1L << 1, key_realease, mlx);
	mlx_hook(mlx->win, 17, 0, exit_game, mlx);
	mlx_loop_hook(mlx->mlx, game_loop, mlx);
	mlx_loop(mlx->mlx);
	
}
