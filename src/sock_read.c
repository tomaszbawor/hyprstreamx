#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

int open_socket(char *socket_address) {

  int fd = socket(AF_UNIX, SOCK_STREAM, 0);
  if (fd == -1) {
    perror("Socket");
    return 1;
  }

  printf("Socket file descriptor: (%d)\n", fd);

  // Prepare socket address
  struct sockaddr_un local_socket_address;
  memset(&local_socket_address, 0, sizeof(local_socket_address)); // zero the address
  local_socket_address.sun_family = AF_UNIX;
  strncpy(local_socket_address.sun_path, socket_address, sizeof(local_socket_address.sun_path) - 1);

  // connect to socket
  int connect_result =
      connect(fd, (struct sockaddr *)&local_socket_address, sizeof(local_socket_address) - 1);

  if (connect_result == -1) {
    perror("failed to connect to socket");
    close(fd);
    return -1;
  }

  return fd;
}
