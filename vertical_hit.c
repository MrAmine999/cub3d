/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vertical_hit.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 14:08:58 by monabati          #+#    #+#             */
/*   Updated: 2025/08/27 16:02:13 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	find_vertical_hit(t_mlx *mlx, double angle, int *x, int *y)
{
	(void)x;
	(void)y;
	double	x_intercept;
	double	y_intercept;
	// double	x_step;
	// double	y_step;

	// double deg = rad_to_deg(angle);

	if (fabs(cos(angle)) < 1e-6)
	{
	    *x = -1;
	    *y = -1;
	    return;
	}

	if (cos(angle) < 0)
		x_intercept = floor(mlx->player->x / TILE_SIZE) * TILE_SIZE - 1e-6;
	else if (cos(angle) > 0)
		x_intercept = floor(mlx->player->x / TILE_SIZE) * TILE_SIZE + TILE_SIZE;
	else
	{
		*x = -1; 
		*y = -1;
		return ;
	}

	y_intercept = mlx->player->y + (x_intercept - mlx->player->x) * tan(angle);
	
		
	*x = x_intercept;
	*y = y_intercept;
	// printf("ver >> %f\n", x_intercept / TILE_SIZE); 
}
