/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/11 14:10:47 by monabati          #+#    #+#             */
/*   Updated: 2025/07/30 16:18:26 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*ft_substrg(char *s, size_t *j)
{
	size_t		i;
	size_t		k;
	char		*tmp;

	i = 0;
	k = 0;
	while (s[i] != '\n' && s[i] != '\0')
		i++;
	if (s[i] == '\n')
		i++;
	tmp = malloc((i + 1) * sizeof(char));
	if (!tmp)
		return (NULL);
	while (k < i)
	{
		tmp[k] = s[k];
		k++;
	}
	tmp[i] = '\0';
	*j = i;
	return (tmp);
}

static char	*ft_substr_new(char **s)
{
	char	*str;
	char	*tmp;
	size_t	j;

	if (!s || !*s)
		return (NULL);
	str = ft_substrg(*s, &j);
	if (!str)
		return (NULL);
	tmp = ft_strdup(*s + j);
	if (!tmp)
		return (free(str), str = NULL, NULL);
	free(*s);
	*s = tmp;
	return (str);
}

static char	*read_file(int fd, char **str)
{
	char	*tmp;
	ssize_t	byte_read;

	tmp = malloc((sizeof(char) * BUFFER_SIZE) + 1);
	if (!tmp)
		return (NULL);
	byte_read = 1;
	while (byte_read > 0)
	{
		byte_read = read(fd, tmp, BUFFER_SIZE);
		if (byte_read < 0)
			return (free(tmp), tmp = NULL, NULL);
		tmp[byte_read] = '\0';
		*str = ft_strjoing(&*str, tmp);
		if (ft_strchr(tmp, '\n'))
			break ;
	}
	free(tmp);
	return (*str);
}

char	*get_next_line(int fd)
{
	static char	*str;
	char		*line;

	if (BUFFER_SIZE <= 0 || read(fd, 0, 0) < 0
		|| BUFFER_SIZE > INT_MAX)
		return (free(str), str = NULL, NULL);
	if (!str)
		str = ft_strdup("");
	str = read_file(fd, &str);
	if (!str || *str == '\0')
		return (free(str), str = NULL, NULL);
	line = ft_substr_new(&str);
	return (line);
}
