/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_map4.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/11 17:21:31 by paboute           #+#    #+#             */
/*   Updated: 2025/02/11 17:38:50 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

// Vérifie si une case est valide et accessible
int is_valid(t_recup *recup, int x, int y, int **visited)
{
	if (x < 0 || y < 0 || x >= recup->nblines || y >= recup->line_len)  // Vérifie les limites
		return (0);
	if ((recup->map[x][y] == '1' && visited[x][y]))  // Vérifie si c'est pas un mur et pas déjà visité
		return (1);
	return (0);
}

// Vérifie si la position de départ du personnage est valide (non bloquée par des murs)
int is_start_valid(t_recup *recup)
{
	// Vérifie si la position de départ est valide (pas un mur)
	if (recup->map[recup->coord_charact.x][recup->coord_charact.y] == '1')
		return (0);  // Le personnage est entouré de murs, ou commence dans un mur
	return (1);  // Le départ est valide
}

void init_movements(int *dx, int *dy)
{
	dx[0] = -1;  // Haut
	dx[1] = 1;   // Bas
	dx[2] = 0;   // Gauche
	dx[3] = 0;   // Droite
	dy[0] = 0;   // Haut
	dy[1] = 0;   // Bas
	dy[2] = -1;  // Gauche
	dy[3] = 1;   // Droite
}

void enqueue(t_coord *queue, int *rear, int x, int y)
{
	queue[*rear].x = x;
	queue[*rear].y = y;
	(*rear)++;
}

void process_neighbors(t_recup *recup, t_coord *queue, int *rear, t_coord current, int **visited, int *dx, int *dy)
{
	int i;
	int new_x;
	int new_y;
	i = 0;
	while (i < 4)
	{
		new_x = current.x + dx[i];
		new_y = current.y + dy[i];
		if (is_valid(recup, new_x, new_y, visited))  // Vérifie si le voisin est valide
		{
			visited[new_x][new_y] = 1;  // Marque comme visité
			enqueue(queue, rear, new_x, new_y);  // Ajoute à la queue pour exploration
		}
		i++;
	}
}

void bfs(t_recup *recup, int **visited)
{
    t_coord queue[recup->nblines * recup->line_len];  // Taille de la queue en fonction de la map
    int front;
    int rear;
    int dx[4];
    int dy[4];
    t_coord current;

    init_movements(dx, dy);
    front = 0;
    rear = 0;
    enqueue(queue, &rear, recup->coord_charact.x, recup->coord_charact.y);  // Démarre BFS depuis la position du personnage
    visited[recup->coord_charact.x][recup->coord_charact.y] = 1;  // Marque comme visité
    while (front < rear)
    {
        current = queue[front++];
        process_neighbors(recup, queue, &rear, current, visited, dx, dy);  // Explore les voisins
    }

    // Vérifie si la première sortie est atteignable
    if (!visited[recup->coord_exit[0].x][recup->coord_exit[0].y])
    {
        printf("Erreur: la sortie (%d, %d) n'est pas atteignable !\n", recup->coord_exit[0].x, recup->coord_exit[0].y);
        return;
    }

    // Vérifie si la deuxième sortie est atteignable (si elle existe)
    if (recup->nbr_exit > 1 && !visited[recup->coord_exit[1].x][recup->coord_exit[1].y])
    {
        printf("Erreur: la sortie (%d, %d) n'est pas atteignable !\n", recup->coord_exit[1].x, recup->coord_exit[1].y);
        return;
    }

    // Vérifie si la troisième sortie est atteignable (si elle existe)
    if (recup->nbr_exit > 2 && !visited[recup->coord_exit[2].x][recup->coord_exit[2].y])
    {
        printf("Erreur: la sortie (%d, %d) n'est pas atteignable !\n", recup->coord_exit[2].x, recup->coord_exit[2].y);
        return;
    }
}


// Vérifie si tous les collectibles et la sortie sont accessibles
int check_collectibles_exit(t_recup *recup, int **visited)
{
	int i;
	int j;

	// Vérifier les collectibles
	i = 0;
	while (i < recup->nblines)
	{
		j = 0;
		while (j < recup->line_len)
		{
			if (recup->map[i][j] == 'C' && !visited[i][j])  // Vérifie si un collectible est inaccessibile
				return (0);
			j++;
		}
		i++;
	}

	// Vérifier la sortie
	i = 0;
	while (i < recup->nbr_exit)
	{
		if (!visited[recup->coord_exit[i].x][recup->coord_exit[i].y])  // Vérifie si la sortie est inaccessible
			return (0);
		i++;
	}

	return (1);
}

// Alloue et initialise la matrice visited
int **init_visited(t_recup *recup)
{
	int **visited;
	int i;
	int j;

	visited = malloc(sizeof(int *) * recup->nblines);
	if (!visited)
		return (NULL);
	i = 0;
	while (i < recup->nblines)
	{
		visited[i] = malloc(sizeof(int) * recup->line_len);
		if (!visited[i])
		{
			while (i >= 0)
				free(visited[i--]);
			free(visited);
			return (NULL);
		}
		j = 0;
		while (j < recup->line_len)
			visited[i][j++] = 0;  // Initialise toute la matrice à 0
		i++;
	}
	return (visited);
}

// Libère la matrice visited
void free_visited(int **visited, t_recup *recup)
{
	int i;

	i = 0;
	while (i < recup->nblines)
		free(visited[i++]);
	free(visited);
}

// Vérifie si un chemin valide existe
int is_path_valid(t_recup *recup)
{
	int **visited;
	int valid;

	if (!is_start_valid(recup))  // Vérifie si la position de départ est valide
	{
		ft_error(recup, "Error\nStarting position is surrounded by walls or invalid\n");
		return (0);  // Si la position de départ est invalide, retourne une erreur
	}

	visited = init_visited(recup);  // Initialisation de la matrice visited
	if (!visited)
		return (0);
	bfs(recup, visited);  // Lancement du BFS
	valid = check_collectibles_exit(recup, visited);  // Vérifie la validité du chemin
	free_visited(visited, recup);  // Libération de la mémoire allouée
	return (valid);
}

// Vérifie et affiche une erreur si le chemin est invalide
void check_valid_path(t_recup *recup)
{
	if (!is_path_valid(recup))
		ft_error(recup, "Error\nInvalid path: collectibles or exit are unreachable\n");
}
