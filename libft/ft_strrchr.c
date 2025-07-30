/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/26 16:27:33 by monabati          #+#    #+#             */
/*   Updated: 2024/10/26 20:19:32 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strrchr(const char *s, int c)
{
	char	tmp;
	size_t	i;

	i = ft_strlen(s);
	tmp = (char) c;
	if (s[i] == tmp)
		return ((char *) &s[i]);
	i--;
	while (i >= 0 && i <= ft_strlen(s))
	{
		if (s[i] == tmp)
			return ((char *) &s[i]);
		i--;
	}
	return (NULL);
}
