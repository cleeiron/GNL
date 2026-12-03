/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cleiron <cleiron@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 16:41:46 by cleiron           #+#    #+#             */
/*   Updated: 2026/12/02 15:40:06 by cleiron          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char *clean_str(char *str)
{
	free(str);
	return (NULL);
}

char	*get_next_line(int fd)
{
	ssize_t		nb_octs;
	char 		*buffer;
	static char	*pre_line;
	char 		*joined;
	char 		*temp;

	nb_octs = 1;
	
	if (fd < 0 || (read(fd, NULL,0) < 0) || BUFFER_SIZE <= 0)
	{
		pre_line = clean_str(pre_line);
		return (NULL);
	}
	buffer = malloc(BUFFER_SIZE +1);
	if (!buffer)
	{
		pre_line = clean_str(pre_line);
		return (NULL);
	}
	while (nb_octs > 0 && (!pre_line || !ft_strchr(pre_line, '\n')))
	{
		nb_octs = read(fd, buffer, BUFFER_SIZE);
		if (nb_octs == -1)
		{
			free(buffer);
			pre_line = clean_str(pre_line);
			return (NULL);
		}
		if (nb_octs == 0)
			break ;
		buffer[nb_octs] = '\0';
		joined = ft_strjoin(pre_line, buffer);
		if (!joined)
		{
			free(buffer);
			pre_line = clean_str(pre_line);
			return (NULL);
		}
		free(pre_line);
		pre_line = joined;
	}
	free(buffer);
	if (!pre_line || pre_line[0] == '\0')
	{
		pre_line = clean_str(pre_line);
		return (NULL);
	}
	temp = get_line(pre_line);
	if (!temp)
	{
		pre_line = clean_str(pre_line);
		return (NULL);
	}
	pre_line = reset_static(pre_line);
	return (temp);
}

char	*reset_static(char *pre_line)
{
	size_t	len;
	char	*temp;
	char	*new;

	temp = ft_strchr(pre_line, '\n');
	if (!temp || *(temp + 1) == '\0')
	{
		free(pre_line);
		return (NULL);
	}
	len = ft_strlen(temp +1);
	new = malloc(len +1);
	if (!new)
	{
		free(pre_line);
		return (NULL);
	}
	ft_linecpy(new, (temp +1), len);
	new[len] = '\0';
	free(pre_line);
	return (new);
}

char	*get_line(char *s1)
{
	char 	*line;
	char	*temp;
	size_t	len;

	temp = ft_strchr(s1, '\n');
	if (temp)
		len = (temp - s1 +1);
	else
		len = ft_strlen(s1);
	line = malloc(len + 1);
	if (!line)
		return (NULL);
	ft_linecpy(line, s1, len);
	line[len] = '\0';
	return (line);
}

int main(void)
{
    int     fd;
    char    *line;

    fd = open("test.txt", O_RDONLY);
    if (fd == -1)
    {
        printf("Erreur d'ouverture du fichier\n");
        return (1);
    }
    line = get_next_line(fd);
    while (line)
    {
        printf("%s", line);
        free(line);
        line = get_next_line(fd);
    }
    close(fd);
    return (0);
}
