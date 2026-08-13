// C API shim implementation for ced.dll.
#define CED_C_API_BUILD
#include "compact_enc_det/ced_c_api.h"
#include "compact_enc_det/compact_enc_det.h"
#include "util/encodings/encodings.h"
#include "util/languages/languages.h"

extern "C" CED_C_API
const char* ced_detect_encoding(const char* buf, int len, int* is_reliable)
{
    if (!buf || len <= 0) return nullptr;

    int  consumed  = 0;
    bool reliable  = false;
    Encoding enc = CompactEncDet::DetectEncoding(
        buf, len,
        nullptr, nullptr, nullptr,
        UNKNOWN_ENCODING,
        UNKNOWN_LANGUAGE,
        CompactEncDet::QUERY_CORPUS,
        true,  // ignore_7bit_mail_encodings
        &consumed,
        &reliable);

    if (is_reliable) *is_reliable = reliable ? 1 : 0;

    if (enc == UNKNOWN_ENCODING || enc == ASCII_7BIT)
        return nullptr;

    return MimeEncodingName(enc);
}
