// C ABI between the `automate` Blood package and the operating system.
#ifndef BLOOD_AUTOMATE_H
#define BLOOD_AUTOMATE_H

#include <stddef.h>
#include <stdint.h>

enum {
    BLOOD_AUTOMATE_OK = 0,
    BLOOD_AUTOMATE_UNSUPPORTED = -1,
    BLOOD_AUTOMATE_INVALID = -2, // not an address
};

// Sends `body` to `url` and waits for the answer. Redirects aren't followed. `status` is the HTTP status, and
// `wait` how many seconds the server asks to wait before the next try, or 0. A positive result is a Win32 error code.
int32_t blood_automate_post(const uint8_t *url, size_t url_len, const uint8_t *type, size_t type_len,
                            const uint8_t *body, size_t body_len, uint32_t *status, uint32_t *wait);

#endif
