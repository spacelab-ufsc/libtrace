#ifndef libtrace_H_
#define libtrace_H_

#include <stdint.h>
#include <trace/dtc_types.h>
#include <trace/types.h>

/**
 * \brief register
 */
#define ltr_register_dtc(pointer, type, debounce_max_count)                    \
  ltr_register_dtc_raw((uint8_t *)(pointer), sizeof(type), debounce_max_count)

/**
 * \brief Initializes the library with the desired configs.
 *
 * \param[in] config is the configuration struct to initialize.
 *
 * \returns the status/error code.
 */
int ltr_init(ltr_config_t *config);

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
int ltr_register_dtc_raw(uint8_t *data_frame, const uint32_t length,
                         const uint32_t debounce_max_count);

/**
 * \brief Configures the media to write the dtcs to.
 *
 * \param[in] dtc_frame is the dtc id to store.
 *
 * \param[in] status is the sucess status of a dtc event.
 *
 * \returns the status/error code.
 */
int ltr_configure_media(ltr_mem_address_t address, uint32_t size,
                        uint32_t number_of_sectors,
                        ltr_write_handler_fn write_handler,
                        ltr_read_handler_fn read_handler,
                        ltr_erase_handler_fn erase_handler);

/**
 * \brief Registers a dtc event.
 *
 * \param[in] dtc_frame is the dtc id to store.
 *
 * \param[in] status is the sucess status of a dtc event.
 *
 * \returns the status/error code.
 */
int ltr_capture(const ltr_dtc_id_t id, const ltr_dtc_ev_status_e status);

/**
 * \brief prints the internal dtc buffer for debugging
 */
void ltr_print_dtc_buffer(void);

#endif // libtrace_H_
