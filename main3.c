/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main3.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 14:51:11 by monabati          #+#    #+#             */
/*   Updated: 2025/08/15 11:32:19 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

char **map_parsing(char *map_name)
{
	char *map_pre;
	char *map_pretmp;
	char *map_tmp;
	char **map;
	int map_fd;

	map_fd = open(map_name, O_RDONLY);
	if (map_fd == -1)
		return (perror(""), NULL);

	map_pre = ft_strdup("");
	map_tmp = get_next_line(map_fd);
	while(map_tmp)
	{
		map_pretmp = map_pre;
		map_pre = ft_strjoin(map_pre, map_tmp);
		free(map_tmp);
		free(map_pretmp);
		map_tmp = get_next_line(map_fd);
	}
	close(map_fd);
	map = ft_split(map_pre, '\n');
	free(map_pre);
	return (map);
}

t_data *mini_parsing(char *av)
{
    t_data *data;

    data = malloc(sizeof(t_data));
    if (!data)
        exit(1);
    data->player = malloc(sizeof(t_player));
    if (!data->player)
        free(data), exit(1);

    data->map = map_parsing(av);
    
    for(int j = 0; data->map[j]; j++)
    {
        for(int i = 0; data->map[j][i]; i++)
        {
            if (data->map[j][i] == 'N')
            {
                printf("i=%d j=%d\n",i, j);
                data->player->x = i;
                data->player->y = j;
                data->player->rotation = M_PI / 2;                
            }
            //other caracter to check later
        }
    }
    return (data);
}

int	key_hook(int keycode, t_data *data)
{
	(void)data;
	if (keycode == ESC_KEY)
	{
		mlx_destroy_window(data->mlx, data->win);
		exit(0);
	}

	if (keycode == W_KEY)
		data->player->y -= MVT_SPD;
	if (keycode == S_KEY)
		data->player->y += MVT_SPD;
	if (keycode == A_KEY)
		data->player->x -= MVT_SPD;
	if (keycode == D_KEY)
		data->player->x += MVT_SPD;
	if (keycode == LEFT_ARROW)
		data->player->rotation -= 0.1;
	if (keycode == RIGHT_ARROW)
		data->player->rotation += 0.1;
	if (keycode == UP_ARROW)
		data->player->rotation = 0;
	// printf("Hello from key_hook! %d\n", keycode);
	return (0);
}

double deg_to_rad(double deg)
{
    return (deg * (M_PI / 180));
}

int scene(t_data *data)
{
    // printf("%d %d %f\n", data->player->x, data->player->y, data->player->rotation);
    t_circle circle;
	circle.x = data->player->x * 32;
	circle.y = data->player->y * 32;
	circle.radius = 10;

    t_line line;
	line.x_start = data->player->x * 32;
	line.y_start = data->player->y * 32;
	line.x_finish = data->player->x * 32 + cos(data->player->rotation) * 100;
	line.y_finish = data->player->y * 32 + sin(data->player->rotation) * 100;
    
    mlx_clear_window(data->mlx, data->win);
    // t_square sq;
    // for(int i = 0; data->map[i]; i++)
    // {
    //     for(int j = 0; data->map[i][j]; j++)
    //     {
    //         if (data->map[i][j] == '1')
    //         {
    //             sq.x = j*32;
    //             sq.y = i*32;
    //             sq.size = 32;
    //             draw_square(data, sq, 0xFFFFFF);
    //         }
    //     }
    // }
    
    draw_circle(data, circle, 0x00FF00);
    // printf("%d %d\n", circle.x, circle.y);
    // int i = 0;
    double x = data->player->rotation - deg_to_rad(30);
    double finish = data->player->rotation + deg_to_rad(30);
    while (x < finish)
    {
        printf("%f\n", x);
        line.x_finish = data->player->x * 32 + cos(x) * 100;
	    line.y_finish = data->player->y * 32 + sin(x) * 100;
        draw_line(data, line, 0xFF0000);
        x += deg_to_rad(1);
        // i++;
    }
    // i = 0;
    // while (i < 30)
    // {
    //     line.x_finish = data->player->x + cos(data->player->rotation + deg_to_rad(i)) * 100;
	//     line.y_finish = data->player->y + sin(data->player->rotation + deg_to_rad(i)) * 100;
    //     draw_line(data, line, 0xFF0000);
    //     i++;
    // }
    line.x_finish = data->player->x  * 32 + cos(data->player->rotation) * 100;
	line.y_finish = data->player->y  * 32 + sin(data->player->rotation) * 100;
    draw_line(data, line, 0xFFFFFF);
    // line.x_finish = data->player->x + cos(data->player->rotation + M_PI / 6) * 100;
	// line.y_finish = data->player->y + sin(data->player->rotation + M_PI / 6) * 100;
    // draw_line(data, line, 0x0000FF);    
    
    // line.x_finish = data->player->x + cos(data->player->rotation - M_PI / 6) * 100;
	// line.y_finish = data->player->y + sin(data->player->rotation - M_PI / 6) * 100;
    // draw_line(data, line, 0x00FFFF);

    usleep(2000);
    return 0;
}

int main(int ac, char **av)
{
    t_data *data;

    if (ac != 2)
		return (write(2, "map needed!\n", 12), 1);

    data = mini_parsing(av[1]);

    for (int i = 0; data->map[i]; i++)
        printf("%s\n", data->map[i]);
    

    data->mlx = mlx_init();
    data->win = mlx_new_window(data->mlx, SCR_WIDTH, SCR_HEIGHT, "cub3D");

    mlx_hook(data->win, 2, 1L << 0, key_hook, data);
    // scene(data);
    mlx_loop_hook(data->mlx, scene, data);
    mlx_loop(data->mlx);
}