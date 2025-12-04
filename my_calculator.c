#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <stdint.h>

/* Argument for arithmetic adder in FPGA */
struct calc_args {
	uint32_t arg1; // first argument
	uint32_t arg2; // second argument
};

/* cdev_gen_ioctl function in cdev.c catches below command */
#define QDMA_CDEV_IOCTL_CALC _IOW('q', 100, struct calc_args)

int main(int argc, char* argv[]) {
	int fd;
	struct calc_args args;

	if(argc != 3) {
		printf("Usage: %s <arg1> <arg2>\n", argv[0]);
		return 1;
	}

	args.arg1 = atoi(argv[1]);
	args.arg2 = atoi(argv[2]);
	
	// open qdma driver
	fd = open("/dev/qdma0a000-MM-1", O_RDWR);
	
	if(fd < 0) {
		perror("open");
		return 1;
	}

	// call ioctl function in qdma driver
	if(ioctl(fd, QDMA_CDEV_IOCTL_CALC, &args) < 0) {
		perror("ioctl");
		close(fd);
		return 1;
	}

	close(fd);

	return 0;
}
