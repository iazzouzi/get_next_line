/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iazzouzi <iazzouzi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/27 17:47:52 by iazzouzi          #+#    #+#             */
/*   Updated: 2025/12/01 10:20:24 by iazzouzi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "get_next_line_bonus.h"

int	cstrlen(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

int	nl_char(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '\n')
		{
			i++;
			break ;
		}
		i++;
	}
	return (i);
}

char	*csubstr2(char *str)
{
	char	*line;
	int		i;
	int		j;

	if (!str)
		return (NULL);
	i = nl_char(str);
	if (str[i] != '\0')
	{
		line = malloc((cstrlen(str) - i) + 1);
		if (!line)
			return (NULL);
		j = 0;
		while (str[i])
			line[j++] = str[i++];
		line[j] = 0;
	}
	else
		line = NULL;
	return (line);
}

char	*csubstr1(char *str)
{
	char	*line;
	int		i;
	int		j;

	if (!str)
		return (NULL);
	i = nl_char(str);
	line = malloc(i + 1);
	if (!line)
		return (NULL);
	j = 0;
	while (i)
	{
		line[j] = str[j];
		j++;
		i--;
	}
	line[j] = 0;
	return (line);
}

char	*cstrdup(char *str)
{
	char	*buf;
	int		i;

	buf = malloc(cstrlen(str) + 1);
	if (!buf)
		return (NULL);
	i = 0;
	while (str[i])
	{
		buf[i] = str[i];
		i++;
	}
	buf[i] = 0;
	return (buf);
}
