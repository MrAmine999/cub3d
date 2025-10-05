/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utlite_fonction.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdazia <hdazia@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 17:02:53 by hdazia            #+#    #+#             */
/*   Updated: 2025/10/05 18:25:22 by hdazia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

char	*ft_strchr_parsing(const char *s, int c)
{
	int	i;

	i = 0;
	while (s[i] != '\0')
	{
		if (s[i] == (char) c)
			return ((char *) &s[i]);
		i++;
	}
	if ((char)c == '\0')
		return ((char *)&s[i]);
	return (NULL);
}

int	ft_strncmp_parsing(const char *s1, const char *s2, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n && s1[i] && s2[i] && s1[i] == s2[i])
		i++;
	if (i == n)
		return (0);
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

int	ft_isspace_parsing(int c)
{
	return (c == ' ' || (c >= '\t' && c <= '\r'));
}

char	*ft_strtrim_parsing(char *s1, char *set)
{
	size_t	start;
	size_t	end;
	char	*new;

	if (!s1 || !set)
		return (NULL);
	start = 0;
	end = ft_strlen(s1);
	while (s1[start] && ft_strchr_parsing(set, s1[start]))
		start++;
	while (end > start && ft_strchr_parsing(set, s1[end - 1]))
		end--;
	new = ft_substr_parsing(s1, start, end - start);
	return (new);
}

int	check_value_range_parsing(t_mlx *data)
{
	if (data->color->floor != 1 || data->color->ceiling != 1)
		return (ft_putendl_fd("Error: Missing floor/ceiling color", 2), -1);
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
