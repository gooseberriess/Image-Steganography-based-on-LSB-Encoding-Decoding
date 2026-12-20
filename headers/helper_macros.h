/*
 * All function like macros that will be used in this program are declared here.
 */

#ifndef PROJECT_STEGANOGRAPHY_HELPER_MACROS_H
#define PROJECT_STEGANOGRAPHY_HELPER_MACROS_H
#define DBG 0 // Indicates if the output is generated for debugging or not.

// If the output is generated for debugging, errors displayed will also contain information about function names and line numbers.
// Otherwise, only the errors, if any, are displayed to the user.
#if DBG == 1
#define ERROR(str) printf("\nERROR in %s() at line %d : %s",__FUNCTION__,__LINE__ ,str);
#else
#define ERROR(str) printf("\nERROR: %s",str);
#endif

#endif //PROJECT_STEGANOGRAPHY_HELPER_MACROS_H