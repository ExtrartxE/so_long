/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_map4.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/10 12:32:31 by paboute           #+#    #+#             */
/*   Updated: 2025/02/11 16:39:17 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	ft_check_coll_surround(t_recup *recup, int i, int j)
{
    // Vérifie les cases autour du collectible, en tenant compte des bords de la carte
    int wall_count = 0;

    // Vérifier la case au-dessus
    if (i > 0 && recup->map[i-1][j] == '1')
        wall_count++;

    // Vérifier la case en dessous
    if (i < recup->nblines - 1 && recup->map[i+1][j] == '1')
        wall_count++;

    // Vérifier la case à gauche
    if (j > 0 && recup->map[i][j-1] == '1')
        wall_count++;

    // Vérifier la case à droite
    if (j < recup->line_len - 1 && recup->map[i][j+1] == '1')
        wall_count++;

    // Si le collectible est entouré par des murs sur tous les côtés accessibles
    if (wall_count == 4)
        return (1); // Le collectible est entouré par des murs

    return (0); // Le collectible n'est pas entouré par des murs
}

int	ft_check_coll(t_recup *recup)
{
    int	i;
    int	j;

    i = 0;
    while (i < recup->nblines)
    {
        j = 0;
        while (j < recup->line_len)
        {
            if (recup->map[i][j] == 'C') // 'C' représente un collectible
            {
                if (ft_check_coll_surround(recup, i, j) == 1)
                    return (1); // Un collectible est entouré par des murs
            }
            j++;
        }
        i++;
    }
    return (0); // Aucun collectible n'est entouré par des murs
}
