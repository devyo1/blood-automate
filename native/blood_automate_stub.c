// For systems without a backend: every call says so.
#include "blood_automate.h"

int32_t blood_automate_post(const uint8_t *url, size_t url_len, const uint8_t *type, size_t type_len,
                            const uint8_t *body, size_t body_len, uint32_t *status, uint32_t *wait) {
    (void)url; (void)url_len; (void)type; (void)type_len; (void)body; (void)body_len;
    *status = 0;
    *wait = 0;
    return BLOOD_AUTOMATE_UNSUPPORTED;
}
