#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char* argv[])
{
	int p[2];
	
	char buf[1];

	pipe(p);
	int pid = fork();
	if (pid == 0) {
		if (read(p[0], buf, sizeof(buf)) > 0) {
			printf("%d: received ping\n", getpid());
			buf[0] = 0x41;
			write(p[1], buf, sizeof(buf));
		} else {
			exit(1);
		}
	} else {
		buf[0] = 0x41;
		write(p[1], buf, sizeof(buf));

		wait((int *) 0);

		if (read(p[0], buf, sizeof(buf)) > 0) {
			printf("%d: received pong\n", getpid());
		} else {
			exit(1);
		}
	}

	exit(0);
}
