/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 07:17:46 by fel-khat          #+#    #+#             */
/*   Updated: 2025/08/18 07:17:47 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	exec_cmd(char *argv, char **envp)
{
	char	**cmd;
	char	**paths;
	char	*path;

	cmd = ft_split(argv, ' ');
	if (!cmd || !cmd[0] || !cmd[0][0])
	{
		ft_putstr_fd("pipex: command not found\n", 2);
		free_split(cmd);
		exit(127);
	}
	paths = get_paths(envp);
	path = get_cmd(paths, cmd[0]);
	if (!path)
	{
		ft_putstr_fd("pipex: command not found: ", 2);
		ft_putstr_fd(cmd[0], 2);
		ft_putstr_fd("\n", 2);
		free_split(cmd);
		free_split(paths);
		exit(127);
	}
	execve(path, cmd, envp);
	error_exit("execve");
}

void	child_process(t_pipex p, char **argv, char **envp)
{
	if (dup2(p.infile, STDIN_FILENO) == -1)
		error_exit("dup2 in");
	if (dup2(p.tube[1], STDOUT_FILENO) == -1)
		error_exit("dup2 out");
	close(p.tube[0]);
	close(p.tube[1]);
	close(p.infile);
	close(p.outfile);
	exec_cmd(argv[2], envp);
}

void	parent_process(t_pipex p, char **argv, char **envp)
{
	if (dup2(p.tube[0], STDIN_FILENO) == -1)
		error_exit("dup2 in");
	if (dup2(p.outfile, STDOUT_FILENO) == -1)
		error_exit("dup2 out");
	close(p.tube[1]);
	close(p.tube[0]);
	close(p.infile);
	close(p.outfile);
	exec_cmd(argv[3], envp);
}
