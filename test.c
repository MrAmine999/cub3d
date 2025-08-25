/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/25 09:34:08 by monabati          #+#    #+#             */
/*   Updated: 2025/08/25 14:05:39 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// #include <stdio.h>
// #include <string.h>

// #ifdef __linux__
// # define IS_LINUX 1
// #endif

// #ifdef __APPLE__
// # define IS_LINUX 0
// #endif

// int	main(void)
// {
// 	if (IS_LINUX)
// 		printf("Linux!\n");
// 	else
// 		printf("Unknown OS!\n");
// 	return (0);
// }

#include "cub3d.h"

// Callback function to handle mouse movement
int mouse_move(int x, int y, void *param)
{
    (void)param;  // Not used here, but often used to pass data
    printf("Mouse moved to: (%d, %d)\n", x, y);
    return (0);
}

int main()
{
    void *mlx;
    void *win;

    mlx = mlx_init();
    win = mlx_new_window(mlx, 800, 600, "Mouse Movement");

    // Set hook for mouse motion event: event 6 = mouse move, mask 1L<<6 = PointerMotionMask
    mlx_hook(win, 6, 1L << 6, mouse_move, NULL);

    mlx_loop(mlx);

    return 0;
}
