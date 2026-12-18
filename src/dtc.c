#include "trace_internal.h"

int LTr_register_dtc_raw(uint8_t *data_frame, const uint32_t length,
                         const uint32_t debounce_max_count) {
  if (lib_config->number_dtcs >= MAX_DTC_IDS) {
    return -1;
  }

  uint8_t id = lib_config->number_dtcs;

  dtc_data_frames[id].data_frame = data_frame;
  dtc_data_frames[id].length = length;
  dtc_data_frames[id].debounce_max_count = debounce_max_count;
  dtc_data_frames[id].debounce_count = 0;

  dtc_buffers[id].size_of_data = length;

  return lib_config->number_dtcs++;
}
