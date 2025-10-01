/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_texture_paths1.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdazia <hdazia@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 22:15:17 by hdazia            #+#    #+#             */
/*   Updated: 2025/10/01 22:20:28 by hdazia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int	ends_with_xpm_parsing(char *path)
{
	int		len;
	char	*ext;

	len = ft_strlen(path);
	if (len < 5)
		return (0);
	ext = path + len - 4;
	return (ft_strncmp_parsing(ext, ".xpm", 4) == 0);
}

int	check_fd_texter(char *texture_path)
{
	int	fd;

	fd = open(texture_path, O_RDONLY);
	if (fd == -1)
		return (ft_putendl_fd("Error: Cannot access texture file", 2), -1);
	close(fd);
	return (0);
}
