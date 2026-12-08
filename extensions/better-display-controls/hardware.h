#ifndef BETTER_DISPLAY_HARDWARE_H
#define BETTER_DISPLAY_HARDWARE_H
#include "dashborne_extension.h"
int display_hardware_bind(const struct dashborne_host *);
int display_hardware_apply(int brightness,int black);
int display_hardware_stock_level(void);
/* Retorna: 1 se medios/maximos ligados (Noite), 0 se desligados (Dia), -1 se desconhecido/desligado */
int display_hardware_car_night(void);
int display_hardware_restore(void);
void display_hardware_close(void);
#endif
