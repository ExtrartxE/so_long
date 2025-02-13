#include "so_long.h"

char	**ft_dup_tab(char **tab, int size)
{
	char	**new_tab;
	int		i;

	i = -1;
	new_tab = malloc(sizeof(char *) * (size + 1));
	if (!new_tab)
		return (NULL);
	while (++i < size)
	{
		new_tab[i] = ft_strdup(tab[i]);
		if (!new_tab[i])
		{
			while (i >= 0)
				free(new_tab[i--]);
			free(new_tab);
			return (NULL);
		}
	}
	new_tab[i] = NULL;
	return (new_tab);
}

void	back_track(char **map, int y, int x)
{
	map[y][x] = '2';
	if (map[y + 1][x] != '1' && map[y + 1][x] != '2')
		back_track(map, y + 1, x);
	if (map[y - 1][x] != '1' && map[y - 1][x] != '2')
		back_track(map, y - 1, x);
	if (map[y][x + 1] != '1' && map[y][x + 1] != '2')
		back_track(map, y, x + 1);
	if (map[y][x - 1] != '1' && map[y][x - 1] != '2')
		back_track(map, y, x - 1);
}

int	check_map(char **map)
{
	int	i;
	int	j;

	i = -1;
	while (map[++i])
	{
		j = -1;
		while (map[i][++j])
		{
			if (map[i][j] == 'E' || map[i][j] == 'C')
				return (0);
		}
	}
	return (1);
}

void	check_map_validity(t_recup *recup)
{
	char	**map_copy;
	int		i;

	map_copy = ft_dup_tab(recup->map, recup->nblines);
	if (!map_copy)
		ft_error(recup, "Error\nFailed to copy map\n");
	back_track(map_copy, recup->coord_charact.x, recup->coord_charact.y);
	if (!check_map(map_copy))
	{
		i = 0;
		while (i < recup->nblines)
		{
			free(map_copy[i]);
			i++;
		}
		free(map_copy);
		ft_error(recup, "Error\nCollectibles or exit are unreachable\n");
	}
	i = 0;
	while (i < recup->nblines)
	{
		free(map_copy[i]);
		i++;
	}
	free(map_copy);
}
