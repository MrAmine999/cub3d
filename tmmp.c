#include "cub3d.h"

// void    cast_rays(t_mlx *mlx)
// {
//     double rays_angle;
//     double rot_angl;
//     double dist_to_proj_plane;

//     // Projection plane distance (FOV must be in radians here)
//     dist_to_proj_plane = SCR_WIDTH / (2 * tan(deg_to_rad(FOV / 2)));

//     // Start ray angle from left edge of FOV
//     rays_angle = normalize_rad(mlx->player->rotation - deg_to_rad(FOV / 2));

//     // Angle increment between rays
//     rot_angl = deg_to_rad((double)FOV / SCR_WIDTH);

//     for (int i = 0; i < SCR_WIDTH; i++)
//     {
//         int hit_x, hit_y;

//         // Cast a ray and get hit point
//         ray_casting(mlx, rays_angle, &hit_x, &hit_y);

//         // Distance from player to hit point (Euclidean, no fisheye correction yet)
//         double wall_dist = sqrt(
//             (hit_x - mlx->player->x) * (hit_x - mlx->player->x) +
//             (hit_y - mlx->player->y) * (hit_y - mlx->player->y));

//         // Projected wall height on screen
//         double wall_height = (TILE_SIZE * dist_to_proj_plane) / wall_dist;

//         int wall_top = (SCR_HEIGHT / 2) - (wall_height / 2);
//         int wall_bottom = (SCR_HEIGHT / 2) + (wall_height / 2);

//         // Clamp to screen boundaries
//         if (wall_top < 0)
//             wall_top = 0;
//         if (wall_bottom > SCR_HEIGHT)
//             wall_bottom = SCR_HEIGHT;

//         // // Draw ceiling
//         // for (int y = 0; y < wall_top; y++)
//         //     my_mlx_pixel_put(mlx->img, i, y, 0x87CEEB); // sky blue

//         // Draw wall
//         for (int y = wall_top; y < wall_bottom; y++)
//             my_mlx_pixel_put(mlx->img, i, y, 0x0000FF); // white wall

//         // Draw floor
//         // for (int y = wall_bottom; y < SCR_HEIGHT; y++)
//         //     my_mlx_pixel_put(mlx->img, i, y, 0x228B22); // green floor

//         // Move to next ray
//         rays_angle = normalize_rad(rays_angle + rot_angl);
//     }
// }


void cast_rays(t_mlx *mlx)
{
    double rays_angle;
    double rot_angl;
    double dist_to_proj_plane;

    // Projection plane distance
    dist_to_proj_plane = SCR_WIDTH / (2 * tan(deg_to_rad(FOV / 2)));

    // Start ray angle at left edge of FOV
    rays_angle = normalize_rad(mlx->player->rotation - deg_to_rad(FOV / 2));

    // Angle between rays
    rot_angl = deg_to_rad((double)FOV / SCR_WIDTH);

    for (int i = 0; i < SCR_WIDTH; i++)
    {
        int hit_x, hit_y;

        // Cast the ray
        ray_casting(mlx, rays_angle, &hit_x, &hit_y);

        // Raw distance from player to wall
        double wall_dist = sqrt(
            (hit_x - mlx->player->x) * (hit_x - mlx->player->x) +
            (hit_y - mlx->player->y) * (hit_y - mlx->player->y));

        // Fisheye correction
        double corrected_dist = wall_dist * cos(rays_angle - mlx->player->rotation);

        // Projected wall height
        double wall_height = (TILE_SIZE * dist_to_proj_plane) / corrected_dist;

        int wall_top = (SCR_HEIGHT / 2) - (wall_height / 2);
        int wall_bottom = (SCR_HEIGHT / 2) + (wall_height / 2);

        // Clamp to screen
        if (wall_top < 0) wall_top = 0;
        if (wall_bottom > SCR_HEIGHT) wall_bottom = SCR_HEIGHT;

        // Ceiling
        for (int y = 0; y < wall_top; y++)
            my_mlx_pixel_put(mlx->img, i, y, 0x004400);

        // Wall
        for (int y = wall_top; y < wall_bottom; y++)
            my_mlx_pixel_put(mlx->img, i, y, 0xFFFFFF);

        // Floor
        for (int y = wall_bottom; y < SCR_HEIGHT; y++)
            my_mlx_pixel_put(mlx->img, i, y, 0x550000);

        // Next ray
        rays_angle = normalize_rad(rays_angle + rot_angl);
    }
}