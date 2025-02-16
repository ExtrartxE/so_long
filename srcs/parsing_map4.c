#include "so_long.h"

int get_tab_size(char **map)
{
    int size = 0;

    while (map[size])
    {
        size++;
    }
    return size;
}

char	**ft_dup_tab(char **tab, int size)
{
	char	**new_tab;
	int		i;

	if (!tab || size <= 0)
		return (NULL);
	i = -1;
	new_tab = malloc(sizeof(char *) * (size + 1));
	if (!new_tab)
		return (NULL);
	while (++i < size)
	{
		new_tab[i] = ft_strdup(tab[i]);
		if (!new_tab[i])
		{
			while (--i >= 0)
				free(new_tab[i]);
			free(new_tab);
			ft_error(NULL, "Error\nMemory allocation failed\n");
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
	int		i;
	int		j;
	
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

int	is_possible(t_recup *recup)
{
	if (!recup->map_copy)
		ft_error(recup, "Error\nMemory allocation failed\n");
	back_track(recup->map_copy, recup->coord_charact.y, recup->coord_charact.x);
	if (!check_map(recup->map_copy))
	{
		ft_free(recup);
		ft_error(recup, "Error\nMap has unreachable elements\n");
	}
	ft_free(recup);
	return (1);
}
