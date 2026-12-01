/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clpincho <clpincho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 16:41:46 by cleiron           #+#    #+#             */
/*   Updated: 2026/12/01 15:50:20 by clpincho         ###   ########.fr       */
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
	
	if (fd < 0 || (read(fd, NULL,0) < 0))
		return (NULL);
	buffer = malloc(BUFFER_SIZE +1);
	if (!buffer)
		return (NULL);
	while (read(fd, buffer, BUFFER_SIZE) != 0, )
	{
		read(fd, buffer, BUFFER_SIZE);
		
	}
	return (get_line(pre_line));
}

// char	*ft_strdup(char *test)
// {
// 	size_t	len;
// 	char *new;
// 	int i;

// 	i = 0;
// 	len = ft_strlen(test);
// 	new = malloc(len +1);
// 	if (!new)
// 		return (NULL);
// 	while (test[i] != '\0')
// 	{
// 		new[i] = test[i];
// 		i++;
// 	}
// 	new[i] = '\0';
// 	return (new);
// }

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
	new = malloc(sizeof(char *) + len +1);
	if (!new)
	{
		free(pre_line);
		return (NULL);
	}
	ft_linecpy(new, (temp +1), len);
	new[len] = '\0';
	return (new);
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
	char	*str;
	
	str = ft_strdup("ramen\namen");
	if (!str)
		return (1);
	str = reset_static(str);
	printf("%s\n", str);
	free(str);
	// new = ft_strjoin(s1, s2);
	// printf("%s\n", new);
	// line = get_line(s1);
	// printf("%s\n", line);
	
	// printf("%s\n", real1);
	return (0);
}

