/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdazia <hdazia@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 20:49:06 by hdazia            #+#    #+#             */
/*   Updated: 2025/07/15 14:05:23 by hdazia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

static char	*ft_print_strings(char *str, const char *s, int j, int word_len)
{
	int	i;

	i = 0;
	while (word_len > 0)
	{
		str[i] = s[j - word_len];
		i++;
		word_len--;
	}
	str[i] = '\0';
	return (str);
}

static char	**ft_split_string(char const *s, char c, char **s1, int c_words)
{
	int	j;
	int	word;
	int	word_len;

	j = 0;
	word = 0;
	word_len = 0;
	while (word < c_words)
	{
		while (s[j] && s[j] == c)
			j++;
		while (s[j] && s[j] != c)
		{
			j++;
			word_len++;
		}
		s1[word] = (char *)ft_alloc((word_len + 1) * sizeof(char));
		if (!s1[word])
			return (0);
		ft_print_strings(s1[word], s, j, word_len);
		word_len = 0;
		word++;
	}
	s1[word] = NULL;
	return (s1);
}

static int	ft_count_words(const char *s, char ch)
{
	int	i;
	int	c_word;

	i = 0;
	c_word = 0;
	while (s[i] != '\0')
	{
		if (s[i] == ch)
			i++;
		else
		{
			c_word++;
			while (s[i] != '\0' && s[i] != ch)
				i++;
		}
	}
	return (c_word);
}

char	**ft_split(char const *s, char c)
{
	char			**s1;
	unsigned int	c_words;

	if (!s)
		return (NULL);
	c_words = ft_count_words(s, c);
	s1 = (char **)ft_alloc((c_words + 1) * sizeof(char *));
	if (!s1)
		return (NULL);
	s1 = ft_split_string(s, c, s1, c_words);
	return (s1);
}