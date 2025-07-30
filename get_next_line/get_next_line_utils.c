/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/11 14:10:56 by monabati          #+#    #+#             */
/*   Updated: 2025/07/30 16:16:43 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

// size_t	ft_strlen(const char *s)
// {
// 	size_t	len;

// 	len = 0;
// 	while (s[len])
// 		len++;
// 	return (len);
// }

char	*ft_strjoing(char **s1, char *s2)
{
	char	*join;
	size_t	i;
	size_t	j;

	if (!s1 || !*s1 || !s2)
		return (NULL);
	join = (char *)malloc(sizeof(char) * (ft_strlen(*s1) + ft_strlen(s2) + 1));
	if (!join)
		return (NULL);
	i = 0;
	while ((*s1)[i])
	{
		join[i] = (*s1)[i];
		i++;
	}
	j = 0;
	while (s2[j])
		join[i++] = s2[j++];
	join[i] = '\0';
	free(*s1);
	*s1 = join;
	return (join);
}

// char	*ft_strdup(const char *s1)
// {
// 	char	*cpy;
// 	size_t	len;
// 	size_t	i;

// 	len = ft_strlen(s1) + 1;
// 	cpy = (char *)malloc(sizeof(char) * len);
// 	if (!cpy)
// 		return (NULL);
// 	i = 0;
// 	while (i < len - 1)
// 	{
// 		cpy[i] = s1[i];
// 		i++;
// 	}
// 	cpy[i] = '\0';
// 	return (cpy);
// }

// char	*ft_strchr(const char *s, int c)
// {
// 	char	tmp;
// 	size_t	i;

// 	i = 0;
// 	tmp = (char) c;
// 	while (s[i])
// 	{
// 		if (s[i] == tmp)
// 			return ((char *) &s[i]);
// 		i++;
// 	}
// 	if (s[i] == tmp)
// 		return ((char *) &s[i]);
// 	return (NULL);
// }
