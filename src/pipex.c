/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tzammar <tzammar@student.42beirut.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 22:07:21 by tzammar           #+#    #+#             */
/*   Updated: 2026/02/04 19:06:57 by tzammar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	close_parent_fd(t_data *data)
{
	if (data->infd >= 0)
		close(data->infd);
	if (data->outfd >= 0)
		close(data->outfd);
}

int	main(int ac, char **av, char **envp)
{
	struct s_data	data;

	if (ac < 5)
	{
		ft_printf("pipex: usage:\n./pipex infile cmd1 cmd2 ... cmdn outfile\n");
		ft_printf("./pipex here_doc LIMITER cmd1 cmd2 outfile\n");
		return (1);
	}
	data.outfile = av[ac - 1];
	data.infile = av[1];
	data.av = av;
	data.ac = ac;
	data.envp = envp;
	check_access(&data);
	if (data.hd && ac < 6)
	{
		ft_printf("pipex: usage:\n./pipex infile cmd1 cmd2 ... cmdn outfile\n");
		ft_printf("./pipex here_doc LIMITER cmd1 cmd2 outfile\n");
		return (1);
	}
	get_fd(&data);
	return (excute_cmd(&data));
}
