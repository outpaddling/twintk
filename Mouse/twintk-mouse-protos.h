/* Mouse/atibus.c */
int get_ati_packet(int mouse_fd, packet_t *packet);
/* Mouse/microsoft.c */
int get_microsoft_packet(int mouse_fd, packet_t *packet);
/* Mouse/mouselib.c */
int open_mouse(mouse_t *mouse, char *device, int type);
void close_mouse(mouse_t *mouse);
int get_raw_mouse_packet(mouse_t *mouse, packet_t *packet);
/* Mouse/mousesys.c */
int get_mouse_systems_packet(int mouse_fd, packet_t *packet);
/* Mouse/ps2.c */
int get_ps2_packet(int mouse_fd, packet_t *packet);
/* Mouse/scobus.c */
int get_scobus_packet(int mouse_fd, packet_t *packet);
