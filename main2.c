#include "cub3d.h"

int check_wall_hit(t_mlx *mlx, double x, double y)
{
	int x_map;
	int y_map;

	x_map = (int)x;
	y_map = (int)y;
	
	if (x_map / TILE_SIZE <= mlx->map_x_max && x_map >= 0
		&& y_map / TILE_SIZE < mlx->map_y_max && y_map >= 0)
	{
		printf("cheking x = %d & y = %d     %d  %d\n", x_map / TILE_SIZE, y_map / TILE_SIZE,  mlx->map_x_max, mlx->map_y_max);
		if (mlx->map[y_map / TILE_SIZE][x_map / TILE_SIZE] == '1')
		{
			printf("\001\x1b[33m\002HITTT!!! in x = %d  y = %d\n\001\x1b[0m\002", x_map / TILE_SIZE, y_map /TILE_SIZE);
			return (1);
		}
	}
	return (0);
}

// void find_horizontal_inter(t_mlx *mlx, int *x, int *y)
// {
// 	double y_intercept;
// 	double x_intercept;


// 	if (sin(mlx->player->rotation) < 0)
// 	{
// 		y_intercept = floor(mlx->player->y / TILE_SIZE) * TILE_SIZE - 1e-6;
// 	}
// 	else if (sin(mlx->player->rotation) > 0)
// 	{
// 		y_intercept = floor(mlx->player->y / TILE_SIZE) * TILE_SIZE + TILE_SIZE;
// 	}
// 	else //is sin(angle) == 0 >>> angle is 0 or 180 (360?)
// 	{
// 		*x = -1;
// 		*y = -1;
// 		printf("\001\x1b[34m\002sin(%f) == 0\n\001\x1b[0m\002", mlx->player->rotation);
// 		return ;
// 	}

// 	if (fabs(tan(mlx->player->rotation)) > 1e-6)
// 		x_intercept = mlx->player->x + (y_intercept - mlx->player->y) / tan(mlx->player->rotation);
// 	else
// 	{
// 		*x = -1;
// 		*y = -1;
// 		return ;
// 	}
	
// 	if (check_wall_hit(mlx, x_intercept, y_intercept) == 1)
//     {
//         *x = (int)x_intercept;
// 	    *y = (int)y_intercept;
//         return ;
//     }

	
// 	double x_step;
// 	double y_step;
	
// 	if (sin(mlx->player->rotation) < 0)
// 		y_step = -TILE_SIZE;
// 	else
// 		y_step = TILE_SIZE;
    
//     x_step = TILE_SIZE / tan(mlx->player->rotation);

//     if (sin(mlx->player->rotation) < 0)
//         x_step = -x_step;
    
//     //to fix sign
//     // if cos is positif so it facing right (and ves ver ca) but the step is negatif so need to change sign!!
//     if ((cos(mlx->player->rotation) < 0 && x_step > 0) || (cos(mlx->player->rotation) > 0 && x_step < 0))
//     {
//         x_step = -x_step;
//     }

    
	
// 	// printf("\001\x1b[31m\002next check x_step = %f  |  y_step = %f\n\001\x1b[0m\002", x_intercept + x_step, y_intercept + y_step);

//     x_intercept += x_step;
//     y_intercept += y_step;
//     while (1)
//     {
//         if (check_wall_hit(mlx, x_intercept, y_intercept)
//             || (int)x_intercept/TILE_SIZE > mlx->map_x_max || x_intercept < 0
//             || ((int)y_intercept/TILE_SIZE > mlx->map_y_max) || x_intercept < 0)
//             break;
//         x_intercept += x_step;
//         y_intercept += y_step;
//         printf("increament x= %f y= %f\n", x_intercept, y_intercept);
//     }
    
//     t_circle crr;
//     crr.radius = 3;
//     crr.x = (int)x_intercept;
//     crr.y = (int)y_intercept;

//     draw_circle(mlx->img, crr, 0x0000FF);
	

	
// 	*x = (int)x_intercept;
// 	*y = (int)y_intercept;
// }

int scene(t_mlx *mlx)
{
	mlx->img->img = mlx_new_image(mlx->mlx, SCR_WIDTH, SCR_HEIGHT);
	mlx->img->addr = mlx_get_data_addr(mlx->img->img, &mlx->img->bits_per_pixel, &mlx->img->line_length, &mlx->img->endian);
	if (!mlx->img->addr)
		exit(42);
	
	t_square sq;
	for(int i = 0; mlx->map[i]; i++)
	{
		for(int j = 0; mlx->map[i][j]; j++)
		{
			if (mlx->map[i][j] == '1')
			{
				sq.size = TILE_SIZE;
				sq.x = j * TILE_SIZE;
				sq.y = i * TILE_SIZE;
				draw_square(mlx->img, sq, 0xFFFFFF);
			}
		}
	}

    //draw grid (empty square!)
	// for(int i = 0; mlx->map[i]; i++)
	// {
	// 	for(int j = 0; mlx->map[i][j]; j++)
	// 	{
	// 		sq.x = j * TILE_SIZE;
	// 		sq.y = i * TILE_SIZE;
	// 		draw_empty_square(mlx->img, sq, 0xFFFFFF);
	// 	}
	// }


	t_circle cr;
	
	cr.x = mlx->player->x;
	cr.y = mlx->player->y;
	cr.radius = 3;
	draw_circle(mlx->img, cr, 0x00FF00);



	int x9,y9,x8,y8;
	t_line ln;
	ln.x_start = mlx->player->x;
	ln.y_start = mlx->player->y;

    // for (int i = -(FOV / 2); i <= FOV / 2; i++)
    // {
	//     find_horizontal_hit(mlx, mlx->player->rotation - deg_to_rad(i), &x9, &y9);

	//     ln.x_finish = x9;
	//     ln.y_finish = y9;
	//     draw_line(mlx->img, ln, 0xFF0000);
    //     // printf("yes\n");
    // }

    // int i = -(FOV / 2);
    // while (i < FOV / 2)
    // {
        find_horizontal_hit(mlx, mlx->player->rotation, &x8, &y8);

        find_vertical_hit(mlx, mlx->player->rotation, &x9, &y9);
		
		if (x8 == -1 && x9 == -1 && y8 == -1 && y9 == -1)
		{
			printf("error\n");
			exit(1);
		}

		double x_x = x8 - mlx->player->x;
		double y_x = y8 - mlx->player->y;
		double dis_x = sqrt(x_x * x_x + y_x * y_x);

		double x_y = x9 - mlx->player->x;
		double y_y = y9 - mlx->player->y;
		double dis_y = sqrt(x_y * x_y + y_y * y_y);

		int hhh = (int)dis_x;
		int vvv = (int)dis_y;

		if (x8 == -1 && y8 == -1)
		{
			ln.x_finish = x9;
			ln.y_finish = y9;
	    	draw_line(mlx->img, ln, 0xFF0000);
		}
		else if (x9 == -1 && y9 == -1)
		{
			ln.x_finish = x8;
			ln.y_finish = y8;
	    	draw_line(mlx->img, ln, 0xFF0000);
		}
		else if (hhh > vvv)
		{
			ln.x_finish = x9;
			ln.y_finish = y9;
	    	draw_line(mlx->img, ln, 0xFF0000);
		}
		else if (hhh < vvv)
		{
			ln.x_finish = x8;
			ln.y_finish = y8;
	    	draw_line(mlx->img, ln, 0xFF0000);
		}
		else if (hhh == vvv)
		{
			ln.x_finish = x8;
			ln.y_finish = y8;
	    	draw_line(mlx->img, ln, 0xFF0000);
		}
		else
		{
			printf("error!\n");
			exit(1);
		}


		// if (xxx < yyy && (x8 != -1 || y8 != -1)) // to fix
		// {
		// 	ln.x_finish = x8;
		// 	ln.y_finish = y8;
		// }
		// else if (xxx > yyy && (x9 != -1 || y9 != -1))
		// {
		// 	ln.x_finish = x9;
		// 	ln.y_finish = y9;
		// }
	    
        // printf("x%d y%d\n", x9, y9);
		// ln.x_finish = x8;
		// ln.y_finish = y8;
	    // draw_line(mlx->img, ln, 0xFF0000);

		// for (double f = 0; f < 360; f += 0.01)
		// {
		// 	find_horizontal_hit(mlx, mlx->player->rotation + deg_to_rad(f), &x9, &y9);

		// 	ln.x_finish = x9;
		// 	ln.y_finish = y9;
	    // 	draw_line(mlx->img, ln, 0x0000FF);
		// }

    //     i++;
    // }

	// if (x9 == -1 || y9 == -1)
	// {
	// 	x9 = mlx->player->x + cos(mlx->player->rotation) * 20;
	// 	y9 = mlx->player->y + sin(mlx->player->rotation) * 20;
	// }



    // find_vertical_hit(mlx, mlx->player->rotation, &x9, &y9);
    



	mlx_put_image_to_window(mlx->mlx, mlx->win, mlx->img->img, 0, 0);
	mlx_destroy_image(mlx->mlx, mlx->img->img);


	usleep(2000);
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
	mlx_loop_hook(mlx->mlx, scene, mlx);
	mlx_loop(mlx->mlx);
	
}
