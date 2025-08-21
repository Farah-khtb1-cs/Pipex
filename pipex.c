/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 07:17:35 by fel-khat          #+#    #+#             */
/*   Updated: 2025/08/18 07:17:36 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static void	init_files(t_pipex *p, char **argv)
{
	p->infile = open(argv[1], O_RDONLY);
	if (p->infile == -1)
	{
		perror(argv[1]);
		p->infile = open("/dev/null", O_RDONLY);
	}
	p->outfile = open(argv[4], O_CREAT | O_RDWR | O_TRUNC, 0644);
	if (p->outfile == -1)
		error_exit("open outfile");
	if (pipe(p->tube) == -1)
		error_exit("pipe");
}

static void	start_process(t_pipex *p, char **argv, char **envp)
{
	p->pid1 = fork();
	if (p->pid1 == -1)
		error_exit("fork");
	if (p->pid1 == 0)
		child_process(*p, argv, envp);
	close(p->tube[1]);
	p->pid2 = fork();
	if (p->pid2 == -1)
		error_exit("fork");
	if (p->pid2 == 0)
		parent_process(*p, argv, envp);
	close(p->tube[0]);
}

int	main(int argc, char **argv, char **envp)
{
	t_pipex	p;
	int		status;

	if (argc != 5)
	{
		ft_putstr_fd("Usage: ./pipex file1 cmd1 cmd2 file2\n", 2);
		return (1);
	}
	init_files(&p, argv);
	start_process(&p, argv, envp);
	waitpid(p.pid1, NULL, 0);
	waitpid(p.pid2, &status, 0);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (1);
}
