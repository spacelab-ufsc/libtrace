#ifndef media_H_
#define media_H_

#include <stdint.h>
#include <trace/trace.h>

typedef struct LTr_media_t {
  ltr_mem_address_t address;
  uint32_t size;
  uint32_t number_of_sectors;

  ltr_write_handler_t
      write_handler; /*function pointer for writing the desired media*/
  ltr_read_handler_t
      read_handler; /*function pounter for reading the desired media*/
  ltr_erase_handler_t erase_handler; /*function pointer for erasing section of
                                    the desired media*/
} ltr_media_t;

#endif // media_H_
