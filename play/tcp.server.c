#include <errno.h>
#include <netinet/in.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

/*
 * TODO:
 * - update address to be more specific than INADDR_ANY
 * - add support for multiple clients by using multi-processing 
 * - add support for multiple clients by using multi-threading
 * - add support for multiple clients by using select() or poll()
 * - add support for multiple clients by using kqueue()
 */

int main(void) {
  int serv_fd;
  int portno = 8080;

  if ((serv_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket error");
    exit(EXIT_FAILURE);
  }

  struct sockaddr_in serv_addr = {
      .sin_family = AF_INET,
      .sin_port = htons(portno),
      .sin_addr.s_addr = INADDR_ANY,
  };

  if (bind(serv_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("bind error");
    exit(EXIT_FAILURE);
  }

  if ((listen(serv_fd, 5)) < 0) {
    perror("listen error");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d\n", portno);

  // NULL, NULL because I don't care about the client's address
  int client_fd;
  if ((client_fd = accept(serv_fd, NULL, NULL)) < 0) {
    perror("accept error");
    exit(EXIT_FAILURE);
  }

  char buffer[1024];
  memset(buffer, 0, sizeof(buffer)); // fill buffer with zeros
                                     // may not be necessary, but just in case
                                     // {0} should also work, but I don't know if it is portable
  while (1) {
    ssize_t bytes_read = read(client_fd, buffer, sizeof(buffer));
    if (bytes_read < 0) {
      perror("read error");
      exit(EXIT_FAILURE);
    } else if (bytes_read == 0) {
      printf("Client closed the connection.\n");
      break;
    }

    if ((write(client_fd, buffer, bytes_read) < 0)) {
      perror("write error");
      exit(EXIT_FAILURE);
    }

    if (strncmp(buffer, "exit", 4) == 0) {
      printf("Client requested exit. Closing connection.\n");
      break;
    }
  }

  close(client_fd);
  exit(EXIT_SUCCESS);
}
