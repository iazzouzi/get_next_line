/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iazzouzi <iazzouzi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/27 09:31:48 by iazzouzi          #+#    #+#             */
/*   Updated: 2025/12/01 14:59:41 by iazzouzi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "get_next_line.h"

int	nl_check(char *line)
{
	int	i;

	if (!line)
		return (1);
	i = 0;
	while (line[i])
	{
		if (line[i] == '\n')
			return (0);
		i++;
	}
	return (1);
}

char	*cstrjoin(char *line, char *buf)
{
	char	*str;
	int		i;
	int		j;

	if (!line)
		return (cstrdup(buf));
	str = malloc(cstrlen(line) + cstrlen(buf) + 1);
	if (!str)
		return (NULL);
	i = 0;
	while (line[i])
	{
		str[i] = line[i];
		i++;
	}
	j = 0;
	while (buf[j])
		str[i++] = buf[j++];
	str[i] = 0;
	return (str);
}

char	*read_to_line(int fd, char *line)
{
	ssize_t	n;
	char	*temp;
	char	*buf;

	buf = malloc((size_t)BUFFER_SIZE + 1);
	if (!buf)
		return (free(line), NULL);
	n = 1;
	while (nl_check(line) && n > 0)
	{
		n = read(fd, buf, BUFFER_SIZE);
		if (n <= 0)
			break ;
		buf[n] = 0;
		temp = cstrjoin(line, buf);
		free(line);
		line = temp;
	}
	free(buf);
	if (n == -1)
		return (free(line), NULL);
	return (line);
}

char	*get_next_line(int fd)
{	
	static char	*line;
	char		*fline;
	char		*temp;

	if (fd < 0 || BUFFER_SIZE == 0)
		return (NULL);
	line = read_to_line(fd, line);
	fline = csubstr1(line);
	temp = csubstr2(line);
	free(line);
	line = temp;
	return (fline);
}
