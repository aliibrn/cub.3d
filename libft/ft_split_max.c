/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split_max.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abbouram <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/13 21:25:44 by abbouram          #+#    #+#             */
/*   Updated: 2024/09/13 21:25:50 by abbouram         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stddef.h>
#include <stdlib.h>

static char	**ft_free(char **s, int j)
{
	int	i;

	i = 0;
	while (i < j)
	{
		free(s[i]);
		i++;
	}
	free(s);
	return (NULL);
}

static int	count_words(const char *s)
{
	int	i;
	int	count;
	int	in_word;

	i = 0;
	count = 0;
	in_word = 0;
	while (s[i])
	{
		if ((s[i] != ' ' && s[i] != '\t' && s[i] != '\n') && !in_word)
		{
			count++;
			in_word = 1;
		}
		else if (s[i] == ' ' || s[i] == '\t' || s[i] == '\n')
			in_word = 0;
		i++;
	}
	return (count);
}

static char	*ft_word_split(const char *str, int start, int end)
{
	char	*word;
	int		i;

	i = 0;
	word = (char *)malloc(end - start + 1);
	if (!word)
		return (NULL);
	while (start < end)
	{
		word[i] = str[start];
		i++;
		start++;
	}
	word[i] = '\0';
	return (word);
}

static char	**ft_sep_word(const char *str, int word_count, int start)
{
	int		i;
	int		j;
	char	**p;

	j = 0;
	i = 0;
	p = (char **)malloc(sizeof(char *) * (word_count + 1));
	while (str[i] && j < word_count)
	{
		while (str[i] && (str[i] == ' ' || str[i] == '\t' || str[i] == '\n'))
			i++;
		start = i;
		while (str[i] && str[i] != ' ' && str[i] != '\t' && str[i] != '\n')
			i++;
		if (i > start)
		{
			p[j] = ft_word_split(str, start, i);
			if (!p[j])
				return (ft_free(p, j));
			j++;
		}
	}
	p[j] = NULL;
	return (p);
}

char	**ft_split_max(const char *s)
{
	char	**w;
	int		word_count;
	int		start;

	start = 0;
	if (!s)
		return (NULL);
	word_count = count_words(s);
	if (word_count == 0)
	{
		return (NULL);
	}
	w = ft_sep_word(s, word_count, start);
	return (w);
}
