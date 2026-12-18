#ifndef libtrace_H_
#define libtrace_H_

#include "dtc_types.h"
#include <stdint.h>

/**
 * \brief register
 */
#define LTr_register_dtc(pointer, type, debounce_max_count)                    \
  LTr_register_dtc_raw((uint8_t *)pointer, sizeof(type), debounce_max_count)

/**
 * \brief Pointer types to reference read/write handlers.
 */
typedef int (*LTr_write_handler_t)(uint8_t *data, int size);
typedef int (*LTr_read_handler_t)(uint8_t *data, int size);
typedef int (*LTr_erase_handler_t)(uint32_t sector);

/**
 * brief Memory address type
 */
typedef uint8_t *LTr_mem_address_t;

/**
 * \brief Library configuration struct.
 */
typedef struct {
  LTr_write_handler_t
      write_handler; /*function pointer for writing the desired media*/
  LTr_read_handler_t
      read_handler; /*function pounter for reading the desired media*/
  LTr_erase_handler_t erase_handler; /*function pointer for erasing section of
                                    the desired media*/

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
 * \brief Registers a dtc. This function is called through a macro for better
 * syntax.
 *
 * \param[in] data_frame is the memory region to read.
 *
 * \param[in] length is the length of bytes to read from frame.
 *
 * \returns the id of the registered dtc if it was sucessfull, and -1 if it
 * failed.
 */
int LTr_register_dtc_raw(uint8_t *data_frame, const uint32_t length,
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
