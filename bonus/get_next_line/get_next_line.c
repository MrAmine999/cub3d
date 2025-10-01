/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 13:11:17 by hdazia            #+#    #+#             */
/*   Updated: 2025/10/01 17:23:40 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

void	*check_null_parsing(char **buffer, char **storing)
{
	if (!*buffer)
	{
		*storing = NULL;
		return (NULL);
	}
	else if (!*storing)
	{
		*buffer = NULL;
		return (NULL);
	}
	return (*buffer);
}

int	ft_find_parsing(const char *str)
{
	int	i;

	i = 0;
	while (str[i] != '\0')
	{
		if (str[i] == '\n')
			return (i);
		i++;
	}
	return (-1);
}

char	*ft_get_parsing(char **storing, int place_nline)
{
	char	*line;

	if (!*storing)
		return (NULL);
	line = ft_substr_parsing(*storing, 0, place_nline + 1);
	*storing = ft_stored_string_parsing(storing, place_nline + 1);
	return (line);
}

char	*ft_stored_string_parsing(char **str, int place_nline)
{
	char	*remember;
	size_t	len_str;

	if (!*str)
		return (NULL);
	len_str = ft_strlen(*str);
	remember = ft_substr_parsing(*str, place_nline, len_str);
	*str = NULL;
	return (remember);
}

char	*get_next_line_parsing(int fd)
{
	static char	*stord;
	char		*buff;
	ssize_t		read_return;

	buff = ft_alloc_parsing((size_t)90 + 1);
	if (!stord)
		stord = ft_strdup_parsing("");
	if (check_null_parsing(&buff, &stord) == NULL)
		return (NULL);
	read_return = read(fd, buff, 90);
	while (read_return >= 0)
	{
		buff[read_return] = '\0';
		stord = ft_strjoin_parsing(stord, buff);
		if (!stord)
			break ;
		if (ft_find_parsing(stord) != -1)
			return (ft_get_parsing(&stord, ft_find_parsing(stord)));
		if (!read_return && !stord[0])
			break ;
		if (!read_return)
			return (ft_stored_string_parsing(&stord, 0));
		read_return = read(fd, buff, 90);
	}
	return ((stord = NULL), NULL);
}
