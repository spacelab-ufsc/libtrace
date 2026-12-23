#include <assert.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

#include "../include/trace/trace.h"
#include <cmocka.h>

typedef struct {
  uint8_t test_data_byte[20];
  const char *test_string;
} test_dtc_frame_t;

static int _write_handler(uint8_t *data, uint8_t size) { return 0; }

static int _read_handler(uint8_t *data, uint8_t size) { return 0; }

static int _erase_handler(uint32_t sector) { return 0; }

ltr_config_t config = {0};

test_dtc_frame_t dtc_frames[2] = {
    {
        .test_data_byte = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
                           0x09},
        .test_string = "STRING TO TEST 1",
    },
    {
        .test_data_byte = {0x09, 0x08, 0x07, 0x06, 0x05, 0x04, 0x03, 0x02,
                           0x01},
        .test_string = "STRING TO TEST 2",
    },
};

static int lib_setup(void **state) {
  uint8_t test_variable = 0x01;

  if (ltr_init(&config) != 0) {
    return -1;
  }

  if (ltr_configure_media(&test_variable, 1024, 10, _write_handler,
                          _read_handler, _erase_handler) != 0) {
    return -1;
  }

  return 0;
}

static void store_dtcs_test(void **state) {
  (void)state;

  int id1 = ltr_register_dtc(&dtc_frames[0], test_dtc_frame_t, 1);
  int id2 = ltr_register_dtc(&dtc_frames[1], test_dtc_frame_t, 0);

  (void)ltr_capture(id1, LTR_CAPTURE_FAILED);
  (void)ltr_capture(id1, LTR_CAPTURE_PASSED);
  (void)ltr_capture(id1, LTR_CAPTURE_FAILED);
  (void)ltr_capture(id1, LTR_CAPTURE_FAILED);
  (void)ltr_capture(id2, LTR_CAPTURE_FAILED);
  ltr_print_dtc_buffer();
}

int main(void) {
  const struct CMUnitTest tests[] = {
      cmocka_unit_test(store_dtcs_test),
  };

  return cmocka_run_group_tests(tests, lib_setup, NULL);
}
