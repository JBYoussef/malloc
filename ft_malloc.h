/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_malloc.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbofengo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/31 16:41:45 by jbofengo          #+#    #+#             */
/*   Updated: 2026/07/31 16:42:43 by jbofengo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_MALLOC_H
# define FT_MALLOC_H

# include <stdlib.h>

typedef union	u_mdata
{
	size_t		size;
	unsigned char	data;
	struct
	{
		unsigned int	prev_in_use : 1;
		unsigned int	curr_in_use : 1;
		unsigned int	x : 1;
		unsigned int	y : 1;
	}	flags;
}	t_mmeta_data;

void	free( void *ptr );

void	*malloc( size_t size );

void	*realloc( void *ptr, size_t size );

void	show_alloc_mem( void );

#endif
