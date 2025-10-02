/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_helper.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdazia <hdazia@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 11:53:07 by hdazia            #+#    #+#             */
/*   Updated: 2025/10/02 11:53:34 by hdazia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

int	check_file_descriptore(t_mlx *data)
{
	if (data->fd_cub > 2)
		close(data->fd_cub);
	data->fd_cub = open(data->file_cub, O_RDONLY);
	return (data->fd_cub = open(data->file_cub, O_RDONLY));
}
