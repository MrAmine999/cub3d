/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdazia <hdazia@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 16:11:23 by monabati          #+#    #+#             */
/*   Updated: 2025/09/28 10:12:25 by hdazia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// void	cast_rays(t_mlx *mlx)
// {
// 	double rays_angle;//this for rays for start to end
// 	double rot_angl;//for rotation angle betwin rays
// 	int i;
// 	t_line line;

// 	line.x_start = mlx->player->x;
// 	line.y_start = mlx->player->y;

// 	rays_angle = normalize_rad(mlx->player->rotation - deg_to_rad(FOV / 2));
// 	rot_angl = deg_to_rad((double)FOV / SCR_WIDTH);
// 	i = 0;

// 	// double dis_plan = (SCR_WIDTH / 2) / tan(deg_to_rad(FOV / 2));
// 	// printf("distence to projection plan = %f\n",dis_plan);

// 	// double proj_wall_height = (TILE_SIZE / ray_lenght) * dis_plan;
	
// 	while (i < SCR_WIDTH)
// 	{
// 		ray_casting(mlx, rays_angle, &line.x_finish, &line.y_finish);
// 		draw_line(mlx->img, line, 0xFF0000);
// 		rays_angle = normalize_rad(rays_angle + rot_angl);
// 		// printf("ray %d  distance %f\n", i, sqrt(pow(line.x_finish - mlx->player->x, 2) + pow(line.y_finish - mlx->player->y, 2)));
// 		i++;
// 	}
// }

int game_loop(t_mlx *mlx)
{
	player_movement(mlx);
	
	mlx->img->img = mlx_new_image(mlx->mlx, SCR_WIDTH, SCR_HEIGHT);
	mlx->img->addr = mlx_get_mlx_addr(mlx->img->img, &mlx->img->bits_per_pixel, &mlx->img->line_length, &mlx->img->endian);
	if (!mlx->img->addr)
	{
		free_game_data(mlx);
		exit(42);
	}
	render_walls(mlx);
	
	//rending gun =------
	render_gun(mlx);

	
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
/*
void f()
{
 	system("leaks cub3D");
}*/

int main(int ac, char **av)
{
 //	atexit(f);
	t_mlx *mlx;

    if (ac != 2)
    {
        ft_putendl_fd("Usage: ./cub3D [.cub file]", 2);
        return  (-1);
    }
    if (check_argc_parsing(ac ,av) == -1)
    {
        ft_putendl_fd("Usage: ./cub3D [.cub file]", 2);
        return (-1);
    }

	mlx = parsing_parsing(ac, av);

	mlx->mlx = mlx_init();
	if (!mlx->mlx)
	{
		ft_gc_free_all_parsing();		
		exit(1);
	}

	mlx->win = mlx_new_window(mlx->mlx, SCR_WIDTH, SCR_HEIGHT, "cub3D");
	
	if (!mlx->win)
	{
		mlx_destroy_display(mlx->mlx);
		free(mlx->mlx);
		ft_gc_free_all_parsing();		
		exit(1);
	}
	
	if (uplode_all_guns(mlx) == 1)
	{
		mlx_clear_window(mlx->mlx, mlx->win);
		mlx_destroy_window(mlx->mlx, mlx->win);
		mlx_destroy_display(mlx->mlx);
		free(mlx->mlx);
		ft_gc_free_all_parsing();		
		exit(1);
	}



	mlx_hook(mlx->win, 2, 1L << 0, key_press, mlx);
	mlx_hook(mlx->win, 3, 1L << 1, key_realease, mlx);
	mlx_hook(mlx->win, 17, 0, exit_game, mlx);
	mlx_loop_hook(mlx->mlx, game_loop, mlx);
	mlx_loop(mlx->mlx);
	
}
