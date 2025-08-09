#include "cub3d.h"

int turn_dirction = 0;
double rotation_angele = M_PI / 2;

typedef struct s_vars {
    void    *mlx;
    void    *win;
}   t_vars;

// void draw_line(void *mlx, void *win, int x0, int y0, int x1, int y1, int color)
// {
//     int dx = abs(x1 - x0);
//     int dy = -abs(y1 - y0);
//     int sx = x0 < x1 ? 1 : -1;
//     int sy = y0 < y1 ? 1 : -1;
//     int err = dx + dy;
//     int e2;

//     while (1) {
//         // printf("%d %d\n", x0, y0);
//         mlx_pixel_put(mlx, win, x0, y0, color);

//         if (x0 == x1 && y0 == y1)
//             break;

//         e2 = 2 * err;
//         if (e2 >= dy) {
//             err += dy;
//             x0 += sx;
//         }
//         if (e2 <= dx) {
//             err += dx;
//             y0 += sy;
//         }
//     }
// }

void draw_line_simple(void *mlx, void *win, int x0, int y0, int x1, int y1, int color)
{
    int steps;
    float dx = x1 - x0;
    float dy = y1 - y0;
    float x = x0;
    float y = y0;

    // Number of steps is the longest distance in either x or y
    // steps = fabs(dx) > fabs(dy) ? fabs(dx) : fabs(dy);

    if (fabs(dx) > fabs(dy))
        steps = fabs(dx);
    else
        steps = fabs(dy);

    printf("steps %d\n", steps);
    // How much to add each step
    dx = dx / steps;
    dy = dy / steps;

    // for (int i = 0; i <= steps; i++) {
    //     mlx_pixel_put(mlx, win, round(x), round(y), color);
    //     x += dx;
    //     y += dy;
    // }

    int i = 0;
    while(i <= steps)
    {
        mlx_pixel_put(mlx, win, round(x), round(y), color);
        printf("%f %f\n",round(x), round(y));

        x += dx;
        y += dy;
        i++;
    }
}


int main(void)
{
    t_vars vars;

    vars.mlx = mlx_init();
    vars.win = mlx_new_window(vars.mlx, 800, 600, "MLX Line Example");

    // Draw some lines
    // draw_line_simple(vars.mlx, vars.win, 100, 100, 700, 500, 0x00FF0000); // red
    // draw_line_simple(vars.mlx, vars.win, 100, 500, 700, 100, 0x0000FF00); // green
    // draw_line_simple(vars.mlx, vars.win, 400, 0, 400, 600, 0x000000FF);   // blue
    // draw_line_simple(vars.mlx, vars.win, 0, 0, 800, 600, 0x00FF00FF);

    // draw_line_simple(vars.mlx, vars.win,
    //                         800/2,
    //                         600/2,
    //                         (800/2) + (sin((M_PI / 2)) * 10),
    //                         (600/2) +  cos((M_PI / 2)) * 10,
    //                         0x00FF0000);
                
    draw_line_simple(vars.mlx, vars.win,
                            800/2,
                            600/2,
                            (800/2) + sin(rotation_angele) * 100,
                            (600/2) +  cos(rotation_angele) * 100,
                            0x00FF00FF);
    

    draw_line_simple(vars.mlx, vars.win,
                            800/2,
                            600/2,
                            (800/2) + sin(rotation_angele + 1) * 100,
                            (600/2) +  cos(rotation_angele + 1) * 100,
                            0x00FF00FF);
    
    draw_line_simple(vars.mlx, vars.win,
                            800/2,
                            600/2,
                            (800/2) + sin(rotation_angele+2) * 100,
                            (600/2) +  cos(rotation_angele+2) * 100,
                            0x00FF00FF);
    
    
    draw_line_simple(vars.mlx, vars.win,
                            800/2,
                            600/2,
                            (800/2) + sin(rotation_angele+3) * 100,
                            (600/2) +  cos(rotation_angele+3) * 100,
                            0x00FF00FF);

    draw_line_simple(vars.mlx, vars.win,
                            800/2,
                            600/2,
                            (800/2) + sin(rotation_angele+4) * 100,
                            (600/2) +  cos(rotation_angele+4) * 100,
                            0x00FF00FF);
    
    draw_line_simple(vars.mlx, vars.win,
                            800/2,
                            600/2,
                            (800/2) + sin(rotation_angele+5) * 100,
                            (600/2) +  cos(rotation_angele+5) * 100,
                            0x00FF00FF);
    
    draw_line_simple(vars.mlx, vars.win,
                            800/2,
                            600/2,
                            (800/2) + sin(rotation_angele+6) * 100,
                            (600/2) +  cos(rotation_angele+6) * 100,
                            0x00FF00FF);

    draw_line_simple(vars.mlx, vars.win,
                            800/2,
                            600/2,
                            (800/2) + sin(rotation_angele+6.28) * 100,
                            (600/2) +  cos(rotation_angele+6.28) * 100,
                            0x00ff0000);

    mlx_loop(vars.mlx);
    return 0;
}
