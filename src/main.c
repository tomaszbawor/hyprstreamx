#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "sock_read.c"

int main(void) {

  char *hyperland_instance_sig = getenv("HYPRLAND_INSTANCE_SIGNATURE");
  if (NULL == hyperland_instance_sig) {
    printf("Unable to find HYPRLAND Instance Signature");
    return -1;
  }

  char *xdg_runtime_dir = getenv("XDG_RUNTIME_DIR");
  if (NULL == xdg_runtime_dir) {
    printf("Unable to find xdg runtime dir env variable ");
    return -1;
  }

  char socket_path[200];
  snprintf(socket_path, 200, "%s/hypr/%s/.socket.sock", xdg_runtime_dir, hyperland_instance_sig);
  printf("Path to socket: %s\n", socket_path);

  int socket_fd = open_socket(socket_path);

  if (socket_fd > 0) {
    printf("I can read from socket with fd: %d\n", socket_fd);
    close(socket_fd);
  }

  return 0;
}
