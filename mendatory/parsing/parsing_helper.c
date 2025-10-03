/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_helper.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdazia <hdazia@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 10:39:06 by hdazia            #+#    #+#             */
/*   Updated: 2025/10/03 13:20:51 by hdazia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int	is_not_number_or_comma_parsing(char *line)
{
	int	i;

	i = 0;
	while (line[i] != '\0')
	{
		if (line[i] == '\n')
			break ;
		if ((line[i] >= '0' && line[i] <= '9') || line[i] == ','
			|| ft_isspace_parsing(line[i]))
			i++;
		else
			return (-1);
	}
	return (0);
}

int	check_file_descriptore(t_mlx *data)
{
	if (data->fd_cub > 2)
		close(data->fd_cub);
	data->fd_cub = open(data->file_cub, O_RDONLY);
	return (data->fd_cub = open(data->file_cub, O_RDONLY));
}

int	ft_isdigit_parsing(int c)
{
	if (c >= '0' && c <= '9')
	{
		return (1);
	}
	return (0);
}

long	ft_atoi_parsing(char *str)
{
	t_var	var;

	(1) && (var.i = 0, var.res = 0);
	if (!str || *str == '\0')
		return (-1);
	while (ft_isspace_parsing(str[var.i]))
		var.i++;
	if (str[var.i] == '-')
		return (-1);
	if (str[var.i] == '+')
		var.i++;
	if (!ft_isdigit_parsing(str[var.i]))
		return (-1);
	while (ft_isdigit_parsing(str[var.i]))
	{
		var.res = var.res * 10 + (str[var.i] - '0');
		if (var.res > INT_MAX)
			return (-1);
		var.i++;
	}
	while (ft_isspace_parsing(str[var.i]))
		var.i++;
	if (str[var.i] != '\0')
		return (-1);
	return (var.res);
}

int	ftt_counter_word_parsing(char *str)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (str[i])
	{
		if (ft_isspace_parsing(str[i]) && (i == 0
				|| !ft_isspace_parsing(str[i - 1])))
			count++;
		i++;
	}
	if (i > 0 && !ft_isspace_parsing(str[i - 1]))
		count++;
	return (count);
}
