#include <stdio.h>
#include <unistd.h>

//BASE CHUNK:

size_t	size;

/*
size tem 64 bits, sendo que a memória precisa estar alinhada, alinho à 16 bytes, nesse caso, todas as vars tenhem de começar, em endereços
multiplos de 16, assim evitando a possiblidade de duas leituras de cache line pela CPU.

Recentemente percebi através do Edson finda que multiplos de 16 tenhem os primeiros 4 bits sempre zerados, e que ele usou esses bits como
flags, oque é uma ótima ideia, e pretendo integrar também no meu projecto.

Pretendo ter duas estruturas uma a representar um bloco ocupado e uma a representar um bloco livre.

No bloco ocupado até agora só tenho o size_t que é o size, e não sei oque fazer com as flags... Por enquanto.

Nos blocos livres, Tenho uma árvore RBT, que vai servir para ordenar os blocos livres, facilitando a busca, e remoção, por O(log n)
E sendo que o minimo possivel de tamanho para um bloco alocado serão 32 bytes, primeiro porcausa do size_t + padding que vai equivaler
à 16 bytes, logo a seguir será o inicio endereço a ser retornado, um valor multiplo de 16, e sendo que o próximo vai ter de começar no minimo
no byte 32, atribuo o valor 16 ao size, ou seja, 16 do metadata + padding, + 16 do size mínimo de um bloco == 32 bytes, exatamente
o tamanho de um free_chunk kkkk, brilhante! THANKS LORD!!! (Mas como disse Salomão, nada debaixo do sol, é novo, então muito provavelmente
alguém já pensou nisso kkk)
*/

enum	e_free_chunk
{
	RED   = 0b0000, 
	BLACK = 0b0001,	
};

struct s_free_chunk
{
	size_t			size;
	struct s_free_chunk	*left;
	struct s_free_chunk	*right;
};

struct s_allocated_chunk
{
	size_t		size;
	unsigned char	padding[];
};

typedef struct s_mem_chunk
{
	union
	{
		size_t		size;
		unsigned char	node_is_red;
	}
		
}	t_mem_chunk;

enum	e_mdata_flags
{
	BLOCK_IN_USE = 0b0001,
};

int	main( void )
{
	printf("size: %ld\n", sysconf(_SC_PAGESIZE));
}
