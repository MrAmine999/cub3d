/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utlite_fonction.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 17:02:53 by hdazia            #+#    #+#             */
/*   Updated: 2025/10/01 13:56:05 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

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

int ft_isspace_parsing(int c)
{
    return (c == ' ' || (c >= '\t' && c <= '\r'));
}

char *ft_strtrim_parsing(char *s1, char *set)
{
    size_t start;
    size_t end;
    char *new;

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
	int		i;
	long	res;

	i = 0;
	res = 0;
	if (*str == '\0')
		return (-1);
	while (ft_isspace_parsing(str[i]))
		i++;
	if (str[i] == '-')
		return (-1);
	if (str[i] == '+')
		i++;
	if (!ft_isdigit_parsing(str[i]))
		return (-1);
	while (ft_isdigit_parsing(str[i]))
	{
		res = res * 10 + (str[i] - '0');
		if (res > INT_MAX)
			return (-1);
		i++;
	}
	while (ft_isspace_parsing(str[i]))
		i++;
	if (str[i] != '\0')
		return (-1);
	return (res);
}


int ftt_counter_word_parsing(char *str)
{
	int i = 0;
	int count = 0;

	while (str[i])
	{
		if (ft_isspace_parsing(str[i]) && (i == 0 || !ft_isspace_parsing(str[i - 1])))
			count++;
		i++;
	}
	if (i > 0 && !ft_isspace_parsing(str[i - 1]))
		count++;
	return count;
}
