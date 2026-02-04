/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   excute.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tzammar <tzammar@student.42beirut.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 17:03:40 by tzammar           #+#    #+#             */
/*   Updated: 2026/02/04 19:06:58 by tzammar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static char	*find_path(t_data *data, char	*cmd)
{
	int		i;
	char	**paths;
	char	*path;
	char	*full_path;

	if (ft_strchr(cmd, '/') && access(cmd, X_OK) == 0)
		return (ft_strdup(cmd));
	i = 0;
	while (data->envp[i] && ft_strncmp(data->envp[i], "PATH=", 5) != 0)
		i++;
	if (!data->envp[i])
		return (NULL);
	paths = ft_split(data->envp[i] + 5, ':');
	i = 0;
	while (paths[i])
	{
		path = ft_strjoin(paths[i], "/");
		full_path = ft_strjoin(path, cmd);
		free(path);
		if (access(full_path, X_OK) == 0)
			return (free_split(paths), full_path);
		free(full_path);
		i++;
	}
	return (free_split(paths), NULL);
}

static void	child(t_data *data, int i, int infd, int outfd)
{
	char	*cmd_path;
	char	**arg;

	if (infd < 0)
		infd = open("/dev/null", O_RDONLY);
	if (outfd < 0)
		exit (1);
	dup2(infd, 0);
	dup2(outfd, 1);
	close(infd);
	close(outfd);
	close_parent_fd(data);
	arg = split_arg(data->av[i]);
	cmd_path = find_path(data, arg[0]);
	if (!cmd_path)
	{
		ft_printf("pipex: command not found: %s\n", arg[0]);
		free_split(arg);
		exit (127);
	}
	execve(cmd_path, arg, data->envp);
	free(cmd_path);
	free_split(arg);
	exit (127);
}

static int	get_status(pid_t last_pid)
{
	int		status;
	int		last_status;
	pid_t	wpid;

	last_status = 0;
	wpid = wait(&status);
	while (wpid > 0)
	{
		if (wpid == last_pid && WIFEXITED(status))
			last_status = WEXITSTATUS(status);
		wpid = wait(&status);
	}
	return (last_status);
}

static int	handle_child(t_data *data, int i, int prev_fd, int *pfd)
{
	pid_t	pid;

	if (i < data->ac - 2 && pipe(pfd) == -1)
		return (ft_printf("pipex: pipe error\n"), -1);
	pid = fork();
	if (pid == -1)
		return (ft_printf("pipex: pipe error\n"), -1);
	if (pid == 0)
	{
		if (i < data->ac - 2)
		{
			close(pfd[0]);
			child(data, i, prev_fd, pfd[1]);
		}
		else
			child(data, i, prev_fd, data->outfd);
	}
	if (prev_fd != data->infd)
		close(prev_fd);
	if (i < data->ac - 2)
		close(pfd[1]);
	return (pid);
}

int	excute_cmd(t_data *data)
{
	int		i;
	int		pfd[2];
	int		prev_fd;
	pid_t	last_pid;
	pid_t	pid;

	prev_fd = data->infd;
	if (data->hd)
		i = 3;
	else
		i = 2;
	last_pid = -1;
	while (i <= data->ac - 2)
	{
		pid = handle_child(data, i, prev_fd, pfd);
		if (pid == -1)
			return (1);
		if (i < data->ac - 2)
			prev_fd = pfd[0];
		if (i == data->ac - 2)
			last_pid = pid;
		i++;
	}
	close_parent_fd(data);
	return (get_status(last_pid));
}
