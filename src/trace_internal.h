#ifndef trace_internal_H_
#define trace_internal_H_

#include "circular_buffer.h"
#include "dtc.h"

#include <stdint.h>
#include <trace/trace.h>

extern circular_buffer_t dtc_buffers[MAX_DTC_IDS];
extern LTr_dtc_frame_t dtc_data_frames[MAX_DTC_IDS];
extern LTr_config_t *lib_config;

#endif // trace_internal_H_
