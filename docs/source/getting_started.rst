***************
Getting Started (draft)
***************

A minimal setup with an external FRAM as the :term:`event memory`:

.. code-block:: c

   static ltr_t trace;

   static const ltr_config_t trace_cfg = {
       .read        = fram_read,
       .write       = fram_write,
       .erase       = NULL,              /* FRAM: overwrite in place */
       .ctx         = &fram_dev,
       .mem_size    = 32768,
       .block_size  = 4096,
       .write_unit  = 1,
       .lock        = irq_lock,
       .unlock      = irq_unlock,
       .timestamp   = mission_time,
       .dtcs        = dtc_table,
       .freeze      = freeze_table,
       .full_policy = LTR_OVERWRITE_OLDEST,
   };

   ltr_init(&trace, &trace_cfg);

   /* In a monitor or ISR */
   ltr_capture(&trace, DTC_BATT_UNDERVOLT,
               vbat < VBAT_MIN ? LTR_FAILED : LTR_PASSED);

   /* In the main loop or a low-priority task */
   ltr_process(&trace);

See :doc:`configuration` for the build-time limits and :doc:`api` for every
field of :c:type:`ltr_config_t`.
