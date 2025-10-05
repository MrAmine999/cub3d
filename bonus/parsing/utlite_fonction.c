/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utlite_fonction.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdazia <hdazia@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 17:02:53 by hdazia            #+#    #+#             */
/*   Updated: 2025/10/05 18:24:27 by hdazia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

int	ft_isdigit_parsing(int c)
{
	if (c >= '0' && c <= '9')
	{
		return (1);
	}
	return (0);
}

unsigned long	ft_atoi_parsing(char *str)
{
	t_var	var;

	(1) && (var.i = 0, var.res = 0);
	if (*str == '\0')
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

int	check_value_range_parsing(t_mlx *data)
{
	if (data->color->floor_f != 1 || data->color->ceiling_f != 1)
	{
		return (ft_putendl_fd("Error: Missing floor/ceiling color", 2), -1);
	}
	else
		return (0);
}

int	rbg_parsing(char *line)
{
	int	i;
	int	comma_count;

	i = 0;
	comma_count = 0;
	while (line[i] != '\0')
	{
		if (line[i] == ',')
			comma_count++;
		i++;
	}
	if (comma_count != 2)
		return (-1);
	return (0);
}
