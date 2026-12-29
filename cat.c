#include <stdio.h>

int
main(int argc, char **argv)
{
	if(argc != 1) {
		fprintf(stderr, "usage: %s\n", argv[0]);
		return 1;
	}
	int c;
	while((c = getc(stdin)) != EOF) {
		if(putc(c, stdout) == EOF) {
			fprintf(stderr, "%s: can't print to stdout\n", argv[0]);
			return 1;
		}
	}
	
	if(ferror(stdin)) {
		fprintf(stderr, "%s: can't read from stdin\n", argv[0]);
		return 1;
	}
	return 0;
}
