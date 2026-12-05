/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ohissane <ohissane@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 16:03:08 by ohissane          #+#    #+#             */
/*   Updated: 2026/12/05 01:03:16 by ohissane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static t_list	*get_node(t_list **head_s, int fd)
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
	*head_s = new_n;
	return (new_n);
}

static void	free_n(int fd, t_list **head_s)
{
	t_list	*curr;
	t_list	*prev;

	curr = *head_s;
	prev = NULL;
	while (curr)
	{
		if (curr->fd == fd)
		{
			if (prev == NULL)
				*head_s = curr->next;
			else
				prev->next = curr->next;
			free(curr->stash);
			free(curr);
			return ;
		}
		prev = curr;
		curr = curr->next;
	}
}

static char	*readn(t_list *n)
{
	char	*buffer;
	char	*old_stash;
	ssize_t	bytes_read;

	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	bytes_read = 1;
	while (!ft_strchr(n->stash, '\n') && bytes_read > 0)
	{
		bytes_read = read(n->fd, buffer, BUFFER_SIZE);
		if (bytes_read > 0)
		{
			buffer[bytes_read] = '\0';
			old_stash = n->stash;
			n->stash = ft_strjoin(old_stash, buffer);
			free(old_stash);
			if (!n->stash)
				break ;
		}
	}
	free(buffer);
	if (bytes_read == -1 || !n->stash)
		return (NULL);
	return (n->stash);
}

static char	*cleanreturn(char **stash)
{
	char	*old_stash;
	char	*line;
	size_t	i;

	if (!*stash || !**stash)
		return (NULL);
	i = 0;
	while ((*stash)[i] && (*stash)[i] != '\n')
		i++;
	if ((*stash)[i] == '\n')
		i++;
	line = ft_substr(*stash, 0, i);
	old_stash = *stash;
	if (old_stash[i] && line)
		*stash = ft_substr(old_stash, i, ft_strlen(old_stash));
	else
		*stash = NULL;
	if (!line || (old_stash[i] && !*stash))
	{
		free(old_stash);
		free(line);
		return (NULL);
	}
	free(old_stash);
	return (line);
}

char	*get_next_line(int fd)
{
	static t_list	*head_s;
	t_list			*fd_node;
	char			*line;
	char			*tmp_s;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	fd_node = get_node(&head_s, fd);
	if (!fd_node)
		return (NULL);
	tmp_s = readn(fd_node);
	if (!tmp_s)
	{
		free_n(fd, &head_s);
		return (NULL);
	}
	fd_node->stash = tmp_s;
	line = cleanreturn(&fd_node->stash);
	if (!fd_node->stash || !line)
		free_n(fd, &head_s);
	return (line);
}
