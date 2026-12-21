#ifndef trace_internal_H_
#define trace_internal_H_

#include "circular_buffer.h"
#include "dtc.h"
#include "media.h"

#include <stdint.h>
#include <trace/trace.h>

/**
 * \brief RAM memory segment representing status data from libtrace operations
 */
typedef struct {
  // TODO: study necessary status data;
} LTr_status_frame_t;

/**
 * \brief RAM memory organization
 */
typedef struct {
  LTr_status_frame_t status;
  LTr_media_t media;
  LTr_dtc_frame_t dtc_data_frames[MAX_DTC_IDS];
  circular_buffer_t dtc_buffers[MAX_DTC_IDS];
} LTr_ram_frame_t;

/* exposing variables declared in libtrace.c to internal implementations*/
extern LTr_ram_frame_t ram_frame;
extern LTr_config_t *lib_config;

#endif // trace_internal_H_
