#include "circular_buffer.h"
#include "internal.h"
#include "trace/trace.h"

static circular_buffer_t circ_buffer = {0};
static LTr_config_t *lib_config;

int ltr_init(LTr_config_t *config) {
  circ_buffer_init(&circ_buffer, sizeof(LTr_dtc_frame_t));
  lib_config = config;
  lib_config->number_dtcs = 0;

  return 0;
}

int LTr_register_dtc_impl(uint8_t *data_frame, const uint32_t length) {
  if ((lib_config->number_dtcs + 1) == MAX_DTC_IDS) {
    return -1;
  }

  lib_config->dtc_data_frames[lib_config->number_dtcs].data_frame = data_frame;
  lib_config->dtc_data_frames[lib_config->number_dtcs].length = length;

  return (int)++(lib_config->number_dtcs);
}

int LTr_capture(const LTr_dtc_id_t id, const LTr_dtc_ev_status_e status) {
  LTr_dtc_frame_t *frame = &(lib_config->dtc_data_frames[id]);

  if (id >= lib_config->number_dtcs) {
    return -1;
  }

  /*apply debouncing to dtc event*/
  if (status == LTR_CAPTURE_FAILED &&
      frame->debounce_count < frame->debounce_max_count) {
    frame->debounce_count++;
    return 0;
  }

  frame->debounce_count = 0;

  uint8_t *data = frame->data_frame;
  uint32_t length = frame->length;

  circ_buffer_push(&circ_buffer, data, length);

  return 0;
}
