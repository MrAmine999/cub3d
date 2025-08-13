/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shapes.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 11:53:27 by monabati          #+#    #+#             */
/*   Updated: 2025/08/13 11:58:09 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	draw_line(t_data *data, t_line line, int color)
{
	int		steps;
	float	x;
	float	y;
	int		i;

	line.distance_x = line.x_finish - line.x_start;
	line.distance_y = line.y_finish - line.y_start;
	x = line.x_start;
	y = line.y_start;
	if (fabs(line.distance_x) > fabs(line.distance_y))
		steps = fabs(line.distance_x);
	else
		steps = fabs(line.distance_y);

	line.distance_x = line.distance_x / steps;
	line.distance_y = line.distance_y / steps;

	i = 0;
	while (i <= steps)
	{
		mlx_pixel_put(data->mlx, data->win, round(x), round(y), color);
		x += line.distance_x;
		y += line.distance_y;
		i++;
	}
}

void	draw_circle(t_data *data, t_circle circle, int color)
{
	int	x1;
	int	y1;

	y1 = -circle.radius;
	while (y1 <= circle.radius)
	{
		x1 = -circle.radius;
		while (x1 <= circle.radius)
		{
			if (x1 * x1 + y1 * y1 <= circle.radius * circle.radius)
			{
				if (!(x1 + circle.x < 0) || !(y1 + circle.y < 0)
					|| (x1 > SCR_WIDTH) || (y1 > SCR_HEIGHT))
					mlx_pixel_put(data->mlx, data->win,
						x1 + circle.x, y1 + circle.y, color);
			}
			x1++;
		}
		y1++;
	}
}

void	draw_rectangle(t_data *data, t_rectangle rectangle, int color)
{
	int	i;
	int	j;

	i = 0;
	while (i < rectangle.w)
	{
		j = 0;
		while (j < rectangle.h)
		{
			mlx_pixel_put(data->mlx, data->win, rectangle.x + i, rectangle.y + j, color);
			j++;
		}
		i++;
	}
}

void	draw_square(t_data *data, t_square square, int color)
{
	int i;
	int j;

	i = 0;
	while (i < square.size)
	{
		j = 0;
		while (j < square.size)
		{
			mlx_pixel_put(data->mlx, data->win, square.x + i, square.y + j, color);
			j++;
		}
		i++;
	}
}

// int scene(t_data *data)
// {
// 	t_line line;
// 	line.x_start = 100;
// 	line.y_start = 100;
// 	line.x_finish = 500;
// 	line.y_finish = 100;

// 	t_circle circle;
// 	circle.x = 100;
// 	circle.y = 100;
// 	circle.radius = 5;

// 	draw_line(data, line, 0x00FF00);
// 	draw_circle(data, circle, 0xFF0000);
// 	return 0;
// }

// int scene(t_data *data)
// {
// 	t_rectangle rect;

// 	rect.x = 32;
// 	rect.y = 32;
// 	rect.h = 50;
// 	rect.w = 500;
	
// 	draw_rectangle(data, rect, 0xFF0000);

// 	t_square sq;
// 	sq.size = 32;
// 	sq.x = 100;
// 	sq.y = 100;
	
// 	draw_square(data, sq, 0x00FF00);
// 	return 0;
// }

// int	main()
// {
// 	// t_line line;
// 	// line.x_start = 100;
// 	// line.y_start = 100;
// 	// line.x_finish = 500;
// 	// line.y_finish = 100;

// 	// t_circle circle;
// 	// circle.x = 100;
// 	// circle.y = 100;
// 	// circle.radius = 5;

// 	t_data data;
// 	data.mlx = mlx_init();
// 	data.win = mlx_new_window(data.mlx, SCR_WIDTH, SCR_HEIGHT, "test");


// 	// draw_line(&data, line, 0x00FF00);
// 	// draw_circle(&data, circle, 0xFF0000);
// 	mlx_loop_hook(data.mlx, scene, &data);
	
// 	mlx_loop(data.mlx);
// }
