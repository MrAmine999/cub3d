/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 20:49:06 by hdazia            #+#    #+#             */
/*   Updated: 2025/10/01 17:25:19 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

static char	*ft_print_strings_parsing(char *str, const char *s,
int j, int word_len)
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

static char	**ft_split_string_parsing(char const *s, char c,
char **s1, int c_words)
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
		s1[word] = (char *)ft_alloc_parsing((word_len + 1) * sizeof(char));
		if (!s1[word])
			return (0);
		ft_print_strings_parsing(s1[word], s, j, word_len);
		word_len = 0;
		word++;
	}
	s1[word] = NULL;
	return (s1);
}

static int	ft_count_words_parsing(const char *s, char ch)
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

char	**ft_split_parsing(char const *s, char c)
{
	char			**s1;
	unsigned int	c_words;

	if (!s)
		return (NULL);
	c_words = ft_count_words_parsing(s, c);
	s1 = (char **)ft_alloc_parsing((c_words + 1) * sizeof(char *));
	if (!s1)
		return (NULL);
	s1 = ft_split_string_parsing(s, c, s1, c_words);
	return (s1);
}
