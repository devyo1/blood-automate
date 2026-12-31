// Sends to the web with WinHTTP, which checks certificates and uses the system's proxy.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <winhttp.h>
#include <stdlib.h>
#include "blood_automate.h"

#define LONGEST 2048

static int widen(const uint8_t *text, size_t len, wchar_t *out) {
    if (len == 0 || len >= LONGEST) return 0;
    int n = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, (const char *)text, (int)len, out, LONGEST - 1);
    if (n <= 0) return 0;
    out[n] = 0;
    return 1;
}

int32_t blood_automate_post(const uint8_t *url, size_t url_len, const uint8_t *type, size_t type_len,
                            const uint8_t *body, size_t body_len, uint32_t *status, uint32_t *wait) {
    static const wchar_t KIND[] = L"Content-Type: ";
    wchar_t address[LONGEST], header[LONGEST + ARRAYSIZE(KIND)], host[256];
    *status = 0;
    *wait = 0;
    if (!widen(url, url_len, address) || body_len > 0x7FFFFFFF) return BLOOD_AUTOMATE_INVALID;
    CopyMemory(header, KIND, sizeof KIND);
    if (!widen(type, type_len, header + ARRAYSIZE(KIND) - 1)) return BLOOD_AUTOMATE_INVALID;

    // The path keeps everything after the host, with the query.
    URL_COMPONENTS parts = {.dwStructSize = sizeof parts, .lpszHostName = host, .dwHostNameLength = ARRAYSIZE(host), .dwUrlPathLength = (DWORD)-1};
    if (!WinHttpCrackUrl(address, 0, 0, &parts)) return BLOOD_AUTOMATE_INVALID;

    HINTERNET session = NULL, connection = NULL, request = NULL;
    DWORD error = 0;
    session = WinHttpOpen(L"blood-automate", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!session) goto failed;
    WinHttpSetTimeouts(session, 10000, 10000, 30000, 30000);
    connection = WinHttpConnect(session, host, parts.nPort, 0);
    if (!connection) goto failed;
    request = WinHttpOpenRequest(connection, L"POST", parts.lpszUrlPath, NULL, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES,
                                 parts.nScheme == INTERNET_SCHEME_HTTPS ? WINHTTP_FLAG_SECURE : 0);
    if (!request) goto failed;
    // The body must never go anywhere but where it was sent, and Windows' sign-in never goes along.
    DWORD off = WINHTTP_DISABLE_REDIRECTS | WINHTTP_DISABLE_COOKIES | WINHTTP_DISABLE_AUTHENTICATION;
    if (!WinHttpSetOption(request, WINHTTP_OPTION_DISABLE_FEATURE, &off, sizeof off)) goto failed;
    if (!WinHttpSendRequest(request, header, (DWORD)-1, (void *)body, (DWORD)body_len, (DWORD)body_len, 0)) goto failed;
    if (!WinHttpReceiveResponse(request, NULL)) goto failed;
    DWORD code = 0, size = sizeof code;
    if (!WinHttpQueryHeaders(request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, &code, &size, WINHTTP_NO_HEADER_INDEX)) goto failed;
    *status = code;
    // WinHTTP doesn't turn this one into a number itself.
    wchar_t after[32];
    size = sizeof after;
    if (WinHttpQueryHeaders(request, WINHTTP_QUERY_CUSTOM, L"Retry-After", after, &size, WINHTTP_NO_HEADER_INDEX)) *wait = wcstoul(after, NULL, 10);
    goto done;
failed:
    error = GetLastError();
    if (!error) error = ERROR_GEN_FAILURE;
done:
    if (request) WinHttpCloseHandle(request);
    if (connection) WinHttpCloseHandle(connection);
    if (session) WinHttpCloseHandle(session);
    return (int32_t)error;
}
