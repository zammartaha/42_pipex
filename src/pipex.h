/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tzammar <tzammar@student.42beirut.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 21:08:14 by tzammar           #+#    #+#             */
/*   Updated: 2026/02/04 19:07:03 by tzammar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H
# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include<string.h>
# include <errno.h>
# include <fcntl.h>
# include <sys/wait.h>
# include "libft.h"
# include "ft_printf.h"
# include "get_next_line.h"

typedef struct s_data
{
	char	*infile;
	char	*outfile;
	int		ac;
	char	**av;
	int		infd;
	int		outfd;
	char	**envp;
	int		hd;
}	t_data;

void	get_fd(t_data *data);
char	**split_arg(char *av);
void	free_split(char **arr);
int		excute_cmd(t_data *data);
void	check_access(t_data *data);
void	close_parent_fd(t_data *data);
#endif
