
\

int main(void) {
int fd = open("/dev/blitzlog", O_RDWR);
const char *msg = "log-test-blitzos\n";
if (fd < 0) { perror("open"); return 1; }
if (write(fd, msg, strlen(msg)) < 0) { perror("write"); close(fd); return 1; }
ssize_t n = read(fd, buf, sizeof(buf) - 1);
if (n > 0) { buf[n] = '\0'; printf("READ: %s\n", buf); }
close(fd);
return 0;
}
