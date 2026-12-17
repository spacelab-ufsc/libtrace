=====================
API Reference (draft)
=====================

Functions and types use the ``ltr_`` prefix; macros and constants use
``LTR_``. Public types are typedefs ending in ``_t``.

See :doc:`overview` for how the pieces fit together and :doc:`glossary` for
the terms used here. Undecided points are marked **FIXME** and collected in
:doc:`open_questions`.

Errors
======

.. c:type:: ltr_err_t

   ``typedef int16_t ltr_err_t;``

   Return type of every libtrace function that can fail, and of the storage
   callbacks. ``LTR_OK`` (zero) means success; every error is negative, so
   callers can test ``err < 0``.

   The codes are members of an anonymous ``enum``. Under MISRA C:2012 the
   constants of an anonymous enum have an essentially signed type, so
   comparing and switching on an :c:type:`ltr_err_t` needs no casts. A fixed
   width type is used instead of ``int`` (MISRA C:2012 Dir 4.6).

   .. code-block:: c

      typedef int16_t ltr_err_t;

      enum {
          LTR_OK      =  0,
          LTR_EINVAL  = -1,
          LTR_EIO     = -2,
          LTR_ENODATA = -3,
          LTR_EFULL   = -4
      };

.. list-table::
   :header-rows: 1
   :widths: 25 75

   * - Code
     - Meaning
   * - ``LTR_OK``
     - Success.
   * - ``LTR_EINVAL``
     - Invalid argument or configuration: a ``NULL`` pointer, an unknown DTC
       id, or a layout that breaks the rules in :ref:`storage-blocks`.
   * - ``LTR_EIO``
     - A storage callback (``read``, ``write`` or ``erase``) returned an
       error.
   * - ``LTR_ENODATA``
     - Nothing is stored.
   * - ``LTR_EFULL``
     - A record was dropped: the RAM queue was full (:c:func:`ltr_capture`),
       or the event memory was full under ``LTR_KEEP_FIRST``
       (:c:func:`ltr_process`). Dropped records are counted in
       :c:type:`ltr_stats_t`.

Every function returns ``LTR_EINVAL`` when a pointer argument is ``NULL``.
MISRA C:2012 Rule 17.7 requires the return value to be used; where an error
is deliberately ignored (e.g. in an ISR), cast the call to ``(void)``.

Types
=====

Scalars and enumerations
------------------------

.. c:type:: ltr_timestamp_t

   ``typedef LTR_TIMESTAMP_T ltr_timestamp_t;``

   Time value returned by the ``timestamp`` hook and stored in every record.
   Defaults to ``uint32_t``; see :doc:`configuration`.

.. c:type:: ltr_result_t

   Result of one check, passed to :c:func:`ltr_capture`.

   .. code-block:: c

      typedef enum {
          LTR_PASSED = 0,
          LTR_FAILED = 1
      } ltr_result_t;

.. c:type:: ltr_debounce_t

   :term:`Debounce` method of a DTC.

   .. code-block:: c

      typedef enum {
          LTR_DEBOUNCE_COUNTER = 0,  /* confirmed after N failures in a row */
          LTR_DEBOUNCE_TIME    = 1   /* confirmed after failing for T */
      } ltr_debounce_t;

.. c:type:: ltr_full_policy_t

   What :c:func:`ltr_process` does when the event memory is full; see
   :ref:`storage-full-policy`.

   .. code-block:: c

      typedef enum {
          LTR_OVERWRITE_OLDEST = 0,
          LTR_KEEP_FIRST       = 1
      } ltr_full_policy_t;

Tables
------

.. c:type:: ltr_dtc_desc_t

   One entry of the DTC table: the static descriptor of a :term:`DTC`.

   .. code-block:: c

      typedef struct {
          uint16_t       id;
          ltr_debounce_t debounce;
          uint32_t       threshold;
      } ltr_dtc_desc_t;

   ``threshold`` is a failure count for ``LTR_DEBOUNCE_COUNTER``, or a
   duration in :c:type:`ltr_timestamp_t` units for ``LTR_DEBOUNCE_TIME``.

   .. todo::

      **FIXME (threshold):** one ``uint32_t`` whose meaning depends on
      ``debounce`` (smallest entry), or separate fields
      (``uint16_t count_threshold; ltr_timestamp_t time_threshold;``),
      which explain themselves but waste one field per entry. With a
      configurable :c:type:`ltr_timestamp_t`, a 64-bit timestamp would not
      fit in a ``uint32_t`` threshold.

.. c:type:: ltr_freeze_entry_t

   One variable copied into the :term:`freeze frame`.

   .. code-block:: c

      typedef struct {
          const void *ptr;   /* variable to copy */
          uint16_t    size;  /* in bytes */
      } ltr_freeze_entry_t;

   The table is shared by every DTC for now. The sum of all ``size`` fields
   must not exceed ``LTR_FREEZE_FRAME_MAX``.

Storage callbacks
-----------------

libtrace never accesses memory itself. The application gives it three
functions in :c:type:`ltr_config_t`, and libtrace calls them with offsets
relative to the start of the :term:`event memory` region. The callback adds
the region's base address (for example, offset ``0`` may be FRAM address
``0x1000``). The application never computes or tracks offsets: libtrace
decides where every record goes.

Each callback receives the ``ctx`` pointer from the configuration and returns
``LTR_OK`` on success or any negative value on failure, which libtrace reports
as ``LTR_EIO``.

.. code-block:: c

   typedef ltr_err_t (*ltr_read_fn)(void *ctx, uint32_t off,
                                    void *buf, size_t len);
   typedef ltr_err_t (*ltr_write_fn)(void *ctx, uint32_t off,
                                     const void *buf, size_t len);
   typedef ltr_err_t (*ltr_erase_fn)(void *ctx, uint32_t block);

.. c:type:: ltr_read_fn

   Read ``len`` bytes at offset ``off`` of the event memory into ``buf``.

.. c:type:: ltr_write_fn

   Write ``len`` bytes from ``buf`` at offset ``off``. ``off`` and ``len``
   are multiples of ``write_unit``.

.. c:type:: ltr_erase_fn

   Erase block number ``block`` (bytes ``block * block_size`` up to the next
   block). Optional; see :doc:`storage`.

.. todo::

   **FIXME (offset and length types):** ``uint32_t off`` addresses up to
   4 GiB on every target. On a 16-bit MSP430, ``size_t`` is 16 bits, so a
   ``size_t`` offset could not address past 64 KiB. ``len`` is at most one
   record, so ``size_t`` (or ``uint16_t``) is enough. Options:

   - ``uint32_t off, size_t len`` (current draft): ``len`` matches
     ``memcpy``/``sizeof``.
   - ``uint32_t off, uint16_t len``: the same as OBDH 2.0's
     ``media_read``/``media_write``, so its callbacks become one-line
     wrappers.
   - ``uint32_t`` for both: one width everywhere, but casts at call sites.

   Offsets are always computed by libtrace from the head it restores at
   :c:func:`ltr_init`, never by the modules or threads that report faults.
   Those only pass a DTC id to :c:func:`ltr_capture`.

Configuration and state
-----------------------

.. c:type:: ltr_config_t

   Configuration passed to :c:func:`ltr_init`. Must remain valid for the
   lifetime of the instance, since libtrace keeps a pointer to it; usually a
   ``static const`` object.

   .. code-block:: c

      typedef struct {
          /* Storage I/O */
          ltr_read_fn  read;
          ltr_write_fn write;
          ltr_erase_fn erase;          /* optional, may be NULL */
          void        *ctx;            /* passed to every callback and hook */

          /* Memory layout */
          uint32_t mem_size;
          uint32_t block_size;
          uint16_t write_unit;

          /* Port hooks */
          void            (*lock)(void *ctx);     /* optional */
          void            (*unlock)(void *ctx);   /* optional */
          ltr_timestamp_t (*timestamp)(void *ctx);

          /* Tables */
          const ltr_dtc_desc_t     *dtcs;
          uint16_t                  dtc_count;
          const ltr_freeze_entry_t *freeze;
          uint16_t                  freeze_count;

          ltr_full_policy_t full_policy;
      } ltr_config_t;

   **Storage I/O:** see `Storage callbacks`_. ``ctx`` is a user pointer
   forwarded to every callback and hook, for example a structure holding a
   driver handle and a mutex.

   **Memory layout** (see :ref:`storage-blocks`): ``mem_size`` is the total
   size of the event memory in bytes; ``block_size`` must divide it, with at
   least 2 blocks; ``write_unit`` is the smallest programmable unit.

   **Port hooks:** ``lock`` and ``unlock`` enter and leave a critical section
   that protects the debounce state and the RAM queue. They are called from
   :c:func:`ltr_capture`, so they must work in interrupt context (e.g. by
   masking interrupts). Both may be ``NULL`` on single-threaded systems
   without interrupts calling libtrace, but not just one of them.
   ``timestamp`` returns the current time in the application's unit (ticks,
   seconds, mission elapsed time).

   **Tables:** ``dtcs`` holds ``dtc_count`` entries (at most
   ``LTR_MAX_DTCS``); ``freeze`` holds ``freeze_count`` entries.

.. c:type:: ltr_record_t

   One :term:`DTC record`, as passed to the :c:func:`ltr_dump` callback and
   filled by :c:func:`ltr_last`. See :doc:`packet` for the stored format.

   .. code-block:: c

      typedef struct {
          uint32_t        seq;
          uint16_t        dtc_id;
          ltr_timestamp_t timestamp;
          uint16_t        occurrences;
          /* freeze frame: see FIXME below */
      } ltr_record_t;

   .. todo::

      **FIXME (freeze frame in ltr_record_t):**

      - Inline ``uint8_t freeze[LTR_FREEZE_FRAME_MAX]``: a self-contained
        copy the application can keep or queue for the radio, at the cost
        of ``LTR_FREEZE_FRAME_MAX`` bytes of stack per record.
      - ``const uint8_t *freeze; uint16_t freeze_len;`` pointing into an
        internal buffer, valid only during the callback: smallest stack use,
        but the application must copy it out, and :c:func:`ltr_last` then
        needs a caller-supplied buffer.

.. c:type:: ltr_dtc_status_t

   Current :term:`DTC status`, kept in RAM.

   .. code-block:: c

      typedef struct {
          bool     active;       /* failing right now */
          bool     confirmed;    /* passed the debounce */
          uint16_t occurrences;
      } ltr_dtc_status_t;

.. c:type:: ltr_stats_t

   Housekeeping counters of an instance, kept in RAM since the last
   :c:func:`ltr_init`.

   .. code-block:: c

      typedef struct {
          uint16_t dropped;    /* records lost: queue or memory full */
          uint16_t io_errors;  /* storage callbacks that failed */
      } ltr_stats_t;

.. c:type:: ltr_t

   Library instance. Allocated by the application (static, global or on the
   stack of a long-lived task) and passed to every function. Its contents are
   private; its size is fixed at build time by the
   :doc:`compile-time settings <configuration>`.

Functions
=========

.. c:function:: ltr_err_t ltr_init(ltr_t *lt, const ltr_config_t *cfg)

   Configures an instance and recovers its event memory after a reboot.

   - Validates the configuration (layout, table sizes, required pointers).
   - Scans the event memory to restore the head and skip corrupted records;
     see :doc:`storage`.
   - When the event memory holds no valid libtrace records (first boot,
     blank or foreign data), formats it and starts empty; see
     :ref:`storage-first-boot`.
   - Resets the RAM queue, the :term:`DTC status` of every entry and the
     :c:type:`ltr_stats_t` counters.

   :returns:
      - ``LTR_OK``: ready, including after formatting.
      - ``LTR_EINVAL``: invalid configuration, such as ``block_size`` not
        dividing ``mem_size``, fewer than 2 blocks, ``dtc_count`` above
        ``LTR_MAX_DTCS``, a freeze frame above ``LTR_FREEZE_FRAME_MAX``, a
        missing ``read``, ``write`` or ``timestamp``, or only one of
        ``lock``/``unlock`` set.
      - ``LTR_EIO``: a storage callback failed during the scan.

.. c:function:: ltr_err_t ltr_capture(ltr_t *lt, uint16_t dtc_id, ltr_result_t result)

   Reports one check result. Safe to call from an interrupt, constant time,
   and never accesses the event memory.

   - Updates the DTC's :term:`debounce` state.
   - When the DTC first becomes confirmed, copies the :term:`freeze frame`
     (under the lock, so multi-byte variables are not read mid-change) and
     places a DTC record in the RAM queue.
   - **Spam protection:** while the DTC stays confirmed, further failures only
     increase the occurrence counter in RAM. A new record is queued only on the
     next inactive → active transition.
   - When the queue is full, the record is dropped and counted in
     :c:type:`ltr_stats_t`. It never waits.

   :returns:
      - ``LTR_OK``: the result was recorded (whether or not a record was
        queued).
      - ``LTR_EINVAL``: ``dtc_id`` is not in the DTC table, or ``result`` is
        not an :c:type:`ltr_result_t` value.
      - ``LTR_EFULL``: a record had to be queued but the queue was full; it
        was dropped.

   In an ISR, where nothing can be done about an error, ignore it
   explicitly::

      (void)ltr_capture(&trace, DTC_BATT_UNDERVOLT, LTR_FAILED);

.. c:function:: ltr_err_t ltr_process(ltr_t *lt)

   Called from a task or the main loop. The only function that writes to the
   event memory.

   - Moves queued records into the event memory, following the block and
     padding rules in :doc:`storage`.
   - When the event memory is full, follows ``full_policy``.
   - When a DTC heals (goes back to passed), writes an update record with the
     final occurrence count.
   - When records were dropped since the last call, writes a record saying
     how many; see :ref:`storage-housekeeping`.

   :returns:
      - ``LTR_OK``: the queue is empty.
      - ``LTR_EIO``: a write or erase failed. The record being written stays
        at the head of the queue and is retried on the next call.
      - ``LTR_EFULL``: the event memory is full under ``LTR_KEEP_FIRST``;
        queued records were dropped.

.. c:function:: ltr_err_t ltr_dump(ltr_t *lt, int (*cb)(void *ctx, const ltr_record_t *rec), void *ctx)

   Reads every stored DTC record, oldest to newest, for sending to ground or
   for review.

   - Calls ``cb`` once per record, reading the event memory one record at a
     time (constant memory use).
   - If the callback returns non-zero, the dump stops (e.g. radio link busy).
   - Covers only what is already stored. Call :c:func:`ltr_process` first to
     include records still in the queue.

   :returns:
      - ``LTR_OK``: every record was passed to ``cb``, or none is stored.
      - ``LTR_EIO``: a read failed.

   .. todo::

      **FIXME (early stop):** what ``ltr_dump`` returns when ``cb`` stops it:

      - a dedicated ``LTR_ESTOPPED``, so the caller can tell a complete dump
        from a partial one;
      - the callback's own value, passed through, so the application keeps
        its reason codes (but they mix with :c:type:`ltr_err_t`);
      - ``LTR_OK``, leaving the application to track it in the callback.

      The type of ``cb``'s return value (``int`` or :c:type:`ltr_err_t`)
      follows from this choice.

.. c:function:: ltr_err_t ltr_last(ltr_t *lt, ltr_record_t *out)

   Copies the most recent stored DTC record. Constant time, because the head
   was restored at init.

   :returns:
      - ``LTR_OK``: ``*out`` holds the record.
      - ``LTR_ENODATA``: nothing is stored; ``*out`` is unchanged.
      - ``LTR_EIO``: the read failed.

.. c:function:: ltr_err_t ltr_clear(ltr_t *lt)

   Clears the event memory (erasing blocks, or invalidating records when
   ``erase`` is ``NULL``) and resets every DTC status. Call it after a dump has
   been received and confirmed on the ground.

   :returns:
      - ``LTR_OK``: the event memory is empty.
      - ``LTR_EIO``: an erase or write failed; some records may remain.

.. c:function:: ltr_err_t ltr_dtc_status(const ltr_t *lt, uint16_t dtc_id, ltr_dtc_status_t *out)

   *(Optional.)* Returns a DTC's current status from RAM, without accessing
   the event memory.

   :returns:
      - ``LTR_OK``: ``*out`` holds the status.
      - ``LTR_EINVAL``: ``dtc_id`` is not in the DTC table.

.. c:function:: ltr_err_t ltr_stats(const ltr_t *lt, ltr_stats_t *out)

   Copies the housekeeping counters of the instance. Does not access the
   event memory.

   :returns:
      - ``LTR_OK``: ``*out`` holds the counters.
