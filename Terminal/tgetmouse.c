#include <unistd.h>
#include "twintk-term.h"

int twt_get_mouse_packet(twt_term_t * terminal, packet_t * packet)
{
    char buff[9];

    if (MOUSE_FD(terminal->mouse) > 0)
    {
        read(MOUSE_FD(terminal->mouse), buff, 8);
        packet->dx = buff[0];
        packet->dy = buff[1];
        packet->button1_press = buff[2];
        packet->button2_press = buff[3];
        packet->button3_press = buff[4];
        packet->button1_release = buff[5];
        packet->button2_release = buff[6];
        packet->button3_release = buff[7];
        return 1;
    } else
        return 0;
}
