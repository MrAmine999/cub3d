#include "cub3d.h"

typedef struct s_img
{
    void *img;
    char *addr;
    int bpp;
    int line_len;
    int endian;
}   t_img;

void my_pixel_put(t_img *data, int x, int y, int color)
{
    char *dst = data->addr + (y * data->line_len + x * (data->bpp / 8));
    *(unsigned int*)dst = color;
}

void draw_rectangle_img(t_img *img, int x, int y, int w, int h, int color)
{
    for (int j = 0; j < h; j++)
    {
        for (int i = 0; i < w; i++)
            my_pixel_put(img, x + i, y + j, color);
    }
}

int main(void)
{
    void *mlx = mlx_init();
    void *win = mlx_new_window(mlx, 800, 600, "Rectangle Image Example");

    t_img img;
    img.img = mlx_new_image(mlx, 800, 600);
    img.addr = mlx_get_data_addr(img.img, &img.bpp, &img.line_len, &img.endian);

    draw_rectangle_img(&img, 100, 100, 150, 150, 0x00FF00); // Green rectangle

    mlx_put_image_to_window(mlx, win, img.img, 0, 0);
    mlx_loop(mlx);
}
