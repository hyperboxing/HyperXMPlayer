#ifndef HX_MP4_ENCODER_H
#define HX_MP4_ENCODER_H

#include <windows.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdarg.h>
#include <stdlib.h>
#include <wchar.h>

enum {
    HX_MP4_WIDTH = 1920,
    HX_MP4_HEIGHT = 1080,
    HX_MP4_FPS = 30,
    HX_MP4_AUDIO_RATE = 48000,
    HX_MP4_AUDIO_FRAME_BYTES = 4,
    HX_MP4_VIDEO_BYTES = HX_MP4_WIDTH * HX_MP4_HEIGHT * 4
};

typedef struct HxMp4Encoder {
    HANDLE pipe;
    HANDLE write_event;
    HANDLE process;
    HANDLE cancel_event;
    const wchar_t *destination;
    wchar_t *temporary_path;
    DWORD write_error;
} HxMp4Encoder;

static void hx_mp4_error(wchar_t *text, size_t count, const wchar_t *format, ...)
{
    va_list args;
    if (text == NULL || count == 0)
        return;
    va_start(args, format);
    vswprintf(text, count, format, args);
    va_end(args);
    text[count - 1] = L'\0';
}

static bool hx_mp4_cancelled(const HxMp4Encoder *encoder)
{
    return encoder->cancel_event != NULL &&
        WaitForSingleObject(encoder->cancel_event, 0) == WAIT_OBJECT_0;
}

static void hx_mp4_encoder_close(HxMp4Encoder *encoder)
{
    if (encoder->pipe != NULL)
        CloseHandle(encoder->pipe);
    if (encoder->process != NULL) {
        if (WaitForSingleObject(encoder->process, 0) == WAIT_TIMEOUT &&
            TerminateProcess(encoder->process, ERROR_CANCELLED))
            WaitForSingleObject(encoder->process, INFINITE);
        CloseHandle(encoder->process);
    }
    if (encoder->write_event != NULL)
        CloseHandle(encoder->write_event);
    if (encoder->temporary_path != NULL) {
        if (encoder->temporary_path[0] != L'\0')
            DeleteFileW(encoder->temporary_path);
        free(encoder->temporary_path);
    }
    *encoder = (HxMp4Encoder){0};
}

static bool hx_mp4_write(HxMp4Encoder *encoder, const void *data, DWORD size)
{
    OVERLAPPED operation = {0};
    HANDLE waits[] = { encoder->write_event, encoder->process, encoder->cancel_event };
    DWORD written = 0;
    if (encoder->write_error != 0)
        return false;
    if (hx_mp4_cancelled(encoder)) {
        encoder->write_error = ERROR_CANCELLED;
        return false;
    }
    operation.hEvent = encoder->write_event;
    ResetEvent(operation.hEvent);
    if (!WriteFile(encoder->pipe, data, size, NULL, &operation)) {
        DWORD error = GetLastError();
        if (error != ERROR_IO_PENDING) {
            encoder->write_error = error;
            return false;
        }
        DWORD result = WaitForMultipleObjects(encoder->cancel_event != NULL ? 3 : 2,
            waits, FALSE, INFINITE);
        if (result != WAIT_OBJECT_0) {
            CancelIoEx(encoder->pipe, &operation);
            GetOverlappedResult(encoder->pipe, &operation, &written, TRUE);
            encoder->write_error = result == WAIT_OBJECT_0 + 2 ? ERROR_CANCELLED : ERROR_BROKEN_PIPE;
            return false;
        }
    }
    if (!GetOverlappedResult(encoder->pipe, &operation, &written, FALSE)) {
        encoder->write_error = GetLastError();
        return false;
    }
    if (written != size) {
        encoder->write_error = ERROR_WRITE_FAULT;
        return false;
    }
    return true;
}



#define HX_AVI_TAG(a, b, c, d) ((uint32_t)(a) | ((uint32_t)(b) << 8) | \
    ((uint32_t)(c) << 16) | ((uint32_t)(d) << 24))

static bool hx_mp4_write_avi_header(HxMp4Encoder *encoder)
{
    const uint32_t video_list_size = 4 + (8 + 56) + (8 + 40);
    const uint32_t audio_list_size = 4 + (8 + 56) + (8 + 16);
    const uint32_t header_list_size = 4 + (8 + 56) + (8 + video_list_size) + (8 + audio_list_size);
    const uint32_t audio_bytes_per_second = HX_MP4_AUDIO_RATE * HX_MP4_AUDIO_FRAME_BYTES;
    const uint32_t header[] = {
        HX_AVI_TAG('R', 'I', 'F', 'F'), 0, HX_AVI_TAG('A', 'V', 'I', ' '),
        HX_AVI_TAG('L', 'I', 'S', 'T'), header_list_size, HX_AVI_TAG('h', 'd', 'r', 'l'),
        HX_AVI_TAG('a', 'v', 'i', 'h'), 56,
        1000000 / HX_MP4_FPS, HX_MP4_VIDEO_BYTES * HX_MP4_FPS + audio_bytes_per_second,
        0, 0x100, 0, 0, 2, HX_MP4_VIDEO_BYTES, HX_MP4_WIDTH, HX_MP4_HEIGHT, 0, 0, 0, 0,
        HX_AVI_TAG('L', 'I', 'S', 'T'), video_list_size, HX_AVI_TAG('s', 't', 'r', 'l'),
        HX_AVI_TAG('s', 't', 'r', 'h'), 56,
        HX_AVI_TAG('v', 'i', 'd', 's'), 0, 0, 0, 0, 1, HX_MP4_FPS, 0, 0,
        HX_MP4_VIDEO_BYTES, UINT32_MAX, 0, 0, (HX_MP4_HEIGHT << 16) | HX_MP4_WIDTH,
        HX_AVI_TAG('s', 't', 'r', 'f'), 40,
        40, HX_MP4_WIDTH, (uint32_t)-HX_MP4_HEIGHT, (32u << 16) | 1, BI_RGB,
        HX_MP4_VIDEO_BYTES, 0, 0, 0, 0,
        HX_AVI_TAG('L', 'I', 'S', 'T'), audio_list_size, HX_AVI_TAG('s', 't', 'r', 'l'),
        HX_AVI_TAG('s', 't', 'r', 'h'), 56,
        HX_AVI_TAG('a', 'u', 'd', 's'), 0, 0, 0, 0, 1, HX_MP4_AUDIO_RATE, 0, 0,
        audio_bytes_per_second / HX_MP4_FPS, UINT32_MAX, HX_MP4_AUDIO_FRAME_BYTES, 0, 0,
        HX_AVI_TAG('s', 't', 'r', 'f'), 16,
        (2u << 16) | 1, HX_MP4_AUDIO_RATE, audio_bytes_per_second,
        (16u << 16) | HX_MP4_AUDIO_FRAME_BYTES,
        HX_AVI_TAG('L', 'I', 'S', 'T'), 0, HX_AVI_TAG('m', 'o', 'v', 'i')
    };
    return hx_mp4_write(encoder, header, sizeof(header));
}

static bool hx_mp4_write_chunk(HxMp4Encoder *encoder, uint32_t tag, const void *data, DWORD size)
{
    const uint32_t header[] = { tag, size };
    return hx_mp4_write(encoder, header, sizeof(header)) && hx_mp4_write(encoder, data, size);
}

static bool hx_mp4_encoder_audio(HxMp4Encoder *encoder, const int16_t *pcm, unsigned frames)
{
    if (frames == 0)
        return true;
    return hx_mp4_write_chunk(encoder, HX_AVI_TAG('0', '1', 'w', 'b'),
        pcm, frames * HX_MP4_AUDIO_FRAME_BYTES);
}

static bool hx_mp4_encoder_video(HxMp4Encoder *encoder, const uint32_t *bgra)
{
    return hx_mp4_write_chunk(encoder, HX_AVI_TAG('0', '0', 'd', 'b'), bgra, HX_MP4_VIDEO_BYTES);
}

#undef HX_AVI_TAG

static bool hx_mp4_encoder_finish(HxMp4Encoder *encoder, wchar_t *error, size_t error_count)
{
    HANDLE waits[] = { encoder->process, encoder->cancel_event };
    DWORD exit_code = 0;
    CloseHandle(encoder->pipe);
    encoder->pipe = NULL;
    if (hx_mp4_cancelled(encoder))
        return false;
    if (WaitForMultipleObjects(encoder->cancel_event != NULL ? 2 : 1, waits, FALSE, INFINITE) != WAIT_OBJECT_0) {
        if (!hx_mp4_cancelled(encoder))
            hx_mp4_error(error, error_count, L"Could not wait for FFmpeg to finish.");
        return false;
    }
    if (!GetExitCodeProcess(encoder->process, &exit_code)) {
        hx_mp4_error(error, error_count, L"Could not read the FFmpeg exit code (Windows error %lu).", GetLastError());
        return false;
    }
    if (exit_code != 0) {
        hx_mp4_error(error, error_count, L"FFmpeg could not encode the video (exit code 0x%08lX).", exit_code);
        return false;
    }
    if (encoder->write_error != 0) {
        hx_mp4_error(error, error_count, L"Could not send media to FFmpeg (Windows error %lu).",
            encoder->write_error);
        return false;
    }
    if (hx_mp4_cancelled(encoder))
        return false;
    if (!MoveFileExW(encoder->temporary_path, encoder->destination, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        hx_mp4_error(error, error_count, L"Could not save the MP4 (Windows error %lu).", GetLastError());
        return false;
    }
    encoder->temporary_path[0] = L'\0';
    return true;
}

static bool hx_mp4_encoder_open(HxMp4Encoder *encoder, const wchar_t *path, HANDLE cancel_event,
    wchar_t *error, size_t error_count)
{
    static volatile LONG sequence;
    const size_t path_capacity = 32768;
    const wchar_t command_format[] =
        L"\"%ls\" -hide_banner -loglevel error -nostats -nostdin -xerror -y "
        L"-f avi -fpsprobesize 0 -i pipe:0 -map 0:v:0 -map 0:a:0 "
        L"-c:v libx264 -preset veryfast -crf 16 -pix_fmt yuv420p "
        L"-r 30 -fps_mode cfr -video_track_timescale 48000 "
        L"-c:a aac -profile:a aac_low -b:a 320k -ac 2 -ar 48000 "
        L"-movie_timescale 48000 -movflags +faststart -f mp4 \"%ls\"";
    SECURITY_ATTRIBUTES inheritable = { sizeof(inheritable), NULL, TRUE };
    STARTUPINFOEXW startup = {0};
    PROCESS_INFORMATION process = {0};
    HANDLE child_input = INVALID_HANDLE_VALUE;
    HANDLE null_output = INVALID_HANDLE_VALUE;
    wchar_t *executable = malloc(path_capacity * sizeof(*executable));
    wchar_t *command = NULL;
    wchar_t pipe_name[96];
    const wchar_t *directory_end = wcsrchr(path, L'\\');
    const size_t directory_length = directory_end != NULL ? (size_t)(directory_end - path) + 1 : 0;
    size_t temp_capacity = directory_length + 72;
    SIZE_T attributes_size = 0;
    DWORD process_id = GetCurrentProcessId();
    DWORD serial = (DWORD)InterlockedIncrement(&sequence);
    const wchar_t *failure = L"Could not start FFmpeg.";
    DWORD system_error = 0;
    bool attributes_initialized = false;
    bool success = false;
    encoder->cancel_event = cancel_event;
    encoder->destination = path;
    if (hx_mp4_cancelled(encoder))
        goto cleanup;
    if (executable == NULL) {
        system_error = ERROR_NOT_ENOUGH_MEMORY;
        goto cleanup;
    }
    DWORD length = GetModuleFileNameW(NULL, executable, (DWORD)path_capacity);
    if (length == 0 || length >= path_capacity) {
        system_error = GetLastError();
        goto cleanup;
    }
    wchar_t *name = wcsrchr(executable, L'\\');
    const wchar_t ffmpeg_name[] = L"ffmpeg.exe";
    if (name == NULL || (size_t)(name + 1 - executable) + sizeof(ffmpeg_name) / sizeof(*ffmpeg_name) > path_capacity)
        goto cleanup;
    wcscpy(name + 1, ffmpeg_name);
    if (GetFileAttributesW(executable) == INVALID_FILE_ATTRIBUTES) {
        failure = L"Place ffmpeg.exe beside HyperXMPlayer.exe to export MP4.";
        goto cleanup;
    }

    encoder->temporary_path = malloc(temp_capacity * sizeof(*encoder->temporary_path));
    if (encoder->temporary_path == NULL) {
        system_error = ERROR_NOT_ENOUGH_MEMORY;
        goto cleanup;
    }
    wmemcpy(encoder->temporary_path, path, directory_length);
    swprintf(encoder->temporary_path + directory_length, temp_capacity - directory_length,
        L".HyperXMPlayer-%08lX-%08lX-%016llX.tmp", process_id, serial,
        (unsigned long long)GetTickCount64());
    HANDLE temporary = CreateFileW(encoder->temporary_path, GENERIC_WRITE, 0, NULL,
        CREATE_NEW, FILE_ATTRIBUTE_NORMAL, NULL);
    if (temporary == INVALID_HANDLE_VALUE) {
        failure = L"Could not create a temporary MP4 beside the destination.";
        system_error = GetLastError();
        encoder->temporary_path[0] = L'\0';
        goto cleanup;
    }
    CloseHandle(temporary);

    swprintf(pipe_name, sizeof(pipe_name) / sizeof(*pipe_name),
        L"\\\\.\\pipe\\HyperXMPlayer-MP4-%08lX-%08lX", process_id, serial);
    encoder->pipe = CreateNamedPipeW(pipe_name,
        PIPE_ACCESS_OUTBOUND | FILE_FLAG_OVERLAPPED | FILE_FLAG_FIRST_PIPE_INSTANCE,
        PIPE_TYPE_BYTE | PIPE_READMODE_BYTE | PIPE_WAIT | PIPE_REJECT_REMOTE_CLIENTS,
        1, 1024 * 1024, 0, 0, NULL);
    if (encoder->pipe == INVALID_HANDLE_VALUE) {
        system_error = GetLastError();
        encoder->pipe = NULL;
        goto cleanup;
    }
    child_input = CreateFileW(pipe_name, GENERIC_READ, 0, &inheritable, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (child_input == INVALID_HANDLE_VALUE) {
        system_error = GetLastError();
        goto cleanup;
    }
    null_output = CreateFileW(L"NUL", GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE,
        &inheritable, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (null_output == INVALID_HANDLE_VALUE) {
        system_error = GetLastError();
        goto cleanup;
    }
    encoder->write_event = CreateEventW(NULL, TRUE, FALSE, NULL);
    if (encoder->write_event == NULL) {
        system_error = GetLastError();
        goto cleanup;
    }

    command = malloc(path_capacity * sizeof(*command));
    if (command == NULL) {
        system_error = ERROR_NOT_ENOUGH_MEMORY;
        goto cleanup;
    }
    if (swprintf(command, path_capacity, command_format, executable, encoder->temporary_path) < 0) {
        failure = L"The FFmpeg command line is too long.";
        goto cleanup;
    }
    InitializeProcThreadAttributeList(NULL, 1, 0, &attributes_size);
    startup.lpAttributeList = malloc(attributes_size);
    if (startup.lpAttributeList == NULL) {
        system_error = ERROR_NOT_ENOUGH_MEMORY;
        goto cleanup;
    }
    if (!InitializeProcThreadAttributeList(startup.lpAttributeList, 1, 0, &attributes_size)) {
        system_error = GetLastError();
        goto cleanup;
    }
    attributes_initialized = true;
    HANDLE inherited[] = { child_input, null_output };
    if (!UpdateProcThreadAttribute(startup.lpAttributeList, 0, PROC_THREAD_ATTRIBUTE_HANDLE_LIST,
        inherited, sizeof(inherited), NULL, NULL)) {
        system_error = GetLastError();
        goto cleanup;
    }
    startup.StartupInfo.cb = sizeof(startup);
    startup.StartupInfo.dwFlags = STARTF_USESTDHANDLES;
    startup.StartupInfo.hStdInput = child_input;
    startup.StartupInfo.hStdOutput = null_output;
    startup.StartupInfo.hStdError = null_output;
    if (hx_mp4_cancelled(encoder))
        goto cleanup;
    if (!CreateProcessW(executable, command, NULL, NULL, TRUE,
        EXTENDED_STARTUPINFO_PRESENT | CREATE_NO_WINDOW, NULL, NULL, &startup.StartupInfo, &process)) {
        system_error = GetLastError();
        goto cleanup;
    }
    encoder->process = process.hProcess;
    CloseHandle(process.hThread);
    CloseHandle(child_input);
    child_input = INVALID_HANDLE_VALUE;
    success = hx_mp4_write_avi_header(encoder);
    if (!success) {
        failure = L"Could not send the media format to FFmpeg.";
        system_error = encoder->write_error;
    }

cleanup:
    if (attributes_initialized)
        DeleteProcThreadAttributeList(startup.lpAttributeList);
    free(startup.lpAttributeList);
    if (child_input != INVALID_HANDLE_VALUE)
        CloseHandle(child_input);
    if (null_output != INVALID_HANDLE_VALUE)
        CloseHandle(null_output);
    free(command);
    free(executable);
    if (!success) {
        if (!hx_mp4_cancelled(encoder)) {
            if (system_error != 0)
                hx_mp4_error(error, error_count, L"%ls (Windows error %lu)", failure, system_error);
            else
                hx_mp4_error(error, error_count, L"%ls", failure);
        }
        hx_mp4_encoder_close(encoder);
    }
    return success;
}

#endif
