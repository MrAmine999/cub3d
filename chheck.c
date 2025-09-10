#include "cub3d.h"

#define WW_KEY 119
#define AA_KEY 97
#define SS_KEY 115
#define DD_KEY 100
#define EESC_KEY 65307

typedef struct s_data {
    void    *mlx;
    void    *win;
    int     w_pressed;
    int     d_pressed;
}   t_data;

int key_press(int keycode, t_data *data)
{
    if (keycode == ESC_KEY)
    {
        mlx_destroy_window(data->mlx, data->win);
        exit(0);
    }
    if (keycode == W_KEY)
        data->w_pressed = 1;
    if (keycode == D_KEY)
        data->d_pressed = 1;
    return (0);
}

int key_release(int keycode, t_data *data)
{
    if (keycode == W_KEY)
        data->w_pressed = 0;
    if (keycode == D_KEY)
        data->d_pressed = 0;
    return (0);
}

int loop_hook(t_data *data)
{
    if (data->w_pressed && data->d_pressed)
        printf("W + D pressed\n");
    else if (data->w_pressed)
        printf("W pressed\n");
    else if (data->d_pressed)
        printf("D pressed\n");
    return (0);
}

int main(void)
{
    t_data data;

    data.mlx = mlx_init();
    data.win = mlx_new_window(data.mlx, 800, 600, "Two keys example");
    data.w_pressed = 0;
    data.d_pressed = 0;

    mlx_hook(data.win, 2, 1L<<0, key_press, &data);     // key press
    mlx_hook(data.win, 3, 1L<<1, key_release, &data);   // key release
    mlx_loop_hook(data.mlx, loop_hook, &data);          // game loop
    mlx_loop(data.mlx);
}
