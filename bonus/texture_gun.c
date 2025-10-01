/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_gun.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 10:31:36 by hdazia            #+#    #+#             */
/*   Updated: 2025/10/01 15:51:34 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

// int parsing_gun_textures(int number_frame, char *path)
// {
//     char *str;

//     str = ft_itoa(number_frame);
//     if (!str)
//         return (1);
//     path = ft_strjoin("textures/gun/anamation", str);
//     if (!path)
//     {
//         free(str);
//         return (1);
//     }
//     int fd = open(path, O_RDONLY) == -1;
//     if (fd == -1)
//     {
//         free(str);
//         free(path);
//         return (1);
//     }
//     close(fd);
//     return (0);
// }

static void	cleanup_gun_frames(t_mlx *mlx, int loaded)
{
    while (loaded-- > 0)
    {
        if (mlx->wall->info_guns[loaded])
        {
            if (mlx->wall->info_guns[loaded]->img_p)
                mlx_destroy_image(mlx->mlx, mlx->wall->info_guns[loaded]->img_p);
            free(mlx->wall->info_guns[loaded]);
            mlx->wall->info_guns[loaded] = NULL;
        }
    }
}

static int	load_gun_frame(t_mlx *mlx, int index)
{
    char	*frame_id;
    char	*prefix_path;
    char	*full_path;

    frame_id = ft_itoa(index + 1);
    if (!frame_id)
        return (1);
    prefix_path = ft_strjoin("textures/gun/", frame_id);
    if (!prefix_path)
        return (free(frame_id), 1);
    full_path = ft_strjoin(prefix_path, ".xpm");
    if (!full_path)
        return (free(frame_id), free(prefix_path), 1);
    mlx->wall->info_guns[index] = malloc(sizeof(t_img_info));
    if (!mlx->wall->info_guns[index])
    {
        free(frame_id);
        free(prefix_path);
        return (free(full_path), 1);
    }
    ft_memset(mlx->wall->info_guns[index], 0, sizeof(t_img_info));
    // printf("%s\n", full_path);
    mlx->wall->info_guns[index]->img_p = mlx_xpm_file_to_image(mlx->mlx,
        full_path, &mlx->wall->info_guns[index]->weight_image,
        &mlx->wall->info_guns[index]->height_image);
    free(frame_id);
    free(prefix_path);
    free(full_path);
    if (!mlx->wall->info_guns[index]->img_p)
    {
        free(mlx->wall->info_guns[index]);
        mlx->wall->info_guns[index] = NULL;
        return (1);
    }
    mlx->wall->info_guns[index]->img_data = mlx_get_mlx_addr(
        mlx->wall->info_guns[index]->img_p,
        &mlx->wall->info_guns[index]->bits_per_pixel,
        &mlx->wall->info_guns[index]->size_line,
        &mlx->wall->info_guns[index]->endian);
    if (!mlx->wall->info_guns[index]->img_data)
    {
        mlx_destroy_image(mlx->mlx, mlx->wall->info_guns[index]->img_p);
        free(mlx->wall->info_guns[index]);
        mlx->wall->info_guns[index] = NULL;
        return (1);
    }
    return (0);
}

int	uplode_all_guns(t_mlx *mlx)
{
    int	index;

    // for check the leaks sunday return 1; to fail the fonction and return to main 
   // return 1;
    mlx->wall->frames_gun = NUMBER_FRAMES_GUN;
    mlx->wall->conter_fps = 0;
    mlx->wall->tmp_fps = 0;

    if (mlx->wall->info_guns)
        return (0);
    mlx->wall->info_guns = malloc(sizeof(t_img_info *) * mlx->wall->frames_gun);
    if (!mlx->wall->info_guns)
        return (1);
    index = 0;
    while (index < mlx->wall->frames_gun)
    {
        if (load_gun_frame(mlx, index))
        {
            cleanup_gun_frames(mlx, index);
            free(mlx->wall->info_guns);
            mlx->wall->info_guns = NULL;
            return (1);
        }
        index++;
    }
    return (0);
}
