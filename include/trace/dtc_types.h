#ifndef dtc_types_H_
#define dtc_types_H_

#include <stdint.h>

/**
 * \brief Dtc id pointer type
 */
typedef uint32_t LTr_dtc_id_t;

/**
 * \brief Enum representing the sucess status of a DTC event.
 */
typedef enum {
  LTR_CAPTURE_FAILED = 0,
  LTR_CAPTURE_PASSED,
} LTr_dtc_ev_status_e;

#endif // dtc_types_H_
