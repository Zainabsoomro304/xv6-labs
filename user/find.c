#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fs.h"
#include "user/user.h"
#include "kernel/fcntl.h"

int matchhere(char*, char*);
int matchstar(int, char*, char*);

int match(char *re, char *text) {
  if(re[0] == '^')
    return matchhere(re+1, text);
  do {
    if(matchhere(re, text))
      return 1;
  } while(*text++ != '\0');
  return 0;
}

int matchhere(char *re, char *text) {
  if(re[0] == '\0')
    return 1;
  if(re[1] == '*')
    return matchstar(re[0], re+2, text);
  if(re[0] == '$' && re[1] == '\0')
    return *text == '\0';
  if(*text!='\0' && (re[0]=='.' || re[0]==*text))
    return matchhere(re+1, text+1);
  return 0;
}

int matchstar(int c, char *re, char *text) {
  do {
    if(matchhere(re, text))
      return 1;
  } while(*text!='\0' && (*text++==c || c=='.'));
  return 0;
}
int is_regex(char *s) {
  while (*s) {
    if (*s == '^' || *s == '$' || *s == '.' || *s == '*')
      return 1;
    s++;
  }
  return 0;
}

int same_string(char *a, char *b) {
  return strcmp(a, b) == 0;
}

void find(char *path, char *target) {
  char buf[512]; int fd;
  struct stat st;
  struct dirent de;

  fd = open(path, 0);
  if (fd < 0) {
    printf("find: cannot open %s\n", path);
    return;
  }

  if (fstat(fd, &st) < 0) {
    printf("find: cannot stat %s\n", path);
    close(fd);
    return;
  }

  if (st.type == T_FILE) {
    char *p = path + strlen(path);
    while (p >= path && *p != '/') {
      p--;
    }
    p++;
    if (is_regex(target)) {
      if (match(target, p)) {
        printf("%s\n", path);
      }
    } else {
      if (same_string(target, p)) {
        printf("%s\n", path);
      }
    }
  }

  if (st.type == T_DIR) {
    while (read(fd, &de, sizeof(de)) == sizeof(de)) {
      if (de.inum == 0) {
        continue;
      }
      if (same_string(de.name, ".") || same_string(de.name, "..")) {
        continue;
      }
      strcpy(buf, path);
      int len = strlen(buf);
      buf[len] = '/';
      buf[len+1] = '\0';
      strcpy(buf + len + 1, de.name);
      find(buf, target);
    }
  }

  close(fd);
}

int
main(int argc, char *argv[]) {
  if (argc != 3) {
    printf("usage: find <start_path> <pattern>\n");
    exit(1);
  }

  find(argv[1], argv[2]);
  exit(0);
}

