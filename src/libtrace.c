#include "circular_buffer.h"
#include "dtc.h"
#include "platform/lock.h"
#include "trace/ltr_config.h"
#include "trace_internal.h"

#include <stdio.h>
#include <string.h>

LTr_ram_frame_t ram_frame;
LTr_config_t *lib_config;

int LTr_init(LTr_config_t *config) {
  for (int i = 0; i < LTR_MAX_DTC_PER_ID; i++) {
    circ_buffer_init(&(ram_frame.dtc_buffers[i]), 1);
  }

  lib_config = config;
  lib_config->number_dtcs = 0;

  return 0;
}

int LTr_configure_media(LTr_mem_address_t address, uint32_t size,
                        uint32_t number_of_sectors,
                        LTr_write_handler_t write_handler,
                        LTr_read_handler_t read_handler,
                        LTr_erase_handler_t erase_handler) {
  if (address == NULL) {
    return -1;
  }

  ram_frame.media.address = address;
  ram_frame.media.size = size;
  ram_frame.media.number_of_sectors = number_of_sectors;
  ram_frame.media.write_handler = write_handler;
  ram_frame.media.read_handler = read_handler;
  ram_frame.media.erase_handler = erase_handler;

  return 0;
}

int LTr_capture(const LTr_dtc_id_t id, const LTr_dtc_ev_status_e status) {
  if (id >= lib_config->number_dtcs) {
    return -1;
  }

  LTr_dtc_frame_t *frame = &(ram_frame.dtc_data_frames[id]);

  /* return error if freeze frame length exceeds the maximum allowed length in
   * bytes*/
  if (frame->length > LTR_FREEZE_FRAME_MAX) {
    return -1;
  }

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

  /*populate dtc header*/
  frame->header.id = id;
  frame->header.timestamp = 0; // TODO: populate this field
  frame->header.seq = 0;       // TODO: populate this field

  /*concatenate header data with data frame and push to buffer*/
  uint8_t *header_data = (uint8_t *)&frame->header;
  uint8_t *data_frame = frame->data_frame;
  uint32_t length = frame->length;

  uint32_t size_to_store = sizeof(LTr_dtc_header_t) + length;

  uint8_t data_to_store[size_to_store];
  memcpy(data_to_store, header_data, sizeof(LTr_dtc_header_t));
  memcpy(data_to_store + sizeof(LTr_dtc_header_t), data_frame, length);

  circ_buffer_push(&(ram_frame.dtc_buffers[id]), data_to_store, size_to_store);

  LTr_unlock();
  return 0;
}

void LTr_print_dtc_buffer(void) {
  puts("-------------------------------");
  puts("dtc buffer output");
  puts("-------------------------------");

  for (uint32_t i = 0; i < LTR_MAX_DTCS; i++) {
    if (ram_frame.dtc_buffers[i].size_of_data == 0)
      continue;

    uint32_t dtcs_to_read = (ram_frame.dtc_buffers[i].length /
                             ram_frame.dtc_buffers[i].size_of_data);

    printf("ID -> %d\nLENGTH -> %u\n", i, ram_frame.dtc_buffers[i].length);

    for (uint32_t j = 0; j < dtcs_to_read; j++) {
      printf("[%u]: ", j);

      for (uint32_t k = 0; k < ram_frame.dtc_buffers[i].size_of_data; k++) {
        printf("%02X ",
               ram_frame.dtc_buffers[i]
                   .buffer[(j * ram_frame.dtc_buffers[i].size_of_data) + k]);
      }

      puts("");
    }

    puts("");
  }

  puts("dtc dump completed with sucess!\n");
}
