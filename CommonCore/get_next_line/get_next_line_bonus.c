/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ohissane <ohissane@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 16:03:08 by ohissane          #+#    #+#             */
/*   Updated: 2026/11/28 17:46:18 by ohissane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*get_next_line_bonus(int fd)
{
	static t_list	*head_s;
	t_list			*fd_node;
	char			*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
}
