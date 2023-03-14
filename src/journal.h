#ifndef JOURNAL_H
#define JOURNAL_H

#include <syslog.h> // for callers to have LOG LEVEL

/* == LOG LEVELS ==
 * LOG_EMERG   0
 * LOG_ALERT   1
 * LOG_CRIT    2
 * LOG_ERR     3
 * LOG_WARNING 4
 * LOG_NOTICE  5
 * LOG_INFO    6
 * LOG_DEBUG   7
 */

namespace journal {
void open(char const *ident);
void close();
void log(int const level, char const *format, ...);
} // namespace journal

#endif /* Journal_H */
