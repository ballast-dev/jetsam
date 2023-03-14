#include "journal.h"
#include <stdarg.h>
#include <stdio.h>

/// ====== Alpine Linux ======
/// logs stored: /var/log/messages
/// CAUTION: I had to start syslogd manually by invoking
/// 
///    # syslogd -O /var/log/messages
/// 
/// ====== Debian ======
/// CAUTION: need package 'rsyslog' & it needs to be started manually
/// put configurations within `/etc/rsyslog.d/___.conf` with own ruleset
///

void journal::open(char const *ident) {
    setlogmask(LOG_UPTO(LOG_DEBUG)); // maximum log level (include debug messages)
    openlog(ident, LOG_CONS | LOG_PID | LOG_NDELAY, LOG_LOCAL1);
}

void journal::close() { closelog(); }

void journal::log(int const level, const char *format, ...) {
    va_list args;
    va_start(args, format);
    vsyslog(level, format, args);
    va_end(args);
}
