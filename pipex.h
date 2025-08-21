/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 07:17:40 by fel-khat          #+#    #+#             */
/*   Updated: 2025/08/18 07:17:41 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <unistd.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <sys/stat.h>
# include <fcntl.h>
# include <stdlib.h>
# include <stdio.h>

typedef struct s_pipex
{
	pid_t	pid1;
	pid_t	pid2;
	int		tube[2];
	int		infile;
	int		outfile;
}	t_pipex;

char	**get_paths(char **envp);
char	*get_cmd(char **paths, char *cmd);

void	error_exit(char *msg);
void	ft_putstr_fd(char *s, int fd);
size_t	ft_strlen(const char *s);
char	*ft_strjoin(char const *s1, char const *s2);
char	*ft_strnstr(const char *h, const char *n, size_t len);
char	*ft_strdup(const char *s);
void	free_split(char **arr);

char	**ft_split(char const *s, char c);

void	child_process(t_pipex p, char **argv, char **envp);
void	parent_process(t_pipex p, char **argv, char **envp);

#endif