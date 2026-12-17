*********************
Configuration (draft)
*********************

libtrace is configured in two places:

- **At build time**, in ``ltr_config.h``: limits that fix the size of
  :c:type:`ltr_t`, so libtrace needs no ``malloc`` and no libc.
- **At run time**, in :c:type:`ltr_config_t`: everything that may differ
  between instances (memory layout, :ref:`full policy <storage-full-policy>`,
  DTC and freeze frame tables).

Compile-time settings
=====================

Defaults are defined in ``ltr_config.h`` and can be overridden by a user file
passed with ``-DLTR_CONFIG_FILE="my_ltr_config.h"``.

.. list-table::
   :header-rows: 1
   :widths: 30 70

   * - Macro
     - Purpose
   * - ``LTR_MAX_DTCS``
     - Maximum number of entries in a DTC table (sizes the status array in
       :c:type:`ltr_t`)
   * - ``LTR_QUEUE_DEPTH``
     - RAM queue size (records waiting for :c:func:`ltr_process`)
   * - ``LTR_FREEZE_FRAME_MAX``
     - Maximum :term:`freeze frame` size in bytes
   * - ``LTR_TIMESTAMP_T``
     - Type of :c:type:`ltr_timestamp_t`, stored in every record. Defaults
       to ``uint32_t``: seconds wrap after 136 years, milliseconds after
       49 days. Use ``uint64_t`` if that is not enough; every record grows
       by 4 bytes.
