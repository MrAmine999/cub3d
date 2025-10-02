/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_malloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdazia <hdazia@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 08:53:16 by hdazia            #+#    #+#             */
/*   Updated: 2025/10/02 12:11:14 by hdazia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

t_gc	**get_gc_head_parsing(void)
{
	static t_gc	*head;

	return (&head);
}

void	ft_gc_free_all_parsing(void)
{
	t_gc	*tmp;
	t_gc	*next;
	t_gc	**head;

	head = get_gc_head_parsing();
	tmp = *head;
	while (tmp)
	{
		next = tmp->next;
		free(tmp->ptr);
		free(tmp);
		tmp = next;
	}
	*head = NULL;
}

void	ft_error_parsing(const char *str)
{
	ft_gc_free_all_parsing();
	if (str)
	{
		printf("\033[1;31mError: %s\033[0m\n", str);
		exit(EXIT_FAILURE);
	}
	exit(EXIT_SUCCESS);
}

void	ft_gc_add_parsing(void *ptr)
{
	t_gc	*tmp;
	t_gc	*new_node;
	t_gc	**head;

	if (!ptr)
		return ;
	head = get_gc_head_parsing();
	tmp = *head;
	while (tmp)
	{
		if (tmp->ptr == ptr)
			return ;
		tmp = tmp->next;
	}
	new_node = malloc(sizeof(t_gc));
	if (!new_node)
	{
		free(ptr);
		ft_error_parsing("Failed to allocate GC node");
	}
	new_node->ptr = ptr;
	new_node->next = *head;
	*head = new_node;
}

void	*ft_alloc_parsing(size_t size)
{
	void	*ptr;

	ptr = malloc(size);
	if (!ptr)
		ft_error_parsing("Failed to allocate memory");
	ft_gc_add_parsing(ptr);
	return (ptr);
}
