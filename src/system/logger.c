#include <stdio.h>
#include <stdarg.h>
#include <sys/stat.h>
#include <errno.h>
#include <time.h>

#include "logger.h"

static FILE *log_file = NULL;

static void logger_create_directory(void)
{
    if (mkdir("logs", 0755) == -1 && errno != EEXIST) {
        perror("Failed to create logs directory");
    }
}

void logger_init(void)
{
    logger_create_directory();
    
    time_t now = time(NULL);
    struct tm *local_time = localtime(&now);

    char filename[64];

    strftime(
        filename,
        sizeof(filename),
        "logs/%Y-%m-%d_%H-%M-%S.log",
        local_time
    );

    log_file = fopen(filename, "w");
}

void logger_cleanup(void)
{
    if (log_file != NULL) {
        fclose(log_file);
        log_file = NULL;
    }
}

static void logger_write(const char *level, const char *format, va_list args)
{
    if (log_file == NULL) {
        return;
    }

    fprintf(log_file, "[%s] ", level);
    vfprintf(log_file, format, args);
    fprintf(log_file, "\n");

    fflush(log_file);
}

void logger_debug(const char *format, ...)
{
    va_list args;
    va_start(args, format);

    logger_write("DEBUG", format, args);

    va_end(args);
}

void logger_info(const char *format, ...)
{
    va_list args;
    va_start(args, format);

    logger_write("INFO", format, args);

    va_end(args);
}

void logger_error(const char *format, ...)
{
    va_list args;
    va_start(args, format);

    logger_write("ERROR", format, args);

    va_end(args);
}
