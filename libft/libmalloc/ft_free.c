/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_free.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abonnard <abonnard@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/04 16:55:36 by abonnard          #+#    #+#             */
/*   Updated: 2026/04/13 11:10:45 by abonnard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_malloc.h"

static void	ft_free_blocks(t_garbage **blocks)
{
	t_garbage	*block;
	t_garbage	*next;

	block = *blocks;
	while (block)
	{
		next = block->next;
		free(block->data);
		free(block);
		block = next;
	}
	*blocks = NULL;
}

void	ft_free_all(void)
{
	t_garbage_table	*table;

	table = get_garbage_table();
	ft_free_blocks(&table->blocks);
	table->current_block = NULL;
	table->offset = 0;
	ft_free_blocks(&table->large_blocks);
}
