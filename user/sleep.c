#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char* argv[]) {
	if(argc != 2) {
		char *msg = "incorrect input\n";
		write(2, msg, strlen(msg));
		exit(1);
	}
	int ticks = atoi(argv[1]);
	for(int i = 0; i < ticks; i++) {
		pause(1);
	};
	exit(0);
}
