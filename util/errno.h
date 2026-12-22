#ifndef LIBTRACE_ERRNO_H
#define LIBTRACE_ERRNO_H


#define ERRNO_SUCCESS 0x00U

#define ERRNO_DRIVER_NO_PORT 0x11U
#define ERRNO_DRIVER_NO_PARAMETER 0x12U
#define ERRNO_DRIVER_FAILED 0x13U
#define ERRNO_DRIVER_UNINITIALIZED 0x14U
#define ERRNO_DRIVER_NO_HW_IMPL 0x15U

#define ERRNO_DEVICE_FAILED_CONFIG 0x21U
#define ERRNO_DEVICE_FAILED_COM 0x22U

#define ERRNO_MISC_INVALID_ARG 0x81U
#define ERRNO_MISC_FAILED_ALLOC 0x82U
#define ERRNO_MISC_UNSUPPORTED_OP 0x83U
#define ERRNO_MISC_LIMIT_REACHED 0x86U
#define ERRNO_MISC_UNKNOWN 0x84U
#define ERRNO_MISC_TIMEOUT 0x85U

#define ERRNO_STRINGIFY(x) #x
static inline const char *errno_to_string(long error_code)
{
    switch (error_code) {
        case ERRNO_SUCCESS:
            return "ERRNO_SUCCESS";
        case ERRNO_DRIVER_NO_PORT:
            return "ERRNO_DRIVER_NO_PORT";
        case ERRNO_DRIVER_NO_PARAMETER:
            return "ERRNO_DRIVER_NO_PARAMETER";
        case ERRNO_DRIVER_FAILED:
            return "ERRNO_DRIVER_FAILED";
        case ERRNO_DRIVER_UNINITIALIZED:
            return "ERRNO_DRIVER_UNINITIALIZED";
        case ERRNO_DRIVER_NO_HW_IMPL:
            return "ERRNO_DRIVER_NO_HW_IMPL";
        case ERRNO_DEVICE_FAILED_CONFIG:
            return "ERRNO_DEVICE_FAILED_CONFIG";
        case ERRNO_DEVICE_FAILED_COM:
            return "ERRNO_DEVICE_FAILED_COM";
        case ERRNO_MISC_INVALID_ARG:
            return "ERRNO_MISC_INVALID_ARG";
        case ERRNO_MISC_FAILED_ALLOC:
            return "ERRNO_MISC_FAILED_ALLOC";
        case ERRNO_MISC_UNSUPPORTED_OP:
            return "ERRNO_MISC_UNSUPPORTED_OP";
        case ERRNO_MISC_UNKNOWN:
            return "ERRNO_MISC_UNKNOWN";
        case ERRNO_MISC_LIMIT_REACHED:
            return "ERRNO_MISC_LIMIT_REACHED";
        case ERRNO_MISC_TIMEOUT:
            return "ERRNO_MISC_TIMEOUT";
        default:
            return "UNKNOWN_ERROR_CODE";
    }
}
 #endif /* LIBTRACE_ERRNO_H */