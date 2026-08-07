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
# include <unistd.h>

//RBT macros
# define SIZE_BITS_ONLY	0xFFFFFFFFFFFFFFF0

# define TURN_BIT_TO_RED	0xFFFFFFFFFFFFFFFE
# define TURN_BIT_TO_BLACK	0x1

//Memory Zones macros
# define N_SMALL_PAGES		101
# define N_TINY_PAGES		13

/*
	É uma má ideia usar bit-fields em uma union com um tipo maior, porque a linguagem C não define
	como os bits são distribuídos dentro da unidade de armazenamento.
	A ordem dos campos, qual deles ocupa o bit menos significativo (LSB)
	ou o mais significativo (MSB), e até a existência de bits de padding
	são definidos pela implementação (compilador + ABI).

	Por exemplo, nesta estrutura:
	union
	{
		size_t	size;
		struct
		{
			unsigned char prev_is_free : 1;
			unsigned char next_is_free : 1;
			unsigned char curr_is_free : 1;
			unsigned char other : 1;
		} status;
	}

	Embora o tipo base seja unsigned char (8 bits), o compilador pode
	escolher em que posição desses 8 bits cada campo será colocado.
	O programador não pode assumir que prev_is_free corresponde ao bit 0,
	next_is_free ao bit 1, etc.

	Para um allocator, normalmente é preferível usar máscaras de bits
	(bit masks) sobre um inteiro ou um uint8_t, pois assim a posição de
	cada bit é definida explicitamente pelo programador e o layout torna-se
	previsível e portátil.

	- Explicação corrigida por botilson
*/

/*
size_t tem 64 bits, sendo que a memória precisa estar alinhada, alinho à 16 bytes, nesse caso, todas as vars tenhem de começar, em endereços
multiplos de 16, assim evitando a possiblidade de duas leituras de cache line pela CPU.

Recentemente percebi através do Edson finda que multiplos de 16 tenhem os primeiros 4 bits sempre zerados, e que ele usou esses bits como
flags, oque é uma ótima ideia, e pretendo integrar também no meu projecto.

Pretendo ter duas estruturas uma a representar um bloco ocupado e uma a representar um bloco livre.

No bloco ocupado até agora só tenho o size_t que é o size, e não sei oque fazer com as flags... Por enquanto
Múcua!!!!!!!!!!!!!!!!!!!!! Obrigado Senhor, kkk, decidi adicionar algo novo, em vez de apenas, size_t pretendo adicionar um ponteiro
para a estrutura do metadata alocado anterior, para assim facilitar a liberação, e a mesclagem de blocos livres, podendo ir para a
frente com o size_t, e para trás com o ponteiro, mas ainda me falta organizar bem as ideias

Nos blocos livres, Tenho uma árvore RBT, que vai servir para ordenar os blocos livres, facilitando a busca, e remoção, por O(log n)
E sendo que o minimo possivel de tamanho para um bloco alocado serão 32 bytes, primeiro porcausa do size_t + padding que vai equivaler
à 16 bytes, logo a seguir será o inicio endereço a ser retornado, um valor multiplo de 16, e sendo que o próximo vai ter de começar no minimo
no byte 32, atribuo o valor 16 ao size, ou seja, 16 do metadata + padding, + 16 do size mínimo de um bloco == 32 bytes, exatamente
o tamanho de um free_chunk kkkk, brilhante! THANKS LORD!!! (Mas como disse Salomão, nada debaixo do sol, é novo, então muito provavelmente
alguém já pensou nisso kkk)
*/

typedef struct s_free_mdata
{
	size_t			data;
	struct s_free_mdata	*parent;
	struct s_free_mdata	*right;
	struct s_free_mdata	*left;
}	t_free_mdata;

typedef struct s_allocated_mdata
{
	size_t 				size;
	//struct s_allocated_mdata	*next_chunk;
	struct s_allocated_mdata	*prev_chunk;
}	t_allocated_mdata;


typedef struct s_malloc
{
	long const	VMEM_PAGE_SIZE;
	struct
	{
		struct
		{
			unsigned char	*addr;
			t_free_mdata	*free_chunks;
		}	tiny;	
		struct
		{
			unsigned char	*addr;
			t_free_mdata	*free_chunks;
		}	small;
	}	zones;
}	t_malloc;

void	free( void *ptr );

void	*malloc( size_t size );

void	*realloc( void *ptr, size_t size );

void	show_alloc_mem( void );

#endif
