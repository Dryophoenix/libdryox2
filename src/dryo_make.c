#include "libdryox/dryo_make.h"
#include <fcntl.h>
#include <libgen.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

// TODO: Error Handling

int dryo_make_dirs(const char *dirpath) {
	// This method is not the best. If dirpath > PATH_MAX, then
	// dirpath will be truncated. However, since PATH_MAX is the
	// theoretical maximum path size defined by each implementation,
	// it *should* work.
	char pathbuf[PATH_MAX];
	strncpy(pathbuf, dirpath, PATH_MAX);

	int i;
	for (i = 0; dirpath[i] != '\0'; i++) {
		char charbuf;
		if (dirpath[i + 1] == '/') {
			// pathbuf and dirpath are mirrors, except that pathbuf
			// is mutable. The point of taking charbuf from dirpath
			// instead of pathbuf is because dirpath is guaranteed
			// stable.
			charbuf = dirpath[i + 1];
			pathbuf[i + 1] = '\0';
			mkdir(pathbuf, 0777);
			pathbuf[i + 1] = charbuf;
		}
	}
	// and then mkdir once more so that the final directory is made.
	mkdir(dirpath, 0777);
	return 0;
}

int dryo_make_file(const char *filepath) {
	// Literally, create a file and then close it.
	int fint = open(filepath, O_CREAT, 0666);
	close(fint);
	return 0;
}

int dryo_make_file_rec(const char *filepath) {
	int result;
	char pathbuf[PATH_MAX];
	strncpy(pathbuf, filepath, PATH_MAX);
	if ((result = dryo_make_dirs(basename(pathbuf))) == 0) {
		if ((result = dryo_make_file(filepath)) == 0) {
			return 0;
		}
	}
	return 1;
}
