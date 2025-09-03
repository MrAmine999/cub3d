/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shapes.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 11:48:13 by monabati          #+#    #+#             */
/*   Updated: 2025/09/03 10:59:00 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	my_mlx_pixel_put(t_img *img, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || x >= SCR_WIDTH)
		return;
	if (y < 0 || y >= SCR_HEIGHT)
		return;
	dst = img->addr + (y * img->line_length + x * (img->bits_per_pixel / 8));
	// fprintf(stderr, "x = %d y = %d\n", x, y);
	*(unsigned int*)dst = color;
}

void	draw_line(t_img *img, t_line line, int color)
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
		my_mlx_pixel_put(img, (int)round(x), (int)round(y), color);
		x += line.distance_x;
		y += line.distance_y;
		i++;
	}
}

// void draw_line(t_img *img, t_line line, int color)
// {
//     line.distance_x = line.x_finish - line.x_start;
// 	line.distance_y = line.y_finish - line.y_start;
//     double length = sqrt(line.distance_x * line.distance_x + line.distance_y * line.distance_y);

//     if (length < 0.001) // Very short line, just draw one pixel
//     {
//         my_mlx_pixel_put(img, (int)round(line.x_start), (int)round(line.y_start), color);
//         return;
//     }

//     int steps = (int)ceil(length);
//     double x_step = line.distance_x / steps;
//     double y_step = line.distance_y / steps;

//     double x = line.x_start;
//     double y = line.y_start;

//     for (int i = 0; i <= steps; i++)
//     {
//         my_mlx_pixel_put(img, (int)round(x), (int)round(y), color);
//         x += x_step;
//         y += y_step;
//     }
// }

void	draw_circle(t_img *img, t_circle circle, int color)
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
				my_mlx_pixel_put(img, x1 + circle.x, y1 + circle.y, color);
			}
			x1++;
		}
		y1++;
	}
}

void	draw_rectangle(t_img *img, t_rectangle rectangle, int color)
{
	int	i;
	int	j;

	i = 0;
	while (i < rectangle.w)
	{
		j = 0;
		while (j < rectangle.h)
		{
			my_mlx_pixel_put(img, rectangle.x + i, rectangle.y + j, color);
			j++;
		}
		i++;
	}
}

void	draw_square(t_img *img, t_square square, int color)
{
	int i;
	int j;

	i = 0;
	while (i < square.size)
	{
		j = 0;
		while (j < square.size)
		{
			my_mlx_pixel_put(img, square.x + i, square.y + j, color);
			j++;
		}
		i++;
	}
}

void	draw_empty_square(t_img *img, t_square square, int color)
{
	int i;
	int j;

	i = 0;
	while (i < square.size)
	{
		j = 0;
		while (j < square.size)
		{
			if (i == 0 || i == square.size -1 || j == 0 || j == square.size -1)
			my_mlx_pixel_put(img, square.x + i, square.y + j, color);
			j++;
		}
		i++;
	}
}


// int main()
// {
// 	void *mlx = mlx_init();
// 	void *win = mlx_new_window(mlx, 400, 400, "test");
// 	t_img img;
// 	img.img = mlx_new_image(mlx, 400, 400);
// 	img.addr = mlx_get_data_addr(img.img, &img.bits_per_pixel, &img.line_length, &img.endian);
	
// 	t_square sq;
// 	sq.size = 32;
// 	sq.x = 0;
// 	sq.y = 0;
// 	draw_empty_square(&img, sq, 0xFFFFFF);

// 	sq.x = 32;
// 	sq.y = 0;
// 	draw_empty_square(&img, sq, 0xFFFFFF);
// 	sq.x = 64;
// 	sq.y = 0;
// 	draw_empty_square(&img, sq, 0xFFFFFF);
// 	mlx_put_image_to_window(mlx, win, img.img, 0, 0);

// 	mlx_loop(mlx);
// }
// int micki_mouse(t_data *data)
// {
//     static long cl = 0x000000;
    
//     t_circle cr;

//     cr.x = 200;
//     cr.y = 200;
//     cr.radius = 100;

//     draw_circle(&data->img, cr, cl);

// 	cr.x = 100;
//     cr.y = 100;
//     cr.radius = 50;
// 	draw_circle(&data->img, cr, cl);
    
// 	cr.x = 300;
//     cr.y = 100;
//     cr.radius = 50;
// 	draw_circle(&data->img, cr, cl);

// 	cr.x = 225;
//     cr.y = 170;
//     cr.radius = 20;
// 	draw_circle(&data->img, cr, 0x000000);

// 	cr.x = 170;
//     cr.y = 170;
//     cr.radius = 20;
// 	draw_circle(&data->img, cr, 0x000000);
	
// 	mlx_clear_window(data->mlx, data->win);
//     mlx_put_image_to_window(data->mlx, data->win, data->img.img, 0, 0);
//     if (cl < 0xFFFFFF)
//         cl += 1000;
//     else
//         cl = 0x000000;
// 	printf("%lx\n", cl);
// 	usleep(2000);
//     return 0;
// }

// int main()
// {
//     t_data data;

//     data.mlx = mlx_init();
//     data.win = mlx_new_window(data.mlx, 400, 400, "test");

//     data.img.img = mlx_new_image(data.mlx, 400, 400);
    
//     data.img.addr = mlx_get_data_addr(data.img.img, &data.img.bits_per_pixel, &data.img.line_length, &data.img.endian);
    
//     mlx_loop_hook(data.mlx, micki_mouse, &data);

//     mlx_loop(data.mlx);
// }