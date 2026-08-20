# include <stdio.h>
# include <stdint.h>

struct s_allocated_mdata
{
	uint8_t		flags : 4;
	uint64_t	data  : 60;
	char	t;
};

int	main( void )
{
	struct s_allocated_mdata	teste = {0};

	teste.data = -1;
	printf("%ld\n", sizeof(struct s_allocated_mdata));
}
