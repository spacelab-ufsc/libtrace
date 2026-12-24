***********************
Getting Started (draft)
***********************

A minimal setup with an external FRAM as the :term:`event memory`:

.. code-block:: c

  // .h:
   /*struct representing the diagnostic data for a specific dtc*/
   typedef struct {
      uint8_t my_data_byte[20];
      const char *my_string;
   } my_dtc_frame_t;
  
  //------------------------------------------------------------------------

  // .c:
     
  /*allocate memory in RAM to store the dtc data. When ltr_capture() is called,
    libtrace will collect this data and record it. The user application can dynamically
    alter this data so the correct diagnostic data is recorded when necessary*/
   my_dtc_frame_t dtc_frame =
    {
        .my_data_byte = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
                           0x09},
        .my_string = "MY STRING",
    };

   static ltr_t trace;

   static const ltr_config_t trace_cfg = {

       .ctx          = &fram_dev,
       .mem_size     = 32768,
       .block_size   = 4096,
       .write_unit   = 1,
       .timestamp    = mission_time,
       .dtcs         = dtc_table,
       .dtc_count    = DTC_COUNT,
       .freeze       = freeze_table,
       .freeze_count = FREEZE_COUNT,
       .full_policy  = LTR_OVERWRITE_OLDEST,
   };
    
   if(ltr_configure_media(MEDIA_START_ADDR, 10, 1024, 
                          fram_write,
                          fram_read,
                          NULL /*overwrite in place*/) != ERRNO_SUCCESS){
      /* invalid media configuration */
   };
    
   /*multiple dtcs can be registered. This example only registers one*/
   if(ltr_register_dtc(&dtc_frame, my_dtc_frame_t, 1) != ERRNO_SUCCESS){
      /* failed to register dtc, due to memory constrains or other faults */
   }

   if (ltr_init(&trace, &trace_cfg) != ERRNO_SUCCESS) {
       /* invalid configuration or storage failure */
   }

   /* In a monitor or ISR */
   (void)ltr_capture(&trace, DTC_BATT_UNDERVOLT,
                     vbat < VBAT_MIN ? LTR_FAILED : LTR_PASSED);

   /* In the main loop or a low-priority task */
   if (ltr_process(&trace) == ERRNO_DRIVER_FAILED) {
       /* record kept in the queue; retried on the next call */
   }


libtrace masks interrupts itself on Cortex-M and
RISC-V (see :ref:`platform-lock`).

See :doc:`configuration` for the build-time limits and :doc:`api` for every
field of :c:type:`ltr_config_t`.
