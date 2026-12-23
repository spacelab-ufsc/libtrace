#include "../util/errno.h"
#include "trace_internal.h"

int ltr_register_dtc_raw(uint8_t *data_frame, const uint32_t length,
                         const uint32_t debounce_max_count) {
  if (lib_config->number_dtcs >= LTR_MAX_DTCS) {
    return ERRNO_MISC_LIMIT_REACHED;
  }

  uint32_t id = lib_config->number_dtcs;

  ram_frame.dtc_data_frames[id].data_frame = data_frame;
  ram_frame.dtc_data_frames[id].length = length;
  ram_frame.dtc_data_frames[id].debounce_max_count = debounce_max_count;
  ram_frame.dtc_data_frames[id].debounce_count = 0;

  ram_frame.dtc_buffers[id].size_of_data =
      (uint32_t)sizeof(ltr_dtc_header_t) + length;

  return (int)lib_config->number_dtcs++;
}
