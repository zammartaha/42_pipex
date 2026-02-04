/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   util.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tzammar <tzammar@student.42beirut.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 00:42:56 by tzammar           #+#    #+#             */
/*   Updated: 2026/02/04 19:06:56 by tzammar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	free_split(char	**arr)
{
	int	i;

	if (!arr)
		return ;
	i = 0;
	while (arr[i])
	{
		free (arr[i]);
		i++;
	}
	free (arr);
}

char	**split_arg(char *av)
{
	char	**arg;

	arg = ft_split(av, ' ');
	if (!arg || !arg[0])
	{
		ft_printf("pipex: memory allocation error\n");
		free_split(arg);
		exit(1);
	}
	return (arg);
}

void	check_access(t_data *data)
{
	if (access(data->outfile, F_OK) != -1 && access(data->outfile, W_OK) == -1)
		ft_printf("pipex: %s: Permission denied\n", data->outfile);
	if (ft_strlen(data->infile) == 8 && \
	ft_strncmp(data->infile, "here_doc", 8) == 0)
	{
		data->hd = 1;
		return ;
	}
	else
		data->hd = 0;
	if (access(data->infile, F_OK) == -1)
		ft_printf("pipex: %s: No such file or directory\n", data->infile);
	else if (access(data->infile, R_OK) == -1)
		ft_printf("pipex: %s: Permission denied\n", data->infile);
}

static int	here_doc(t_data *data)
{
	int		pfd[2];
	char	*line;

	if (pipe(pfd) == -1)
		return (ft_printf("pipex: pipe error\n"), -1);
	ft_printf("pipex heredoc> ");
	line = get_next_line(0);
	while (line && !(ft_strlen(line) - 1 == ft_strlen(data->av[2]) && \
	ft_strncmp(line, data->av[2], ft_strlen(data->av[2])) == 0))
	{
		ft_printf("pipex heredoc> ");
		write(pfd[1], line, ft_strlen(line));
		free(line);
		line = get_next_line(0);
	}
	free(line);
	close(pfd[1]);
	return (pfd[0]);
}

void	get_fd(t_data *data)
{
	if (data->hd)
	{
		data->infd = here_doc(data);
		data->outfd = open(data->outfile, O_WRONLY | O_CREAT | O_APPEND, 0644);
	}
	else
	{
		data->infd = open(data->infile, O_RDONLY);
		data->outfd = open(data->outfile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	}
	if (data->outfd < 0)
		close(data->outfd);
}
