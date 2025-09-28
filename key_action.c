/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_action.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 10:40:45 by monabati          #+#    #+#             */
/*   Updated: 2025/09/24 16:41:29 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void get_sign(int *d_xy, int *sign)
{
    if (*d_xy > 0)
		*sign = 1;
	else if (*d_xy < 0)
	{
		*sign = -1;
		*d_xy = abs(*d_xy);
	}
	else
		*sign = 0;
}

// void w_key_action(t_mlx *mlx)
// {
// 	int dx;
// 	int dy;
// 	int x_sign;
// 	int y_sign;
	
// 	dx = (int)round(cos(mlx->player->rotation) * MVT_SPD);
// 	dy = (int)round(sin(mlx->player->rotation) * MVT_SPD);

// 	get_sign(&dx, &x_sign);
//     get_sign(&dy, &y_sign);

// 	while(dx > 0 || dy > 0)
// 	{
// 		if (dx > 0 && dy > 0 &&
// 			mlx->map[(int)((mlx->player->y + y_sign) / TILE_SIZE)][(int)((mlx->player->x + x_sign) / TILE_SIZE)] != '1')
// 		{
// 			mlx->player->x += x_sign;
// 			mlx->player->y += y_sign;
// 			dx--;
// 			dy--;
// 		}
// 		else if (dx > 0 &&
// 			mlx->map[(int)((mlx->player->y) / TILE_SIZE)][(int)((mlx->player->x + x_sign) / TILE_SIZE)] != '1')
// 		{
// 			mlx->player->x += x_sign;
// 			dx--;
// 		}
// 		else if (dy > 0 &&
// 			mlx->map[(int)((mlx->player->y + y_sign) / TILE_SIZE)][(int)((mlx->player->x) / TILE_SIZE)] != '1')
// 		{
// 			mlx->player->y += y_sign;
// 			dy--;
// 		}
// 		else
// 			break;
// 	}
// }

// void s_key_action(t_mlx *mlx)
// {
//     int dx;
// 	int dy;
// 	int x_sign;
// 	int y_sign;
	
// 	dx = (int)round(cos(mlx->player->rotation) * MVT_SPD);
// 	dy = (int)round(sin(mlx->player->rotation) * MVT_SPD);

//     get_sign(&dx, &x_sign);
//     get_sign(&dy, &y_sign);

// 	while(dx > 0 || dy > 0)
// 	{
// 		if (dx > 0 && dy > 0 &&
// 			mlx->map[(int)((mlx->player->y - y_sign) / TILE_SIZE)][(int)((mlx->player->x - x_sign) / TILE_SIZE)] != '1')
// 		{
// 			mlx->player->x -= x_sign;
// 			mlx->player->y -= y_sign;
// 			dx--;
// 			dy--;
// 		}
// 		else if (dx > 0 &&
// 			mlx->map[(int)((mlx->player->y) / TILE_SIZE)][(int)((mlx->player->x - x_sign) / TILE_SIZE)] != '1')
// 		{
// 			mlx->player->x -= x_sign;
// 			dx--;
// 		}
// 		else if (dy > 0 &&
// 			mlx->map[(int)((mlx->player->y - y_sign) / TILE_SIZE)][(int)((mlx->player->x) / TILE_SIZE)] != '1')
// 		{
// 			mlx->player->y -= y_sign;
// 			dy--;
// 		}
// 		else
// 			break;
// 	}
// }

// void a_key_action(t_mlx *mlx)
// {
//     int dx;
// 	int dy;
// 	int x_sign;
// 	int y_sign;
	
// 	dx = (int)round(cos(mlx->player->rotation - deg_to_rad(90)) * MVT_SPD);
// 	dy = (int)round(sin(mlx->player->rotation - deg_to_rad(90)) * MVT_SPD);

//     get_sign(&dx, &x_sign);
//     get_sign(&dy, &y_sign);

// 	while(dx > 0 || dy > 0)
// 	{
// 		if (dx > 0 && dy > 0 &&
// 			mlx->map[(int)((mlx->player->y + y_sign) / TILE_SIZE)][(int)((mlx->player->x + x_sign) / TILE_SIZE)] != '1')
// 		{
// 			mlx->player->x += x_sign;
// 			mlx->player->y += y_sign;
// 			dx--;
// 			dy--;
// 		}
// 		else if (dx > 0 &&
// 			mlx->map[(int)((mlx->player->y) / TILE_SIZE)][(int)((mlx->player->x + x_sign) / TILE_SIZE)] != '1')
// 		{
// 			mlx->player->x += x_sign;
// 			dx--;
// 		}
// 		else if (dy > 0 &&
// 			mlx->map[(int)((mlx->player->y + y_sign) / TILE_SIZE)][(int)((mlx->player->x) / TILE_SIZE)] != '1')
// 		{
// 			mlx->player->y += y_sign;
// 			dy--;
// 		}
// 		else
// 			break;
// 	}
// }

// void d_key_action(t_mlx *mlx)
// {
//     int dx;
// 	int dy;
// 	int x_sign;
// 	int y_sign;
	
// 	dx = (int)round(cos(mlx->player->rotation + deg_to_rad(90)) * MVT_SPD);
// 	dy = (int)round(sin(mlx->player->rotation + deg_to_rad(90)) * MVT_SPD);

//     get_sign(&dx, &x_sign);
//     get_sign(&dy, &y_sign);

// 	while(dx > 0 || dy > 0)
// 	{
// 		if (dx > 0 && dy > 0 &&
// 			mlx->map[(int)((mlx->player->y + y_sign) / TILE_SIZE)][(int)((mlx->player->x + x_sign) / TILE_SIZE)] != '1')
// 		{
// 			mlx->player->x += x_sign;
// 			mlx->player->y += y_sign;
// 			dx--;
// 			dy--;
// 		}
// 		else if (dx > 0 &&
// 			mlx->map[(int)((mlx->player->y) / TILE_SIZE)][(int)((mlx->player->x + x_sign) / TILE_SIZE)] != '1')
// 		{
// 			mlx->player->x += x_sign;
// 			dx--;
// 		}
// 		else if (dy > 0 &&
// 			mlx->map[(int)((mlx->player->y + y_sign) / TILE_SIZE)][(int)((mlx->player->x) / TILE_SIZE)] != '1')
// 		{
// 			mlx->player->y += y_sign;
// 			dy--;
// 		}
// 		else
// 			break;
// 	}
// }

void w_key_action(t_mlx *mlx)
{
	int dx;
	int dy;
	int x_sign;
	int y_sign;
	
	dx = (int)round(cos(mlx->player->rotation) * MVT_SPD);
	dy = (int)round(sin(mlx->player->rotation) * MVT_SPD);

	get_sign(&dx, &x_sign);
    get_sign(&dy, &y_sign);



    while(dx > 0)
    {
        if (mlx->map[(int)((mlx->player->y) / TILE_SIZE)][(int)((mlx->player->x + x_sign) / TILE_SIZE)] != '1')
		{
			mlx->player->x += x_sign;
		}
        else
        {
            break;
        }
        dx--;
    }

    while (dy > 0)
    {
        if (mlx->map[(int)((mlx->player->y + y_sign) / TILE_SIZE)][(int)((mlx->player->x) / TILE_SIZE)] != '1')
		{
			mlx->player->y += y_sign;
		}
        else
        {
            break;
        }
        dy--;
    }
}

void s_key_action(t_mlx *mlx)
{
    int dx;
	int dy;
	int x_sign;
	int y_sign;
	
	dx = (int)round(cos(mlx->player->rotation) * MVT_SPD);
	dy = (int)round(sin(mlx->player->rotation) * MVT_SPD);

    get_sign(&dx, &x_sign);
    get_sign(&dy, &y_sign);


    while(dx > 0)
    {
        if (mlx->map[(int)((mlx->player->y) / TILE_SIZE)][(int)((mlx->player->x - x_sign) / TILE_SIZE)] != '1')
		{
			mlx->player->x -= x_sign;
		}
        else
        {
            break;
        }
        dx--;
    }

    while(dy > 0)
    {
        if (mlx->map[(int)((mlx->player->y - y_sign) / TILE_SIZE)][(int)((mlx->player->x) / TILE_SIZE)] != '1')
		{
			mlx->player->y -= y_sign;
		}
        else
        {
            break;
        }
        dy--;
    }
}

void a_key_action(t_mlx *mlx)
{
    int dx;
	int dy;
	int x_sign;
	int y_sign;
	
	dx = (int)round(cos(mlx->player->rotation - deg_to_rad(90)) * MVT_SPD);
	dy = (int)round(sin(mlx->player->rotation - deg_to_rad(90)) * MVT_SPD);

    get_sign(&dx, &x_sign);
    get_sign(&dy, &y_sign);



    while(dx > 0)
    {
        if (mlx->map[(int)((mlx->player->y) / TILE_SIZE)][(int)((mlx->player->x + x_sign) / TILE_SIZE)] != '1')
        {
			mlx->player->x += x_sign;
		}
        else
        {
            break;
        }
        dx--;
    }

    while(dy > 0)
    {
        if (mlx->map[(int)((mlx->player->y + y_sign) / TILE_SIZE)][(int)((mlx->player->x) / TILE_SIZE)] != '1')
		{
			mlx->player->y += y_sign;
		}
        else
        {
            break;
        }
        dy--;
    }
}

void d_key_action(t_mlx *mlx)
{
    int dx;
	int dy;
	int x_sign;
	int y_sign;
	
	dx = (int)round(cos(mlx->player->rotation + deg_to_rad(90)) * MVT_SPD);
	dy = (int)round(sin(mlx->player->rotation + deg_to_rad(90)) * MVT_SPD);

    get_sign(&dx, &x_sign);
    get_sign(&dy, &y_sign);

    while(dx > 0)
    {
        if (mlx->map[(int)((mlx->player->y) / TILE_SIZE)][(int)((mlx->player->x + x_sign) / TILE_SIZE)] != '1')
		{
			mlx->player->x += x_sign;
		}
        else
        {
            break;
        }
        dx--;
    }

    while(dy > 0)
    {
        if (mlx->map[(int)((mlx->player->y + y_sign) / TILE_SIZE)][(int)((mlx->player->x) / TILE_SIZE)] != '1')
		{
			mlx->player->y += y_sign;
		}
        else
        {
            break;
        }
        dy--;
    }
}
