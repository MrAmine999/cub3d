void draw_line_subpixel(void *img, double x0, double y0, double x1, double y1, 
                       int color, int img_width, int img_height)
{
    double dx = x1 - x0;
    double dy = y1 - y0;
    double length = sqrt(dx * dx + dy * dy);
    
    if (length < 0.001) // Very short line, just draw one pixel
    {
        put_pixel(img, (int)round(x0), (int)round(y0), color, img_width, img_height);
        return;
    }
    
    // Step size to ensure we don't skip pixels
    int steps = (int)ceil(length);
    double x_step = dx / steps;
    double y_step = dy / steps;
    
    double x = x0;
    double y = y0;
    
    for (int i = 0; i <= steps; i++)
    {
        put_pixel(img, (int)round(x), (int)round(y), color, img_width, img_height);
        x += x_step;
        y += y_step;
    }
}

#include "cub3d.h"

void draw_line(t_img *img, t_line line, int color)
{
    line.distance_x = line.x_finish - line.x_start;
	line.distance_y = line.y_finish - line.y_start;
    double length = sqrt(line.distance_x * line.distance_x + line.distance_y * line.distance_y);

    if (length < 0.001) // Very short line, just draw one pixel
    {
        my_mlx_pixel_put(img, (int)round(line.x_start), (int)round(line.y_start), color);
        return;
    }

    int steps = (int)ceil(length);
    double x_step = line.distance_x / steps;
    double y_step = line.distance_y / steps;

    double x = line.x_start;
    double y = line.y_start;

    for (int i = 0; i <= steps; i++)
    {
        my_mlx_pixel_put(img, (int)round(x), (int)round(y), color);
        x += x_step;
        y += y_step;
    }
}