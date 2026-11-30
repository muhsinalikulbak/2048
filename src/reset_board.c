/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reset_board.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muhsin <muhsin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 01:51:34 by muhsin            #+#    #+#             */
/*   Updated: 2026/11/24 19:12:47 by muhsin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "reset_board.h"
#include "draw.h"

/*
** EN: Clears every cell of the board.
** TR: Tahtadaki her hucreyi sifirlar.
*/
static void	reset_game_board(int board[4][4])
{
	for (int i = 0; i < BOARD_SIZE; i++)
	{
		for (int j = 0; j < BOARD_SIZE; j++)
		{
			board[i][j] = 0;
		}
	}
}

/*
** EN: Resets the game state, spawns two tiles, and redraws the screen.
** TR: Oyun durumunu sifirlar, iki tas olusturur ve ekrani yeniden cizer.
*/
void	reset_board(t_data *d)
{
	erase();
	bkgd(' ' | COLOR_PAIR(PAIR_EMPTY));
	reset_game_board(d->board);
	draw_static_map(d->start_y, d->start_x);
	
	d->score = 0;
	d->won = false;
	spawn_tile(d);
	spawn_tile(d);
	draw_left_menu();
	draw_2048_fire(d);
	draw_score(d);
	draw_board(d->board, d->start_y, d->start_x);

	refresh();
}
