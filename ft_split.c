/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 07:17:20 by fel-khat          #+#    #+#             */
/*   Updated: 2025/08/18 07:17:21 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static int	count_words(const char *s, char c)
{
	int	count;
	int	in;

	count = 0;
	in = 0;
	while (*s)
	{
		if (*s != c && !in)
		{
			in = 1;
			count++;
		}
		else if (*s == c)
			in = 0;
		s++;
	}
	return (count);
}

static char	*word_dup(const char *start, int len)
{
	char	*res;
	int		i;

	res = (char *)malloc(len + 1);
	if (!res)
		return (NULL);
	i = 0;
	while (i < len)
	{
		res[i] = start[i];
		i++;
	}
	res[i] = '\0';
	return (res);
}

static char	*next_word(const char **s, char c)
{
	const char	*st;
	int			len;

	while (**s && **s == c)
		(*s)++;
	st = *s;
	while (**s && **s != c)
		(*s)++;
	len = (int)(*s - st);
	return (word_dup(st, len));
}

char	**ft_split(char const *s, char c)
{
	char	**tab;
	int		wc;
	int		i;

	if (!s)
		return (NULL);
	wc = count_words(s, c);
	tab = (char **)malloc(sizeof(char *) * (wc + 1));
	if (!tab)
		return (NULL);
	i = 0;
	while (i < wc)
	{
		tab[i] = next_word(&s, c);
		if (!tab[i])
		{
			free_split(tab);
			return (NULL);
		}
		i++;
	}
	tab[i] = NULL;
	return (tab);
}
