/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/09 17:49:53 by paboute           #+#    #+#             */
/*   Updated: 2025/01/09 18:07:05 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	ft_parsing_map(t_recup *recup, char *fichier)
{
	int		fd;
	char	*line;

	fd = open(fichier, O_RDONLY);
	if (fd == -1)
		ft_error(recup, "Error\nInvalid file\n");
	line = get_next_line(fd);
	while (line != NULL)
	{
		ft_copy_map(recup, line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	ft_mlx(recup);
}

int	ft_fd(t_recup *recup, char *fichier)
{
	int	fd;

	fd = open(fichier, O_DIRECTORY);
	if (fd != -1)
	{
		close(fd);
		ft_error(recup, "Error\nFile is a directory\n");
	}
	fd = open(fichier, O_RDONLY);
	if (fd == -1)
		ft_error(recup, "Error\nInvalid file\n");
	return (fd);
}

void	parsing(t_recup *recup, char *fichier)
{
	int		fd;
	char	*line;

	fd = ft_fd(recup, fichier);
	line = get_next_line(fd);
	while (line != NULL)
	{
		ft_map(recup, line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	ft_parsing_errors(recup);
	if (recup->sizeline == 0 || recup->nblines == 0)
		ft_error(recup, "Error.\nNo Map.\n");
}

void	check_av(t_recup *recup, char *str)
{
	int	i;

	i = 0;
	while (str[i] != '\0')
		i++;
	while (str[i] != '.')
	{
		i--;
		if (i == 0)
			ft_error(recup, "Error\nBad file name\n");
	}
	if (str[i + 1] == 'b' && str[i + 2] == 'e' && str[i + 3] == 'r' && str[i + 4] == '\0')
		parsing(recup, str);
	else
		ft_error(recup, "Error\nBad file name\n");
}

int	main(int ac, char **av)
{
	t_recup	recup;

	ft_initialisation(&recup);
	if (ac != 2)
		ft_error(&recup, "Error\nBad numbers of args\n");
	else
		check_av(&recup, av[1]);
	return (0);
}
