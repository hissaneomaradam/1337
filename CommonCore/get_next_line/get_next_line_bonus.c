/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ohissane <ohissane@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 16:03:08 by ohissane          #+#    #+#             */
/*   Updated: 2026/11/29 21:07:06 by ohissane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"
#include <stdlib.h>

t_list	*get_node(t_list **head_s, int fd)
{
	t_list	*curr;
	t_list	*new_n;

	curr = *head_s;
	while (curr)
	{
		if (curr->fd == fd)
			return (curr);
		curr = curr->next;
	}
	new_n = malloc(sizeof(t_list));
	if (!new_n)
		return (NULL);
	new_n->fd = fd;
	new_n->stash = NULL;
	new_n->next = *head_s;
}

char	*get_next_line_bonus(int fd)
{
	static t_list	*head_s;
	t_list			*fd_node;
	char			*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	fd_node = get_node(&head_s, fd);
	if (!fd_node)
		return (NULL);

}
