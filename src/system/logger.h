#ifndef LOGGER_H
#define LOGGER_H

void logger_init(void);
void logger_cleanup(void);

void logger_debug(const char *format, ...);
void logger_info(const char *format, ...);
void logger_error(const char *format, ...);

#endif
