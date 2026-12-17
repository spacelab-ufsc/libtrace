***********************
Getting Started (draft)
***********************

A minimal setup with an external FRAM as the :term:`event memory`:

.. code-block:: c

   static ltr_t trace;

   static const ltr_config_t trace_cfg = {
       .read         = fram_read,
       .write        = fram_write,
       .erase        = NULL,              /* FRAM: overwrite in place */
       .ctx          = &fram_dev,
       .mem_size     = 32768,
       .block_size   = 4096,
       .write_unit   = 1,
       .lock         = irq_lock,
       .unlock       = irq_unlock,
       .timestamp    = mission_time,
       .dtcs         = dtc_table,
       .dtc_count    = DTC_COUNT,
       .freeze       = freeze_table,
       .freeze_count = FREEZE_COUNT,
       .full_policy  = LTR_OVERWRITE_OLDEST,
   };

   if (ltr_init(&trace, &trace_cfg) < 0) {
       /* invalid configuration or storage failure */
   }

   /* In a monitor or ISR */
   (void)ltr_capture(&trace, DTC_BATT_UNDERVOLT,
                     vbat < VBAT_MIN ? LTR_FAILED : LTR_PASSED);

   /* In the main loop or a low-priority task */
   if (ltr_process(&trace) == LTR_EIO) {
       /* record kept in the queue; retried on the next call */
   }

See :doc:`configuration` for the build-time limits and :doc:`api` for every
field of :c:type:`ltr_config_t`.
