#ifndef circular_buffer_H_
#define circular_buffer_H_

#define MAX_BUFFER_SIZE_BYTE (1024)

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 *\brief Structure representing the circular buffer.
 */
typedef struct circular_buffer_t {
  uint8_t buffer[MAX_BUFFER_SIZE_BYTE];
  uint32_t length;
  uint32_t size;
  uint32_t size_of_data;

  uint32_t read_ptr;
  uint32_t write_ptr;
} circular_buffer_t;

/*
 * \brief Initializes a circular buffer.
 *
 * \param[in,out] buffer is the buffer to be initialized.
 *
 * \param[in] size_of_data is the length of the data to be stored in the buffer.
 */
void circ_buffer_init(circular_buffer_t *buffer, uint32_t size_of_data);

/*
 * \brief Pushes an array of bytes into the buffer.
 *
 * \param[in,out] buffer is the buffer to push the values into.
 *
 * \param[in] data is the array of bytes.
 *
 * \param[in] length is the array length.
 *
 * \returns the status/error code.
 */
int circ_buffer_push(circular_buffer_t *buffer, const uint8_t *data,
                     const uint32_t length);

/*
 * \brief Pops an array of bytes from the buffer.
 *
 * \param[in,out] buffer is the buffer to pop the values from.
 *
 * \param[in] data is the array of bytes.
 *
 * \param[in] length is the array length.
 *
 * \returns the status/error code.
 */
int circ_buffer_pop(circular_buffer_t *buffer, uint8_t *data,
                    const uint32_t length);

/*
 * \brief Returns the size of a circular buffer.
 *
 * \param[in,out] buffer to retrieve the size from.
 *
 * \returns the size of the buffer.
 */
size_t circ_buffer_length(circular_buffer_t *buffer);

/*
 * \brief Clears a buffer.
 *
 * \param[in,out] buffer is the buffer to clear.
 */
void circ_buffer_clear(circular_buffer_t *buffer);

/*
 * \brief Checks if a buffer is empty.
 *
 * \param[in] buffer is the buffer to check.
 *
 * \returns true if the buffer is empty
 */
bool circ_buffer_is_empty(circular_buffer_t *buffer);

#endif // circular_buffer_H_
