#include "so_long.h"

// Fonction récursive pour explorer la carte
static void explore_map(t_recup *recup, int x, int y, int visited[recup->nblines][recup->sizeline])
{
    // Si la case est hors limites ou déjà visitée, on retourne
    if (x < 0 || y < 0 || x >= recup->nblines || y >= recup->sizeline || visited[x][y] || recup->map[x][y] == '1')
        return;

    // Marquer la case comme visitée
    visited[x][y] = 1;

    // Explorer les cases adjacentes (haut, bas, gauche, droite)
    explore_map(recup, x - 1, y, visited); // Haut
    explore_map(recup, x + 1, y, visited); // Bas
    explore_map(recup, x, y - 1, visited); // Gauche
    explore_map(recup, x, y + 1, visited); // Droite
}

// Fonction principale pour vérifier l'accessibilité
int is_possible(t_recup *recup)
{
    int visited[recup->nblines][recup->sizeline];
    int i, j;

    // Initialiser la matrice des cases visitées
    for (i = 0; i < recup->nblines; i++)
    {
        for (j = 0; j < recup->sizeline; j++)
        {
            visited[i][j] = 0;
        }
    }

    // Explorer la carte à partir de la position de départ
    explore_map(recup, recup->coord_charact.x, recup->coord_charact.y, visited);

    // Vérifier si tous les collectibles sont accessibles
    for (i = 0; i < recup->nbr_coll; i++)
    {
        int x = recup->coord_coll[i].x;
        int y = recup->coord_coll[i].y;
        if (!visited[x][y])
            return 0; // Un collectible n'est pas accessible
    }

    // Vérifier si la sortie est accessible
    for (i = 0; i < recup->nbr_exit; i++)
    {
        int x = recup->coord_exit[i].x;
        int y = recup->coord_exit[i].y;
        if (!visited[x][y])
            return 0; // La sortie n'est pas accessible
    }

    return 1; // Tout est accessible
}
