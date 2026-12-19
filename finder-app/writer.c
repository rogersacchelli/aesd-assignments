#include <stdio.h>
#include <stdlib.h>
#include <syslog.h>
#include <sys/stat.h>

/*
Accepts the following arguments: the first argument is a full path to a file (including filename) on the filesystem, referred to below as writefile; the second argument is a text string which will be written within this file, referred to below as writestr

Exits with value 1 error and print statements if any of the arguments above were not specified

Creates a new file with name and path writefile with content writestr, overwriting any existing file and creating the path if it doesn’t exist. Exits with value 1 and error print statement if the file could not be created.
*/

int main(int argc, char *argv[]) {

	// User Log start
	openlog("writer", LOG_PID | LOG_PERROR, LOG_USER);

	if (!(argc == 3))
	{
		syslog(LOG_ERR, "Usage %s <dir> <match-string>\n", argv[0]);
		exit(1);
	}

	struct stat st;
	if (stat(argv[1], &st) == 0) {
		syslog(LOG_ERR, "File exist");
	}

	// Write string to file
	FILE *f = fopen(argv[1], "w");           
        if (!f) { perror(argv[1]); exit(1); }
	syslog(LOG_DEBUG, "Writing %s to %s", argv[2], argv[1]);
        fputs(argv[2], f);
        if (fclose(f) == EOF) { perror(argv[1]); exit(1); }

	closelog();
	return 0;
}
