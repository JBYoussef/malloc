/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mem_structs.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbofengo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/13 08:43:09 by jbofengo          #+#    #+#             */
/*   Updated: 2026/08/13 08:43:30 by jbofengo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MEM_STRUCTS_H
# define MEM_STRUCTS_H

//RBT MACROS

# define CHUNK_IN_USE		0b10

# define TURN_BIT_TO_RED	0
# define TURN_BIT_TO_BLACK	1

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
		uint64_t	size;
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

	- Explicação corrigida por "botilson"
*/

/*
uint64_t tem 64 bits, sendo que a memória precisa estar alinhada, alinho à 16 bytes, nesse caso, todas as vars tenhem de começar, em endereços
multiplos de 16, assim evitando a possiblidade de duas leituras de cache line pela CPU.

Recentemente percebi através do meu colega Edson finda que multiplos de 16 tenhem os primeiros 4 bits sempre zerados, e que ele usou esses bits como
flags, o que é uma ótima ideia, e pretendo integrar também no meu projecto.

Pretendo ter duas estruturas para representar memória destinada à uso, uma a representar um bloco ocupado e uma a representar um bloco livre.

# BLOCOS OCUPADOS:

	No bloco ocupado até agora só tenho o uint64_t que é o size, e não sei oque fazer com as flags... Por enquanto

	Code:
		struct s_allocated_mdata
		{
			uint64_t	data;
		};

	Múcua!!!!!!!!!!!!!!!!!!!!! Obrigado Senhor, kkk, decidi adicionar algo novo, em vez de apenas, uint64_t pretendo adicionar um ponteiro
	para a estrutura do metadata alocado anterior, para assim facilitar a liberação, e a mesclagem de blocos livres, podendo ir para a
	frente com o uint64_t, e para trás com o ponteiro, mas ainda me falta organizar bem as ideias.

	Code:
		struct s_allocated_mdata
		{
			uint64_t			data;
			struct s_allocated_mdata	*prev;
		};

	A ideia anterior não funcionaria muito bem, por uma razão, uma vez que os blocos livres são aramzenados em uma RBT, e ordenados por size
	ter apenas o endereço para o objecto livre ou ocupado que está depois do bloco alocado actual que quero liberar(consigo isto através do size do chunk)
	mas não o do anterior, não me permitira fazer a mesclagem corretamente, pois ficaria sem poder mesclar com o possível bloco livre atrás de mim
	o problema principal ao liberar é ser o mais rápido possível, e encontrar os bloco anterior e posterior livres! Não alocados, mas livres, para possiblitar a mesclagem de blocos livres em um só
	evitando que a mesma memoria livre consecutiva esteja desnecessariamente fragmentada em vários nós, o que aumentaria a complexidade desnecessariamente, Se bem que o pior cenário já é apenas O(log n) kkkkkkkk!!!
	É apartir deste raciocínio que pela inspiração divina, e pela Graça De Deus que eu tive uma ideia Brilhante! Armazenar também o endereço do anterior, para alem do size, com as flags, mas armazená-lo
	em um inteiro sem sinal de 64 bits, desse jeito tenho o endereço e padding automaticamente, tendo certeza que em qualquer arquitetura começarão em endereços multiplos de 16.
	
	Mudei de ideia, vou usar ponteiro para a propria estrutura em vez de uint64_t, assim fica mais "fácil", não tenho de fazer  casting e etc.

	Code:
		struct s_allocated_mdata
		{
			uint64_t	data  : 60;
			uint8_t		flags : 4;
			uint64_t	prev;
		};


# BLOCOS LIVRES:

	Nos blocos livres, Tenho uma árvore RBT, que vai servir para ordenar os blocos livres, facilitando a busca, e remoção, por O(log n)
	E sendo que o minimo possivel de tamanho para um bloco alocado serão 32 bytes, primeiro porcausa do uint64_t + padding que vai equivaler
	à 16 bytes, logo a seguir será o inicio endereço a ser retornado, um valor multiplo de 16, e sendo que o próximo vai ter de começar no minimo
	no byte 32, atribuo o valor 16 ao size, ou seja, 16 do metadata, + 16 do size mínimo de um bloco = 32 bytes, exatamente
	o tamanho de um free_chunk kkkk, brilhante! THANKS LORD!!! (Mas como disse Salomão, nada debaixo do sol, é novo, então muito provavelmente
	alguém já pensou nisso kkk)

	Para os filhos do nó vou usar um array de 2 posições, para mim é melhor assim.
*/

typedef struct s_chunk_data
{
	uint8_t		flags : 4;
	uint64_t	size  : 60;
}	t_chunk_data;

typedef struct s_allocated_mdata
{
	t_chunk_data			data;
	struct s_allocated_mdata	*prev_chunk;
}	t_allocated_mdata;

typedef struct s_free_mdata
{
	t_chunk_data		data;
	struct s_free_mdata	*parent;
	struct s_free_mdata	*right;
	struct s_free_mdata	*left;
}	t_free_mdata;

typedef struct s_malloc
{
	long const	VMEM_PAGE_SIZE;
	struct
	{
		struct s_mem_zone
		{
			uint8_t		*addr;
			t_free_mdata	*free_chunks;
		};

		struct s_mem_zone	tiny;	
		struct s_mem_zone	small;
	}	zones;
}	t_malloc;

#endif
