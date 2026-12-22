#ifndef dtc_types_H_
#define dtc_types_H_

#include <stdint.h>

#define MAX_DTC_IDS (15)
#define MAX_DTC_PER_ID (10)

/**
 * \brief type representing time elapsed in milliseconds;
 */
typedef uint64_t ltr_timestamp_t;

/**
 * \brief Dtc id pointer type
 */
typedef uint32_t ltr_dtc_id_t;

/**
 * \brief Enum representing the sucess status of a DTC event.
 */
typedef enum {
  LTR_CAPTURE_FAILED = 0,
  LTR_CAPTURE_PASSED,
} ltr_dtc_ev_status_e;

#endif // dtc_types_H_
