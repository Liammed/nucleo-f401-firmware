#ifndef UART_H
#define UART_H

#include <stdint.h>

void uart2_init(void);
void uart2_write_char(char c);
void uart2_write_string(const char *str);

/* קריאה לא-חוסמת: מחזירה 1 אם נשלף תו מהתור אל *c, או 0 אם התור ריק */
uint8_t uart2_read_char(char *c);

#endif /* UART_H */