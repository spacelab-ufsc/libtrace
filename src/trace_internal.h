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
  uint8_t reserved; /* empty structs are not valid C99 */
} ltr_status_frame_t;

/**
 * \brief RAM memory organization
 */
typedef struct {
  ltr_status_frame_t status;
  ltr_media_t media;
  ltr_dtc_frame_t dtc_data_frames[LTR_MAX_DTCS];
  circular_buffer_t dtc_buffers[LTR_MAX_DTCS];
} ltr_ram_frame_t;

/* exposing variables declared in libtrace.c to internal implementations*/
extern ltr_ram_frame_t ram_frame;
extern ltr_config_t *lib_config;

#endif // trace_internal_H_
