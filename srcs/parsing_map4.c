/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_map4.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/13 19:07:45 by paboute           #+#    #+#             */
/*   Updated: 2025/02/13 19:44:59 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

char	**copy_map(char **map, int nblines, int line_len)
{
	char	**copy;
	int		i;
	int		j;

	copy = malloc(sizeof(char *) * nblines);
	if (!copy)
		return (NULL);
	i = 0;
	while (i < nblines)
	{
		copy[i] = malloc(sizeof(char) * (line_len + 1));
		if (!copy[i])
		{
			while (i >= 0)
				free(copy[i--]);
			free(copy);
			return (NULL);
		}
		j = 0;
		while (j < line_len)
		{
			copy[i][j] = map[i][j];
			j++;
		}
		copy[i][j] = '\0';
		i++;
	}
	return (copy);
}

void	free_copy(char **copy, int nblines)
{
	int	i;

	i = 0;
	while (i < nblines)
	{
		free(copy[i]);
		i++;
	}
	free(copy);
}

void	back_track(char **map, int y, int x, int nblines, int line_len)
{
    if (y < 0 || x < 0 || y >= nblines || x >= line_len)
        return; // Éviter les accès hors limites

    map[y][x] = '2';
    if (y + 1 < nblines && map[y + 1][x] != '1' && map[y + 1][x] != '2')
        back_track(map, y + 1, x, nblines, line_len);
    if (y - 1 >= 0 && map[y - 1][x] != '1' && map[y - 1][x] != '2')
        back_track(map, y - 1, x, nblines, line_len);
    if (x + 1 < line_len && map[y][x + 1] != '1' && map[y][x + 1] != '2')
        back_track(map, y, x + 1, nblines, line_len);
    if (x - 1 >= 0 && map[y][x - 1] != '1' && map[y][x - 1] != '2')
        back_track(map, y, x - 1, nblines, line_len);
}

int	check_collectibles(char **map, int nblines, int line_len)
{
	int	i;
	int	j;

	i = 0;
	while (i < nblines)
	{
		j = 0;
		while (j < line_len)
		{
			if (map[i][j] == 'C')
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}

int	check_exit(char **map, int exit_x, int exit_y)
{
	if (map[exit_x][exit_y] != '2')
		return (0);
	return (1);
}

void	check_map_validity(t_recup *recup)
{
	char	**map_copy;

	map_copy = copy_map(recup->map, recup->nblines, recup->line_len);
	if (!map_copy)
		ft_error(recup, "Error\nFailed to copy map\n");
    back_track(map_copy, recup->coord_charact.x, recup->coord_charact.y, recup->nblines, recup->line_len);
    if (!check_collectibles(map_copy, recup->nblines, recup->line_len))
	{
		free_copy(map_copy, recup->nblines);
		ft_error(recup, "Error\nCollectibles are unreachable\n");
	}
	if (!check_exit(map_copy, recup->coord_exit[0].x, recup->coord_exit[0].y))
	{
		free_copy(map_copy, recup->nblines);
		ft_error(recup, "Error\nExit is unreachable\n");
	}
	free_copy(map_copy, recup->nblines);
}
