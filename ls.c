#include <stdio.h>
#include <dirent.h>
#include <stdlib.h>
#include <unistd.h>

int
main(int argc, char **argv)
{
	DIR *dp;
	struct dirent *dirp;
	char *dir_name;
	
	if(argc > 1)
		dir_name = argv[1];
	else {
		long size = pathconf(".", _PC_PATH_MAX);
		if((dir_name = (char *)malloc((size_t)size)) != NULL)
			getcwd(dir_name, (size_t)size);
	}
	
	if(argc > 2) {
		fprintf(stderr, "usage: %s [dir]\n", argv[0]);
		return 1;
	}
	
	if((dp = opendir(dir_name)) == NULL) {
		fprintf(stderr, "error: can't open %s\n", dir_name);
		return 1;
	}
	
	while((dirp = readdir(dp)) != NULL) {
		if(dirp->d_name[0] != '.')
			printf("%s\n", dirp->d_name);
	}
		
	closedir(dp);
	return 0;
}
