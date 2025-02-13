#include "so_long.h"
#include <stdio.h> // Pour printf

// Fonction récursive pour explorer la carte
void back_track(char **map, int y, int x)
{
    // Marquer la case actuelle comme visitée
    map[y][x] = '2';

    // Explorer les cases adjacentes (haut, bas, gauche, droite)
    if (map[y + 1][x] != '1' && map[y + 1][x] != '2')
        back_track(map, y + 1, x);
    if (map[y - 1][x] != '1' && map[y - 1][x] != '2')
        back_track(map, y - 1, x);
    if (map[y][x + 1] != '1' && map[y][x + 1] != '2')
        back_track(map, y, x + 1);
    if (map[y][x - 1] != '1' && map[y][x - 1] != '2')
        back_track(map, y, x - 1);
}

// Fonction pour vérifier si tous les collectibles sont accessibles
int check_collectibles(char **map, int nblines, int line_len)
{
    int i;
    int j;

    i = 0;
    while (i < nblines)
    {
        j = 0;
        while (j < line_len)
        {
            if (map[i][j] == 'C')
                return (0); // Un collectible n'est pas accessible
            j++;
        }
        i++;
    }
    return (1); // Tous les collectibles sont accessibles
}

// Fonction pour vérifier si la sortie est accessible
int check_exit(char **map, int exit_x, int exit_y)
{
    if (map[exit_x][exit_y] != '2')
        return (0); // La sortie n'est pas accessible
    return (1); // La sortie est accessible
}

// Fonction principale pour vérifier la validité de la carte
void check_map_validity(t_recup *recup)
{
    // Lancer le parcours récursif à partir de la position du personnage
    back_track(recup->map, recup->coord_charact.x, recup->coord_charact.y);

    // Afficher la carte modifiée pour vérifier le parcours
    printf("Carte après back_track :\n");
    int i = 0;
    while (i < recup->nblines)
    {
        printf("%s\n", recup->map[i]);
        i++;
    }

    // Vérifier les collectibles et la sortie
    if (!check_collectibles(recup->map, recup->nblines, recup->line_len))
        ft_error(recup, "Error\nCollectibles are unreachable\n");

    if (!check_exit(recup->map, recup->coord_exit[0].x, recup->coord_exit[0].y))
        ft_error(recup, "Error\nExit is unreachable\n");
}