/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cleiron <cleiron@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 16:41:46 by cleiron           #+#    #+#             */
/*   Updated: 2026/11/29 19:23:33 by cleiron          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

//read() lit jusqu'à count octets depuis le descripteur de fichier fd dans le tampon pointé par buf.
//Si count vaut zéro, read() renvoie zéro et n'a pas d'autres effets. 
//Si count est supérieur à SSIZE_MAX, le résultat est indéfini.

//read() renvoie -1 s'il échoue, auquel cas errno contient le code d'erreur, 
//et la position de la tête de lecture est indéfinie. Sinon, read() renvoie le nombre d'octets lus 
//(0 en fin de fichier), et avance la tête de lecture de ce nombre. 
//Le fait que le nombre renvoyé soit plus petit que le nombre demandé n'est pas une erreur. 
//Ceci se produit à la fin du fichier, ou si on lit depuis un tube ou un terminal, 
//ou encore si read() a été interrompu par un signal. 


char	*get_next_line(int fd)
{
	ssize_t		nb_octs;
	char 		*buffer;
	static char	*pre_line;
	char 		*joined;
	char 		*temp;

	nb_octs = 0;
	buffer = malloc(BUFFER_SIZE +1);
	if (!buffer)
	return (NULL);
	nb_octs = read(fd, buffer, BUFFER_SIZE);
	while (nb_octs > 0)
	{
		buffer[nb_octs] = '\0';
		if (!pre_line)
			joined = ft_strjoin(buffer, "\0");
		else
			joined = ft_strjoin(pre_line, buffer);
		free(pre_line);
		pre_line = joined;
		if (!pre_line)
		{
			free(buffer);
			return (NULL);
		}
		temp = ft_strchr(pre_line, '\n');
		if (*temp == '\n')
			break ;
		nb_octs = read(fd, buffer, BUFFER_SIZE);
	}
	free(buffer);
	if (nb_octs < 0 || !pre_line)
	{
		free(pre_line);
		pre_line = NULL;
		return (NULL);
	}
	return (get_line(pre_line));
}

char	*get_line(char *s1)
{
	char 	*line;
	char	*temp;
	size_t	len;

	temp = ft_strchr(s1, '\n');
	len = (temp - s1);
	line = malloc(sizeof(char *) + len + 2);
	if (!line)
		return (NULL);
	if (*temp == '\n')
	{
		ft_linecpy(line, s1, len +1);
		line[len + 1] = '\0';
	}
	else
	{
		ft_linecpy(line, s1, len);
		line[len] = '\0';
	}
	return (line);
}


int main()
{
	char	*s1 = "hello\nsql";
	char	*s2 = "salut";
	char	*new;
	char	*line;
	char	*real1;

	new = ft_strjoin(s1, s2);
	printf("%s\n", new);
	line = get_line(s1);
	printf("%s\n", line);
	real1 = get_next_line(0);
	printf("%s\n", real1);
	return (0);
}

