/*
    Platform_Download_File -- see Platform.h.  Fetches one https URL to a file, with what each OS already has:
      - Windows: WinHTTP (winhttp.dll, part of the OS).  It follows redirects itself (archive.org sends /download/... on to a mirror).
      - elsewhere: the curl program, else wget, started with posix_spawnp and fixed arguments (https only, redirects followed).
    No new library is linked on any platform.
*/
#include "../include/Platform.h"
#include "../../STU/src/STU_LOG.h"

#include <stdio.h>
#include <string.h>

static void Download_Error(char * error, size_t error_size, const char * reason)
{
    if(error != NULL && error_size > 0)
    {
        snprintf(error, error_size, "%s", reason);
    }
}

#if defined(_WIN32)

#include <windows.h>
#include <winhttp.h>

int Platform_Download_File(const char * url, const char * path, char * error, size_t error_size)
{
    wchar_t wide_url[1024];
    wchar_t host[256];
    wchar_t url_path[1024];
    URL_COMPONENTS parts;
    HINTERNET session = NULL;
    HINTERNET connection = NULL;
    HINTERNET request = NULL;
    DWORD status = 0;
    DWORD status_size = sizeof(status);
    DWORD available = 0;
    DWORD read = 0;
    char buffer[16384];
    FILE * file = NULL;
    int result = PLATFORM_DOWNLOAD_FAILED;
    char reason[256];

    reason[0] = '\0';
    if(MultiByteToWideChar(CP_UTF8, 0, url, -1, wide_url, (int)(sizeof(wide_url) / sizeof(wide_url[0]))) == 0)
    {
        Download_Error(error, error_size, "the URL is too long");
        return PLATFORM_DOWNLOAD_FAILED;
    }
    memset(&parts, 0, sizeof(parts));
    parts.dwStructSize = sizeof(parts);
    parts.lpszHostName = host;
    parts.dwHostNameLength = (DWORD)(sizeof(host) / sizeof(host[0]));
    parts.lpszUrlPath = url_path;
    parts.dwUrlPathLength = (DWORD)(sizeof(url_path) / sizeof(url_path[0]));
    if(!WinHttpCrackUrl(wide_url, 0, 0, &parts) || parts.nScheme != INTERNET_SCHEME_HTTPS)
    {
        Download_Error(error, error_size, "not an https URL");
        return PLATFORM_DOWNLOAD_FAILED;
    }

    session = WinHttpOpen(L"ReMoM", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if(session == NULL)
    {
        /* WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY is Windows 8.1 and later; Windows 7 takes the default proxy setting */
        session = WinHttpOpen(L"ReMoM", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    }
    if(session != NULL)
    {
        connection = WinHttpConnect(session, host, parts.nPort, 0);
    }
    if(connection != NULL)
    {
        request = WinHttpOpenRequest(connection, L"GET", url_path, NULL, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE);
    }
    if(request == NULL)
    {
        snprintf(reason, sizeof(reason), "cannot connect to the server (WinHTTP error %lu)", (unsigned long)GetLastError());
        goto done;
    }
    if(!WinHttpSendRequest(request, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) || !WinHttpReceiveResponse(request, NULL))
    {
        snprintf(reason, sizeof(reason), "the request failed (WinHTTP error %lu: no network, or the server could not be reached)", (unsigned long)GetLastError());
        goto done;
    }
    if(!WinHttpQueryHeaders(request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, &status, &status_size, WINHTTP_NO_HEADER_INDEX) || status != 200)
    {
        snprintf(reason, sizeof(reason), "the server answered HTTP %lu", (unsigned long)status);
        goto done;
    }
    file = fopen(path, "wb");
    if(file == NULL)
    {
        snprintf(reason, sizeof(reason), "cannot write %s", path);
        goto done;
    }
    for(;;)
    {
        available = 0;
        if(!WinHttpQueryDataAvailable(request, &available))
        {
            snprintf(reason, sizeof(reason), "the download broke off (WinHTTP error %lu)", (unsigned long)GetLastError());
            goto done;
        }
        if(available == 0)
        {
            break;
        }
        if(available > sizeof(buffer))
        {
            available = sizeof(buffer);
        }
        if(!WinHttpReadData(request, buffer, available, &read))
        {
            snprintf(reason, sizeof(reason), "the download broke off (WinHTTP error %lu)", (unsigned long)GetLastError());
            goto done;
        }
        if(read == 0)
        {
            break;
        }
        if(fwrite(buffer, 1, read, file) != read)
        {
            snprintf(reason, sizeof(reason), "cannot write %s", path);
            goto done;
        }
    }
    result = PLATFORM_DOWNLOAD_OK;

done:
    if(file != NULL)
    {
        fclose(file);
    }
    if(request != NULL)
    {
        WinHttpCloseHandle(request);
    }
    if(connection != NULL)
    {
        WinHttpCloseHandle(connection);
    }
    if(session != NULL)
    {
        WinHttpCloseHandle(session);
    }
    if(result != PLATFORM_DOWNLOAD_OK)
    {
        LOG_WARN(LOG_CAT_PFL, "Platform_Download_File: %s: %s", url, reason);
        Download_Error(error, error_size, reason);
    }
    return result;
}

#else

#include <errno.h>
#include <spawn.h>
#include <sys/types.h>
#include <sys/wait.h>

extern char ** environ;

/* runs argv[0] from PATH and waits; the exit status, 127 if the program is not there, -1 if it could not be waited for */
static int Download_Run(char * const argv[])
{
    pid_t pid;
    int status = 0;
    int spawned;

    spawned = posix_spawnp(&pid, argv[0], NULL, NULL, argv, environ);
    if(spawned == ENOENT)
    {
        return 127;
    }
    if(spawned != 0)
    {
        return -1;
    }
    while(waitpid(pid, &status, 0) == -1)
    {
        if(errno != EINTR)
        {
            return -1;
        }
    }
    if(!WIFEXITED(status))
    {
        return -1;
    }
    return WEXITSTATUS(status);
}

int Platform_Download_File(const char * url, const char * path, char * error, size_t error_size)
{
    char * curl_argv[] = { "curl", "--fail", "--location", "--silent", "--show-error", "--proto", "=https", "--proto-redir", "=https", "--output", (char *)path, (char *)url, NULL };
    char * wget_argv[] = { "wget", "--quiet", "--https-only", "--output-document", (char *)path, (char *)url, NULL };
    char reason[256];
    int status;

    if(strncmp(url, "https://", 8) != 0)
    {
        Download_Error(error, error_size, "not an https URL");
        return PLATFORM_DOWNLOAD_FAILED;
    }
    status = Download_Run(curl_argv);
    if(status == 0)
    {
        return PLATFORM_DOWNLOAD_OK;
    }
    if(status != 127)
    {
        snprintf(reason, sizeof(reason), "curl failed (exit status %d: no network, an HTTP error, or %s cannot be written)", status, path);
        LOG_WARN(LOG_CAT_PFL, "Platform_Download_File: %s: %s", url, reason);
        Download_Error(error, error_size, reason);
        return PLATFORM_DOWNLOAD_FAILED;
    }
    status = Download_Run(wget_argv);
    if(status == 0)
    {
        return PLATFORM_DOWNLOAD_OK;
    }
    if(status == 127)
    {
        LOG_WARN(LOG_CAT_PFL, "Platform_Download_File: %s: neither curl nor wget is installed", url);
        Download_Error(error, error_size, "neither curl nor wget is installed");
        return PLATFORM_DOWNLOAD_NO_DOWNLOADER;
    }
    snprintf(reason, sizeof(reason), "wget failed (exit status %d: no network, an HTTP error, or %s cannot be written)", status, path);
    LOG_WARN(LOG_CAT_PFL, "Platform_Download_File: %s: %s", url, reason);
    Download_Error(error, error_size, reason);
    return PLATFORM_DOWNLOAD_FAILED;
}

#endif
