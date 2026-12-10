#ifndef libtrace_H_
#define libtrace_H_

#include <stdint.h>

#define MAX_DTC_IDS (15)
#define MAX_DTC_PER_ID (10)

/**
 * \brief Pointer types to reference read/write handlers.
 */
typedef int (*write_handler_t)(uint8_t *data, int size);
typedef int (*read_handler_t)(uint8_t *data, int size);
typedef int (*erase_handler_t)(void);

/**
 * \brief Dtc id pointer type
 */
typedef uint32_t LTr_dtc_id_t;

/**
 * \brief register
 */
#define LTr_register_dtc(pointer, type, debounce_max_count)                    \
  LTr_register_dtc_impl((uint8_t *)pointer, sizeof(type), debounce_max_count)

/**
 * \brief Enum representing the sucess status of a DTC event.
 */
typedef enum {
  LTR_CAPTURE_FAILED = 0,
  LTR_CAPTURE_PASSED,
} LTr_dtc_ev_status_e;

/**
 * \brief Struct representing a frame of data to read from
 *  when analysing a DTC. Each dtc id has its own frame and data
 *  is read from it when a dtc is captured and confirmed
 */
typedef struct {
  uint8_t *data_frame;
  uint32_t length;

  /*tracks the debouncing data. It may not be the best practice to
   * maintain this data here
   */
  uint32_t debounce_max_count;
  uint32_t debounce_count;
} LTr_dtc_frame_t;

/**
 * \brief Library configuration struct.
 */
typedef struct {
  write_handler_t
      write_handler; /*function pointer for writing the desired media*/
  read_handler_t
      read_handler; /*function pounter for reading the desired media*/
  erase_handler_t erase_handler; /*function pointer for erasing section of the
                                    desired media*/

  LTr_dtc_frame_t dtc_data_frames[MAX_DTC_IDS];
  uint32_t number_dtcs;
} LTr_config_t;

/**
 * \brief Initializes the library with the desired configs.
 *
 * \param[in] config is the configuration struct to initialize.
 *
 * \returns the status/error code.
 */
int LTr_init(LTr_config_t *config);

/**
 * \brief Registers a dtc.
 *
 * \param[in] data_frame is the memory region to read.
 *
 * \param[in] length is the length of bytes to read from frame.
 *
 * \returns the id of the registered dtc if it was sucessfull, and -1 if it
 * failed.
 */
int LTr_register_dtc_impl(uint8_t *data_frame, const uint32_t length,
                          const uint32_t debounce_max_count);

/**
 * \brief Registers a dtc event.
 *
 * \param[in] dtc_frame is the dtc id to store.
 *
 * \param[in] status is the sucess status of a dtc event.
 *
 * \returns the status/error code.
 */
int LTr_capture(const LTr_dtc_id_t id, const LTr_dtc_ev_status_e status);

/**
 * \brief prints the internal dtc buffer for debugging
 */
void LTr_print_dtc_buffer(void);

#endif // libtrace_H_
