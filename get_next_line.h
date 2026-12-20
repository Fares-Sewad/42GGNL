/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsewad <fsewad@student.42amman.com>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 12:27:18 by fsewad            #+#    #+#             */
/*   Updated: 2026/12/20 13:04:13 by fsewad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H
# ifndef BUFFER_SIZE 
#  define BUFFER_SIZE 4
# endif

# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <fcntl.h>

char	*join(char const *s1, char const *s2);
size_t	stlen(const char *str);
char	*stchr(const char *s, int c);
char	*stdup(const char *s);
void	*mcpy(void *dest, const void *src, size_t n);
char	*read_and_stash(int fd, char *stash);
void	clean_if_read_err(char *buff, char *stash);
char	*exl_line(char *stash);
char	*clean_st(char *stash);
char	*get_next_line(int fd);

#endif
