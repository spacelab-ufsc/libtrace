#ifndef LIBTRACE_TYPES_H
#define LIBTRACE_TYPES_H

#include <stdint.h>

/**
 * \brief Pointer types to reference read/write handlers.
 */
typedef int (*ltr_write_handler_t)(uint8_t *data, uint8_t size);
typedef int (*ltr_read_handler_t)(uint8_t *data, uint8_t size);
typedef int (*ltr_erase_handler_t)(uint32_t sector);

/**
 * \brief Memory address type
 */
typedef uint8_t *ltr_mem_address_t;

/**
 * \brief Library configuration struct.
 */
typedef struct {
  ltr_write_handler_t
      write_handler; /*function pointer for writing the desired media*/
  ltr_read_handler_t
      read_handler; /*function pointer for reading the desired media*/
  ltr_erase_handler_t erase_handler; /*function pointer for erasing section of
                                    the desired media*/

  uint32_t number_dtcs;
} ltr_config_t;

/**
 * This selects how libtrace behaves:
 *
 * @example ltr_policy_t pol = LTR_WPOL_OVERWRITE_OLDEST
 *                | LTR_RPOL_PEEK
 *                | LTR_PPOL_DEFERRED
 *                | LTR_SPOL_FLASH;
 */
typedef uint8_t ltr_policy_t;

enum {
    LTR_WPOL_MASK = 3 << 0,   /* 00 00 00 11 */
    LTR_RPOL_MASK = 3 << 2,   /* 00 00 11 00 */
    LTR_PPOL_MASK = 3 << 4,   /* 00 11 00 00 */
    LTR_SPOL_MASK = 3 << 6,   /* 11 00 00 00 */

    /* Writing: 3 is reserved */
    LTR_WPOL_OVERWRITE_OLDEST = 0 << 0,
    LTR_WPOL_USE_RAM          = 1 << 0,
    LTR_WPOL_BLOCK            = 2 << 0,

    /* Reading */
    LTR_RPOL_CONSUME          = 0 << 2,
    LTR_RPOL_PEEK             = 1 << 2,

    /* Processing */
    LTR_PPOL_IMMEDIATE        = 0 << 4,
    LTR_PPOL_DEFERRED         = 1 << 4,

    /* Storage */
    LTR_SPOL_RAM              = 0 << 6,
    LTR_SPOL_FLASH            = 1 << 6
};

/**
 * Main context, contains all data set by the user,
 * as well as some minor statistics?
 */
typedef struct {
    ltr_config_t conf;
    ltr_policy_t policy;
} ltr_ctx_t;

#endif // LIBTRACE_TYPES_H
