# so_long

## English
A small 2D game made with the MiniLibX graphics library: the player collects all the items on the map, then reaches the exit. The map is read from a `.ber` file and checked (closed walls, valid path).

**Skills:** C, 2D graphics, event handling (keyboard, window), map parsing, path-finding (flood fill).

## Français
Un petit jeu 2D réalisé avec la bibliothèque graphique MiniLibX : le joueur ramasse tous les objets de la carte puis rejoint la sortie. La carte est lue depuis un fichier `.ber` et vérifiée (murs fermés, chemin valide).

**Compétences :** C, graphisme 2D, gestion d'événements (clavier, fenêtre), parsing de carte, recherche de chemin (flood fill).

```bash
make
./so_long maps/map.ber
```
