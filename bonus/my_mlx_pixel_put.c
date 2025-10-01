/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   my_mlx_pixel_put.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 11:48:13 by monabati          #+#    #+#             */
/*   Updated: 2025/10/01 17:43:24 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

void	my_mlx_pixel_put(t_img *img, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || x >= SCR_WIDTH)
		return ;
	if (y < 0 || y >= SCR_HEIGHT)
		return ;
	dst = img->addr + (y * img->line_length + x * (img->bits_per_pixel / 8));
	*(unsigned int *)dst = color;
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

void	draw_square(t_img *img, t_square square, int color)
{
	int	i;
	int	j;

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
