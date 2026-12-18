#ifndef dtc_H_
#define dtc_H_

#include <stdint.h>

#define MAX_DTC_IDS (15)
#define MAX_DTC_PER_ID (10)

/**
 * \brief type representing time elapsed in milliseconds;
 */
typedef uint64_t LTr_timestamp_t;

typedef struct {
  uint32_t seq;
  uint32_t id;
  LTr_timestamp_t timestamp;
} LTr_dtc_header_t;

/**
 * \brief Struct representing a frame of data to read from
 *  when analysing a DTC. Each dtc id has its own frame and data
 *  is read from it when a dtc is captured and confirmed
 */
typedef struct {
  LTr_dtc_header_t header;
  uint8_t *data_frame;
  uint32_t length;

  /*tracks the debouncing data. It may not be the best practice to
   * maintain this data here
   */
  uint32_t debounce_max_count;
  uint32_t debounce_count;
} LTr_dtc_frame_t;

#endif // dtc_H_
