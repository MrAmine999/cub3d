#include "cub3d.h"

void free_data_game(t_mlx *mlx)
{
    int i = 0;
    
    while (i < mlx->wall->frames_gun)
    {
        mlx_destroy_image(mlx->mlx, mlx->wall->info_guns[i]->img_p);
        free(mlx->wall->info_guns[i]);
    }
    free(mlx->wall->info_guns);
    ft_gc_free_all_parsing();
    exit(1);
}