/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdazia <hdazia@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 16:11:23 by monabati          #+#    #+#             */
/*   Updated: 2025/10/05 12:03:20 by hdazia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mendatory/cub3d.h"

int	game_loop(t_mlx *mlx)
{
	player_movement(mlx);
	mlx->img->img = mlx_new_image(mlx->mlx, SCR_WIDTH, SCR_HEIGHT);
	if (!mlx->img->img)
	{
		ft_putendl_fd("Error: error creating mlx img!\n", 2);
		free_game_data(mlx);
		exit(42);
	}
	mlx->img->addr = mlx_get_mlx_addr(mlx->img->img, &mlx->img->bits_per_pixel,
			&mlx->img->line_length, &mlx->img->endian);
	if (!mlx->img->addr)
	{
		mlx_destroy_image(mlx->mlx, mlx->img->img);
		ft_putendl_fd("Error: error getting mlx img data!\n", 2);
		free_game_data(mlx);
		exit(42);
	}
	render_walls(mlx);
	mlx_put_image_to_window(mlx->mlx, mlx->win, mlx->img->img, 0, 0);
	mlx_destroy_image(mlx->mlx, mlx->img->img);
	return (0);
}

void	mlx_win_init(t_mlx *mlx)
{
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
}

int	main(int ac, char **av)
{
	t_mlx	*mlx;

	if (ac != 2)
	{
		ft_putendl_fd("Usage: ./cub3D [.cub file]", 2);
		exit (1);
	}
	if (check_argc_parsing(ac, av) == -1)
	{
		ft_putendl_fd("Usage: ./cub3D [.cub file]", 2);
		exit (1);
	}
	mlx = parsing_parsing(av);
	if (mlx == NULL)
		exit (1);
	mlx_win_init(mlx);
	mlx_hook(mlx->win, 2, 1L << 0, key_press, mlx);
	mlx_hook(mlx->win, 3, 1L << 1, key_realease, mlx);
	mlx_hook(mlx->win, 17, 0, exit_game, mlx);
	mlx_loop_hook(mlx->mlx, game_loop, mlx);
	mlx_loop(mlx->mlx);
	return (0);
}
