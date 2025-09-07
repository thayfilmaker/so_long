/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sousa <sousa@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 08:19:41 by sousa             #+#    #+#             */
/*   Updated: 2025/09/07 06:02:19 by sousa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	move_player(t_game *g, char dir)
{
	int	dx;
	int	dy;
	int	nx;
	int	ny;

	get_delta(dir, &dx, &dy);
	nx = g->player->x + dx;
	ny = g->player->y + dy;
	if (is_blocked(g, nx, ny))
		return ;
	if (!handle_tile(g, nx, ny))
		return ;
	g->player->x = nx;
	g->player->y = ny;
	g->moves++;
	print_moves(g);
	update_player_pos(g, nx - dx, ny - dy);
}

int	handle_keypress(int keycode, t_game *game)
{
	if (keycode == 13)
		move_player(game, 'W');
	else if (keycode == 1)
		move_player(game, 'S');
	else if (keycode == 0)
		move_player(game, 'A');
	else if (keycode == 2)
		move_player(game, 'D');
	else if (keycode == 53)
		exit_game(game);
	return (0);
}

void	game_loop(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		ft_error("Falha ao iniciar mlx");
	game->win = mlx_new_window(game->mlx,
			TILE_SIZE * game->cols,
			TILE_SIZE * game->lines,
			"So Long");
	if (!game->win)
		ft_error("Falha ao criar janela");
	load_images(game);
	redraw_map(game);
	mlx_key_hook(game->win, handle_keypress, game);
	mlx_loop(game->mlx);
}

void	update_player_pos(t_game *g, int old_x, int old_y)
{
	mlx_put_image_to_window(g->mlx, g->win,
		g->img_empty, old_x * TILE_SIZE, old_y * TILE_SIZE);
	mlx_put_image_to_window(g->mlx, g->win,
		g->img_player, g->player->x * TILE_SIZE, g->player->y * TILE_SIZE);
}

void	get_delta(char dir, int *dx, int *dy)
{
	*dx = 0;
	*dy = 0;
	if (dir == 'W')
		*dy = -1;
	else if (dir == 'S')
		*dy = 1;
	else if (dir == 'A')
		*dx = -1;
	else if (dir == 'D')
		*dx = 1;
}
