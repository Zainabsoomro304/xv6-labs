#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

// list of characters that count as separators
char *seps = " -\r\t\n,./";

// helper: check if character is a separator
int is_sep(char c) {
  return strchr(seps, c) != 0;
}

void process_file(char *filename) {
  int fd = open(filename, O_RDONLY);
  if (fd < 0) {
    printf("sixfive: cannot open %s\n", filename);
    return;
  }

  char c;
  int in_number = 0;
  int value = 0;
  int valid = 1;

  while (read(fd, &c, 1) == 1) {
    if (c >= '0' && c <= '9') {
      if (!in_number) {
        in_number = 1;
        value = 0;
        valid = 1;
      }
      value = value * 10 + (c - '0');
    } else if (is_sep(c)) {
      if (in_number && valid) {
        if (value % 5 == 0 || value % 6 == 0) {
          printf("%d\n", value);
        }
      }
      in_number = 0;
      value = 0;
      valid = 1;
    } else {
      if (in_number) {
        valid = 0;
      }
    }
  }
  if (in_number && valid) {
    if (value % 5 == 0 || value % 6 == 0) {
      printf("%d\n", value);
    }
  }

  close(fd);
}

int
main(int argc, char *argv[])
{
  if (argc < 2) {
    printf("usage: sixfive files...\n");
    exit(1);
  }

  for (int i = 1; i < argc; i++) {
    process_file(argv[i]);
  }

  exit(0);
}
