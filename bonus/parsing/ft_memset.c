/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memset.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 11:53:45 by hdazia            #+#    #+#             */
/*   Updated: 2025/10/01 13:55:31 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

void	*ft_memset_parsing(void *b, int c, size_t len)
{
	size_t			i;
	unsigned char	*p_b;

	p_b = (unsigned char *)b;
	i = 0;
	if (len == 0)
		return (b);
	while (i < len)
	{
		p_b[i] = (unsigned char )c;
		i++;
	}
	return (b);
}
