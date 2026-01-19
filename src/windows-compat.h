#if defined(__MINGW32__) || defined(__MINGW64__)
#define WIN32_LEAN_AND_MEAN
#define NOGDI       // Excludes Graphics Device Interface (GDI) definitions
#define NOUSER      // Excludes USER-related definitions
#define NOMINMAX    // Prevents `min` and `max` macros
#define NOWINRES    // Excludes Windows resource definitions
#define NOTOKEN     // Excludes `TokenType` and related definitions
#include <windows.h>
#include <string.h> // Ensure strtok_s is declared

// Rename clashing types
#define TokenType ZenC_TokenType

// Implement missing function
#ifndef strtok_r
static inline char *strtok_r(char *str, const char *delim, char **saveptr) {
    char *token;

    if (str) {
        *saveptr = str;
    }

    if (*saveptr == NULL) {
        return NULL;
    }

    // Skip leading delimiters
    str = *saveptr + strspn(*saveptr, delim);
    if (*str == '\0') {
        *saveptr = NULL;
        return NULL;
    }

    // Find the end of the token
    token = str;
    str = strpbrk(token, delim);
    if (str) {
        *str = '\0';
        *saveptr = str + 1;
    } else {
        *saveptr = NULL;
    }

    return token;
}
#endif

#endif
