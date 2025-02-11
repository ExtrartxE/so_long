#include "so_long.h"
#include <stdlib.h>
#include <stdio.h> // Pour printf

// Structure pour stocker les coordonnées d'une case
typedef struct s_point {
    int x;
    int y;
} t_point;

// Fonction pour vérifier si une case est valide et accessible
int is_valid(t_recup *recup, int x, int y)
{
    if (x < 0 || y < 0 || x >= recup->nblines || y >= recup->line_len)
        return (0);
    // Autoriser le passage sur les cases '0', 'C', et 'E'
    if (recup->map[x][y] == '0' || recup->map[x][y] == 'C' || recup->map[x][y] == 'E')
        return (1);
    return (0);
}

// Fonction BFS pour explorer la carte et marquer les cases accessibles
void bfs(t_recup *recup, int start_x, int start_y)
{
    t_point queue[recup->nblines * recup->line_len];
    int front;
    int rear;
    int dx[4];
    int dy[4];
    int i;

    front = 0;
    rear = 0;
    dx[0] = -1;
    dx[1] = 1;
    dx[2] = 0;
    dx[3] = 0;
    dy[0] = 0;
    dy[1] = 0;
    dy[2] = -1;
    dy[3] = 1;

    queue[rear].x = start_x;
    queue[rear].y = start_y;
    rear++;
    recup->map[start_x][start_y] = 'V'; // Marquer la case de départ comme visitée

    while (front < rear)
    {
        t_point current;
        current = queue[front];
        front++;
        i = 0;
        while (i < 4)
        {
            int new_x;
            int new_y;

            new_x = current.x + dx[i];
            new_y = current.y + dy[i];
            if (is_valid(recup, new_x, new_y))
            {
                recup->map[new_x][new_y] = 'V'; // Marquer la case comme visitée
                queue[rear].x = new_x;
                queue[rear].y = new_y;
                rear++;
            }
            i++;
        }
    }
}

// Fonction pour vérifier si tous les collectibles sont accessibles
int check_collectibles(t_recup *recup)
{
    int i;
    int j;

    i = 0;
    while (i < recup->nblines)
    {
        j = 0;
        while (j < recup->line_len)
        {
            if (recup->map[i][j] == 'C')
                return (0); // Un collectible n'est pas accessible
            j++;
        }
        i++;
    }
    return (1); // Tous les collectibles sont accessibles
}

// Fonction pour vérifier si la sortie est accessible
int check_exit(t_recup *recup)
{
    int i;

    i = 0;
    while (i < recup->nbr_exit)
    {
        int exit_x;
        int exit_y;

        exit_x = recup->coord_exit[i].x;
        exit_y = recup->coord_exit[i].y;
        if (recup->map[exit_x][exit_y] != 'V')
            return (0); // La sortie n'est pas accessible
        i++;
    }
    return (1); // La sortie est accessible
}

// Fonction principale pour vérifier la validité de la carte
void check_map_validity(t_recup *recup)
{
    // Lancer le BFS à partir de la position du personnage
    bfs(recup, recup->coord_charact.x, recup->coord_charact.y);

    // Afficher la carte modifiée pour vérifier le parcours
    printf("Carte après BFS :\n");
    int i = 0;
    while (i < recup->nblines)
    {
        printf("%s\n", recup->map[i]);
        i++;
    }

    // Vérifier les collectibles et la sortie
    if (!check_collectibles(recup))
        ft_error(recup, "Error\nCollectibles are unreachable\n");

    if (!check_exit(recup))
        ft_error(recup, "Error\nExit is unreachable\n");
}
