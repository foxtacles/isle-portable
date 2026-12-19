#pragma once

#ifdef _WIN32
#include <io.h>
#else
#include <unistd.h>
#endif

// --- Defines and Macros ---
#define _access Miniwin_access
#define access Miniwin_access

// --- Functions ---
int _access(const char* path, int mode);
