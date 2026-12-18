#include "circular_buffer.h"
#include "internal.h"
#include "media.h"
#include "platform/lock.h"
#include "stdio.h"
#include "trace/trace.h"

static circular_buffer_t dtc_buffers[MAX_DTC_IDS] = {0};
static LTr_media_t media;
static LTr_config_t *lib_config;

int LTr_init(LTr_config_t *config) {
  for (int i = 0; i < MAX_DTC_PER_ID; i++) {
    circ_buffer_init(&(dtc_buffers[i]), 1);
  }

  lib_config = config;
  lib_config->number_dtcs = 0;

  return 0;
}

int LTr_register_dtc_impl(uint8_t *data_frame, const uint32_t length,
                          const uint32_t debounce_max_count) {
  if (lib_config->number_dtcs >= MAX_DTC_IDS) {
    return -1;
  }

  uint8_t id = lib_config->number_dtcs;

  lib_config->dtc_data_frames[id].data_frame = data_frame;
  lib_config->dtc_data_frames[id].length = length;
  lib_config->dtc_data_frames[id].debounce_max_count = debounce_max_count;
  lib_config->dtc_data_frames[id].debounce_count = 0;

  dtc_buffers[id].size_of_data = length;

  return lib_config->number_dtcs++;
}

int LTr_configure_media(LTr_mem_address_t address, uint32_t size,
                        uint32_t number_of_sectors,
                        LTr_write_handler_t write_handler,
                        LTr_read_handler_t read_handler,
                        LTr_erase_handler_t erase_handler) {
  if (address == NULL) {
    return -1;
  }

  media.address = address;
  media.size = size;
  media.write_handler = write_handler;
  media.read_handler = read_handler;
  media.erase_handler = erase_handler;

  return 0;
}

int LTr_capture(const LTr_dtc_id_t id, const LTr_dtc_ev_status_e status) {
  if (id >= lib_config->number_dtcs) {
    return -1;
  }

  LTr_dtc_frame_t *frame = &(lib_config->dtc_data_frames[id]);

  /*apply debouncing to dtc event*/
  if (status == LTR_CAPTURE_PASSED) {
    frame->debounce_count = 0;
    return 0;
  }

  if (status == LTR_CAPTURE_FAILED &&
      frame->debounce_count < frame->debounce_max_count) {
    frame->debounce_count++;
    return 0;
  }

  /*disables all interrupts so the data frame isnt written to during a read*/
  LTr_lock();

  frame->debounce_count = 0;

  uint8_t *data = frame->data_frame;
  uint32_t length = frame->length;

  circ_buffer_push(&(dtc_buffers[id]), data, length);

  LTr_unlock();
  return 0;
}

void LTr_print_dtc_buffer(void) {
  puts("-------------------------------");
  puts("dtc buffer output");
  puts("-------------------------------");

  for (uint32_t i = 0; i < MAX_DTC_IDS; i++) {
    if (dtc_buffers[i].size_of_data == 0)
      continue;

    uint32_t dtcs_to_read =
        (dtc_buffers[i].length / dtc_buffers[i].size_of_data);

    printf("ID -> %d\nLENGTH -> %u\n", i, dtc_buffers[i].length);

    for (uint32_t j = 0; j < dtcs_to_read; j++) {
      printf("[%u]: ", j);

      for (uint32_t k = 0; k < dtc_buffers[i].size_of_data; k++) {
        printf("%02X ",
               dtc_buffers[i].buffer[(j * dtc_buffers[i].size_of_data) + k]);
      }

      puts("");
    }

    puts("");
  }

  puts("dtc dump completed with sucess!\n");
}
