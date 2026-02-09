#include <stdio.h>
#include <stdlib.h>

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

  printf("Zmienna: %s\n", xdg_runtime_dir);

  char socket_path[200];
  snprintf(socket_path, 200, "%s/hypr/%s/.socket.sock", xdg_runtime_dir, hyperland_instance_sig);

  printf("Path: %s\n", socket_path);

  return 0;
}
