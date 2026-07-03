/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehiany <@student.42vienna.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/25 16:41:42 by alehiany          #+#    #+#             */
/*   Updated: 2026/05/11 10:35:56 by alehiany         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	word_count(char const *s, char c)
{
	int	i;
	int	count;
	int	new_word;

	i = 0;
	new_word = 1;
	count = 0;
	while (s[i] != '\0')
	{
		if (new_word && s[i] != c)
		{
			new_word = 0;
			count++;
		}
		if (!new_word && s[i] == c)
			new_word = 1;
		i++;
	}
	return (count);
}

static char	*word_copy(char *str, int start, int end)
{
	char	*s;
	int		i;

	i = 0;
	s = (char *)malloc((end - start + 1) * sizeof(char));
	if (!s)
		return (NULL);
	while (start < end)
	{
		s[i] = str[start];
		i++;
		start++;
	}
	s[i] = '\0';
	return (s);
}

static int	free_res(char **res, int j)
{
	while (j > 0)
	{
		j--;
		free(res[j]);
	}
	free(res);
	return (-1);
}

static int	fill_words(char const *s, char c, char **res)
{
	int	i;
	int	j;
	int	start;

	i = 0;
	j = 0;
	while (s[i])
	{
		while (s[i] && s[i] == c)
			i++;
		if (!s[i])
			break ;
		start = i;
		while (s[i] && s[i] != c)
			i++;
		res[j] = word_copy((char *)s, start, i);
		if (!res[j])
			return (free_res(res, j));
		j++;
	}
	res[j] = NULL;
	return (0);
}

char	**ft_split(char const *s, char c)
{
	char	**res;

	if (!s)
		return (NULL);
	res = (char **)malloc((word_count(s, c) + 1) * sizeof(char *));
	if (!res)
		return (NULL);
	if (fill_words(s, c, res) == -1)
		return (NULL);
	return (res);
}
