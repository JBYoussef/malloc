/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_malloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbofengo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/31 18:37:50 by jbofengo          #+#    #+#             */
/*   Updated: 2026/08/05 14:11:18 by jbofengo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "ft_malloc.h"

t_malloc	allocator = (t_malloc){ sysconf(_SC_PAGESIZE), {0} };

/*
	Para Tiny Zones, decidi usar 1/8 da VMEM_PAGE_SIZE como limite máximo, e sendo que tem que permitir no mínimo até 100 alocações
	o valor escolhido foi VMEM_PAGE_SIZE * 13, Contando com pelo menos 16 bytes de metadata cada, dá 100 alocações e mais alguma coisa.

	Para Small Zones, decide que o limite seria o próprio VMEM_PAGE_SIZE, para que assim eu apenas chame mmap, para algo que vá ocupar
	mais de uma VMEM_PAGE pq aos meus olhos, é melhor chamar mmap para quando for realmente mais de uma página.
*/

static int	create_malloc_zone( unsigned char *zone, size_t const size )
{
	t_free_mdata	*new_chunk;

	zone = (unsigned char *)mmap( NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0 );
	if (zone == MAP_FAILED) /*CURIOSITY: MAP_FAILED is equal to ((void *)-1) which is 64 bits 1, or max_size_t, unlike NULL that is returned by malloc, where all 64 bits are 0, kkkk*/
		return (0);
	new_chunk = (t_free_mdata *)zone;
	new_chunk->size = size - 16; //16 pq o tamanho da meta_data de alocação é 16 bytes
	return (1):
}

void	*malloc( size_t size )
{
	t_mem_zone	*zone;

	if (allocator.VMEM_PAGE_SIZE < 0)
		return (NULL);

	if (size <= (allocator.VMEM_PAGE_SIZE / 8)) //512 caso VMEM_PAGE_SIZE == 4096
	{
		if (!allocator.zones.tiny && !create_malloc_zone( &allocator.zones.tiny, allocator.VMEM_PAGE_SIZE * N_TINY_PAGES ))
			return (NULL);
	}
	else if (size <= allocator.VMEM_PAGE_SIZE)
	{
		if (!allocator.zones.small && !create_malloc_zone( &allocator.zones.small, allocator.VMEM_PAGE_SIZE * N_SMALL_PAGES ))
			return (NULL);
	}
	else
	{
		
	}
}
