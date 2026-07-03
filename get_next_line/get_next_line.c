/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehiany <@student.42vienna.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/20 10:55:42 by alehiany          #+#    #+#             */
/*   Updated: 2026/06/21 17:19:52 by alehiany         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include "../libft/libft.h"

static char	*extract_new_line(char *leftover)
{
	char	*next_line;
	int		i;

	i = 0;
	if (!leftover || !leftover[i])
		return (NULL);
	while (leftover[i] && leftover[i] != '\n')
		i++;
	next_line = malloc((i + 2) * sizeof(char));
	if (!next_line)
		return (NULL);
	i = 0;
	while (leftover[i] && leftover[i] != '\n')
	{
		next_line[i] = leftover[i];
		i++;
	}
	if (leftover[i] && leftover[i] == '\n')
		next_line[i++] = '\n';
	next_line[i] = '\0';
	return (next_line);
}

static char	*read_until_new_line(int fd, char *leftover)
{
	int		ret;
	char	*buff;

	ret = 1;
	buff = malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!buff)
		return (free(leftover), NULL);
	while (ret > 0)
	{
		ret = read(fd, buff, BUFFER_SIZE);
		if (ret < 0)
		{
			free(leftover);
			leftover = NULL;
			return (free(buff), NULL);
		}
		buff[ret] = '\0';
		if (ret == 0)
			break ;
		leftover = join_and_free_old(leftover, buff);
		if (ft_strchr(buff, '\n'))
			break ;
	}
	return (free(buff), leftover);
}

char	*clean_leftover(char	*leftover)
{
	int		i;
	int		j;
	char	*temp;

	i = 0;
	while (leftover[i] && leftover[i] != '\n')
		i++;
	if (!leftover[i])
	{
		free(leftover);
		return (NULL);
	}
	i++;
	temp = malloc((ft_strlen(leftover) - i + 1) * sizeof(char));
	if (!temp)
	{
		free(leftover);
		return (NULL);
	}
	j = 0;
	while (leftover[i])
		temp[j++] = leftover[i++];
	temp[j] = '\0';
	free(leftover);
	return (temp);
}

char	*get_next_line(int fd)
{
	static char	*leftover;
	char		*next_line;

	if (fd < 0 || BUFFER_SIZE <= 0)
	{
		free(leftover);
		leftover = NULL;
		return (NULL);
	}
	leftover = read_until_new_line(fd, leftover);
	if (!leftover)
		return (NULL);
	next_line = extract_new_line(leftover);
	if (!next_line)
	{
		free(leftover);
		leftover = NULL;
		return (NULL);
	}
	leftover = clean_leftover(leftover);
	return (next_line);
}
