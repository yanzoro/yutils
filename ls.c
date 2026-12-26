#include <stdio.h>
#include <dirent.h>

int
main(int argc, char **argv)
{
	DIR *dp;
	struct dirent *dirp;
	
	if(argc != 2) {
		fprintf(stderr, "usage: %s dir\n", argv[0]);
		return 1;
	}
	
	if((dp = opendir(argv[1])) == NULL) {
		fprintf(stderr, "error: can't open %s\n", argv[1]);
		return 1;
	}
	
	while((dirp = readdir(dp)) != NULL) {
		if(dirp->d_name[0] != '.')
			printf("%s\n", dirp->d_name);
	}
		
	closedir(dp);
	return 0;
}
