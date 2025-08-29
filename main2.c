#include "cub3d.h"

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


	t_circle cr;//player
	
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

// typedef struct s_ray_cast
// {
// 	double	x_hor; // x coordinate for horizontal ray
// 	double	y_hor; // y coordinate for horizontal ray

// 	double	x_ver; // x coordinate for vertical ray
// 	double	y_ver; // y coordinate for vertical ray

// 	double	hor_dx; // horizontal distance along x-axis
// 	double	hor_dy; // horizontal distance along y-axis
// 	double	hor_dr; // total horizontal ray distance

// 	double	ver_dx; // vertical distance along x-axis
// 	double	ver_dy; // vertical distance along y-axis
// 	double	ver_dr; // total vertical ray distance

// 	int hor_ray; // hor_dr to int type
// 	int ver_ray; // ver_dr to int type

// }	t_ray_cast;

// void ray_casting(t_mlx *mlx, double angle, int *x, int *y)
// {
// 	t_ray_cast *ray_cast;

// 	ray_cast = malloc(sizeof(t_ray_cast));
// 	if (!ray_cast)
// 	{
// 		free_game_data(mlx);
// 		exit(1);
// 	}

// 	find_horizontal_hit(mlx, angle, &ray_cast->x_hor, &ray_cast->y_hor);
// 	find_vertical_hit(mlx, angle, &ray_cast->x_ver, &ray_cast->y_ver);

// 	ray_cast->hor_dx = ray_cast->x_hor - mlx->player->x;
// 	ray_cast->hor_dy = ray_cast->y_hor - mlx->player->y;
// 	ray_cast->hor_dr = sqrt(pow(ray_cast->hor_dx, 2) + pow(ray_cast->hor_dy, 2));

// 	ray_cast->ver_dx = ray_cast->x_ver - mlx->player->x;
// 	ray_cast->ver_dy = ray_cast->y_ver - mlx->player->y;
// 	ray_cast->ver_dr = sqrt(pow(ray_cast->ver_dx, 2) + pow(ray_cast->ver_dy, 2));

// 	ray_cast->hor_ray = (int)ray_cast->hor_dr;
// 	ray_cast->ver_ray = (int)ray_cast->ver_dr;

// 	if (ray_cast->x_hor == -1 && ray_cast->y_hor == -1)
// 	{
// 		*x = ray_cast->x_ver;
// 		*y = ray_cast->y_ver;
// 		return;
// 	}
// 	else if (ray_cast->x_ver == -1 && ray_cast->y_ver == -1)
// 	{
// 		*x = ray_cast->x_hor;
// 		*y = ray_cast->y_hor;
// 		return;
// 	}
// 	else if (ray_cast->hor_ray > ray_cast->ver_ray)
// 	{
// 		*x = ray_cast->x_ver;
// 		*y = ray_cast->y_ver;
// 		return;
// 	}
// 	else if (ray_cast->hor_ray < ray_cast->ver_ray)
// 	{
// 		*x = ray_cast->x_hor;
// 		*y = ray_cast->y_hor;
// 		return;
// 	}
// 	else
// 	{
// 		free_game_data(mlx);
// 		write(2, "an error has been occure!\n", 26);
// 		exit(1);
// 	}
// }
