#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>

#include <readpassphrase.h>

char *
readpassphrase(const char *prompt, char *buf, size_t bufsiz, int flags)
{
	int fd;
	struct termios oldt, newt;
	FILE *tty;
	char *ret;
	size_t len;

	if (bufsiz == 0) {
		errno = EINVAL;
		return NULL;
	}

	fd = open("/dev/tty", O_RDWR);
	if (fd == -1) {
		if ((flags & RPP_REQUIRE_TTY) != 0)
			return NULL;
		fd = STDERR_FILENO;
	}

	tty = fdopen(fd, "r+");
	if (tty == NULL) {
		if (fd != STDERR_FILENO)
			close(fd);
		return NULL;
	}

	if (prompt != NULL) {
		fputs(prompt, tty);
		fflush(tty);
	}

	if (tcgetattr(fd, &oldt) == 0) {
		newt = oldt;
		newt.c_lflag &= (tcflag_t)~ECHO;
		(void)tcsetattr(fd, TCSAFLUSH, &newt);
		ret = fgets(buf, (int)bufsiz, tty);
		(void)tcsetattr(fd, TCSAFLUSH, &oldt);
		fputc('\n', tty);
	} else {
		ret = fgets(buf, (int)bufsiz, tty);
	}

	if (ret != NULL) {
		len = strlen(buf);
		if (len != 0 && buf[len - 1] == '\n')
			buf[len - 1] = '\0';
	}

	if (fd != STDERR_FILENO)
		fclose(tty);
	return ret;
}
