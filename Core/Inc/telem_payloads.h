#ifndef TELEM_PAYLOADS_H
#define TELEM_PAYLOADS_H

void telem_send_gnss(void);
void telem_send_baro(void);
void telem_send_imu(void);
void telem_send_batt(void);
void telem_send_heartbeat(void);

#endif