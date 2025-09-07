#undef TRACEPOINT_PROVIDER
#define TRACEPOINT_PROVIDER fd_tracing

#undef TRACEPOINT_INCLUDE
#define TRACEPOINT_INCLUDE "./fd-tracing.h"

#if !defined(_FD_TRACING_H) || defined(TRACEPOINT_HEADER_MULTI_READ)
#define _FD_TRACING_H

#include <lttng/tracepoint.h>
#include <lttng/tracepoint-event.h>

TRACEPOINT_EVENT(
    fd_tracing,
    pipe_created,
    TP_ARGS(int, read_fd, int, write_fd, int, pid),
    TP_FIELDS(
        ctf_integer(int, read_fd_field, read_fd)
        ctf_integer(int, write_fd_field, write_fd)
        ctf_integer(int, pid_field, pid)
    )
)

TRACEPOINT_EVENT(
    fd_tracing,
    fifo_created,
    TP_ARGS(const char*, path, int, pid, mode_t, mode),
    TP_FIELDS(
        ctf_string(path_field, path)
        ctf_integer(int, pid_field, pid)
        ctf_integer(mode_t, mode_field, mode)
    )
)

TRACEPOINT_EVENT(
    fd_tracing,
    fd_opened,
    TP_ARGS(int, fd, const char*, path, int, flags, int, pid),
    TP_FIELDS(
        ctf_integer(int, fd_field, fd)
        ctf_string(path_field, path)
        ctf_integer(int, flags_field, flags)
        ctf_integer(int, pid_field, pid)
    )
)

TRACEPOINT_EVENT(
    fd_tracing,
    fd_closed,
    TP_ARGS(int, fd, int, pid, const char*, type),
    TP_FIELDS(
        ctf_integer(int, fd_field, fd)
        ctf_integer(int, pid_field, pid)
        ctf_string(type_field, type)
    )
)

TRACEPOINT_EVENT(
    fd_tracing,
    data_transferred,
    TP_ARGS(int, fd, int, pid, const char*, direction, size_t, size),
    TP_FIELDS(
        ctf_integer(int, fd_field, fd)
        ctf_integer(int, pid_field, pid)
        ctf_string(direction_field, direction)
        ctf_integer(size_t, size_field, size)
    )
)

TRACEPOINT_EVENT(
    fd_tracing,
    syscall_error,
    TP_ARGS(int, pid, const char*, syscall_name, int, errno_val, const char*, error_desc),
    TP_FIELDS(
        ctf_integer(int, pid_field, pid)
        ctf_string(syscall_name_field, syscall_name)
        ctf_integer(int, errno_field, errno_val)
        ctf_string(error_desc_field, error_desc)
    )
)

TRACEPOINT_EVENT(
    fd_tracing,
    signal_sent,
    TP_ARGS(int, sender_pid, int, receiver_pid, int, signal_num, const char*, signal_name),
    TP_FIELDS(
        ctf_integer(int, sender_pid_field, sender_pid)
        ctf_integer(int, receiver_pid_field, receiver_pid)
        ctf_integer(int, signal_num_field, signal_num)
        ctf_string(signal_name_field, signal_name)
    )
)

TRACEPOINT_EVENT(
    fd_tracing,
    signal_handled,
    TP_ARGS(int, pid, int, signal_num, const char*, signal_name, int, order),
    TP_FIELDS(
        ctf_integer(int, pid_field, pid)
        ctf_integer(int, signal_num_field, signal_num)
        ctf_string(signal_name_field, signal_name)
        ctf_integer(int, order_field, order)
    )
)

TRACEPOINT_EVENT(
    fd_tracing,
    resource_usage,
    TP_ARGS(int, pid, const char*, operation, unsigned long, cpu_time, unsigned long, memory_used),
    TP_FIELDS(
        ctf_integer(int, pid_field, pid)
        ctf_string(operation_field, operation)
        ctf_integer(unsigned long, cpu_time_field, cpu_time)
        ctf_integer(unsigned long, memory_used_field, memory_used)
    )
)

#endif
