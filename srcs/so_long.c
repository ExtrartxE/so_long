/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/09/21 12:13:31 by user42            #+#    #+#             */
/*   Updated: 2025/01/09 16:44:19 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	ft_parsing_map(t_recup *recup, char *fichier)
{
	int		fd;
	char	*str;

	fd = open(fichier, O_RDONLY);
	if (fd == -1)
		ft_error(recup, "Error\nInvalid file\n");
	str = get_next_line(fd);
	while (str)
	{
		if (str[0] != '\0' && str[0] != '\n')
		{
			ft_copy_map(recup, str);
			printf("Ligne ajoutée à la map: %s\n", str);
		}
		free(str);
		str = get_next_line(fd);
	}
	if (!recup->map)
	{
		ft_error(recup, "Error\nProblem with GNL or empty map\n");
		close(fd);
		return;
	}
	close(fd);
	ft_mlx(recup);
}

int	ft_fd(t_recup *recup, char *fichier)
{
	int	fd;

	fd = open(fichier, O_DIRECTORY);
	if (fd != -1)
		ft_error(recup, "Error\nFile is a directory\n");
	fd = open(fichier, O_RDONLY);
	if (fd == -1)
		ft_error(recup, "Error\nInvalid file\n");
	return (fd);
}

void	parsing(t_recup *recup, char *fichier)
{
	int		fd;
	char	*str;

	fd = ft_fd(recup, fichier);
	if (fd == -1)
		return;
	str = get_next_line(fd);
	while (str)
	{
		if (str[0] != '\0' && str[0] != '\n')
		{
			ft_map(recup, str);
			printf("Ligne traitée: %s\n", str);
		}
		free(str);
		str = get_next_line(fd);
	}
	if (!recup->map)
	{
		ft_error(recup, "Error\nProblem with GNL or empty map\n");
		close(fd);
		return;
	}
	close(fd);
	ft_parsing_errors(recup);
	if (recup->sizeline == 0 || recup->nblines == 0)
		ft_error(recup, "Error\nNo Map\n");
	ft_parsing_map(recup, fichier);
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
	if (str[i + 1] == 'b' && str[i + 2] == 'e'\
	&& str[i + 3] == 'r' && str[i + 4] == '\0')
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
