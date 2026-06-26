#include "debug.h"
#include <stdio.h>
#include <stdarg.h>

// Logging is intentionally disabled.
// The client should neither create gfxlog.txt nor write any debug output.
int m_group = DEBUG_OFF;
FILE *dbgfile = nullptr;
int lines = 0;

int debug_set_groups(debug_group groups) {
	(void)groups;
	m_group = DEBUG_OFF;
	return 0;
}

int debug(debug_group group, const char *format, ...) {
	(void)group;
	(void)format;
	return 0;
}
