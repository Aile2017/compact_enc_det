// Simple C API shim for ced.dll so callers don't need C++ linking.
//
// Usage (LoadLibrary / GetProcAddress):
//
//   const char* (__cdecl *ced_detect_encoding)(const char*, int, int*);
//
//   const char* enc = ced_detect_encoding(buf, len, &is_reliable);
//   // returns MIME encoding name (e.g. "UTF-8", "Shift_JIS") or NULL on failure
//
#ifndef CED_C_API_H_
#define CED_C_API_H_

#ifdef _WIN32
# ifdef CED_C_API_BUILD
#  define CED_C_API __declspec(dllexport)
# else
#  define CED_C_API __declspec(dllimport)
# endif
#else
# define CED_C_API __attribute__((visibility("default")))
#endif

#ifdef __cplusplus
extern "C" {
#endif

// Detect encoding of raw bytes.
// Returns the MIME name of the detected encoding (static string, do not free).
// Returns NULL if detection failed.
// is_reliable is set to 1 when confident, 0 otherwise.
CED_C_API const char* ced_detect_encoding(const char* buf, int len, int* is_reliable);

#ifdef __cplusplus
}
#endif
#endif // CED_C_API_H_
