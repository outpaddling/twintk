/* mouselib.c */
int open_mouse (
	mouse_t *mouse, 
	char *device, 
	int type);
void tclose_mouse (
	mouse_t *mouse);
int tget_raw_mouse_packet (
	mouse_t *mouse, 
	packet_t *packet);

/* tmouse.c */
int main (
	int argc, 
	char *argv[]);
void orphan (void);

