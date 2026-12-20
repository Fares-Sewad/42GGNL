/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsewad <fsewad@student.42amman.com>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 11:50:27 by fsewad            #+#    #+#             */
/*   Updated: 2026/12/20 12:56:51 by fsewad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*read_and_stash(int fd, char *stash)
{
	char	*buff;
	char	*temp;
	int		bytes_read;

	buff = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buff)
		return (NULL);
	bytes_read = 1;
	while (!stchr(stash, '\n') && bytes_read > 0)
	{
		bytes_read = read(fd, buff, BUFFER_SIZE);
		if (bytes_read == -1)
		{
			clean_if_read_err(buff, stash);
			return (NULL);
		}
		buff[bytes_read] = '\0';
		if (!stash)
			stash = stdup("");
		temp = join(stash, buff);
		free(stash);
		stash = temp;
	}
	free(buff);
	return (stash);
}

void	clean_if_read_err(char *buff, char *stash)
{
	free(buff);
	free(stash);
}

char	*exl_line(char *stash)
{
	char	*temp;
	int		i;

	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i] == '\n')
		i++;
	temp = malloc (i + 1);
	if (!temp)
		return (NULL);
	mcpy(temp, stash, i);
	temp[i] = '\0';
	return (temp);
}

char	*clean_st(char *stash)
{
	char	*new_stash;
	char	*new_stash_ptr;

	new_stash_ptr = stchr(stash, '\n');
	if (!new_stash_ptr)
	{
		free(stash);
		return (NULL);
	}
	new_stash = stdup(new_stash_ptr + 1);
	free(stash);
	return (new_stash);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = read_and_stash(fd, stash);
	if (!stash)
		return (NULL);
	if (stash[0] == '\0')
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	line = exl_line(stash);
	stash = clean_st(stash);
	return (line);
}
/*
int	main(void)
{
	int	fd;
	char	*p;
	int	i;
	
	i = 1;
	fd = open("text.txt", O_RDONLY);


	printf("%s", get_next_line(fd));
	printf("%s", get_next_line(fd));
	return (0);
}
*/
/*
int    main(void)
{
     int        fd;
     char    *res;
 
     fd = open("text.txt", O_RDONLY);
     if (fd == -1)
    {
         printf("File not found! Check the file name.\n");
         return (1);
    }
     res = get_next_line(fd);
     printf("Stash:\n[%s]\n", res);
     free(res);
     close(fd);
     return (0);
}
*/