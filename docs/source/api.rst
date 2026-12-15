=====================
API Reference (draft)
=====================

.. note::

   Functions and types use the ``ltr_`` prefix; macros and constants use
   ``LTR_``.

See :doc:`overview` for how the pieces fit together and :doc:`glossary` for
the terms used here.

Types
=====

.. c:type:: ltr_t

   Library instance. Allocated by the application (static, global or on the
   stack of a long-lived task) and passed to every function. Its contents are
   private; its size is fixed at build time by the
   :doc:`compile-time settings <configuration>`.

.. c:type:: ltr_config_t

   Configuration passed to :c:func:`ltr_init`. Must remain valid for the
   lifetime of the instance, since libtrace keeps a pointer to it.

   **Storage I/O** (function pointers, each receives ``ctx`` and returns a
   status code):

   - ``read(ctx, off, buf, len)``: read ``len`` bytes at offset ``off`` of the
     :term:`event memory`.
   - ``write(ctx, off, buf, len)``: write ``len`` bytes at offset ``off``.
   - ``erase(ctx, block)``: erase one :term:`block`. **Optional**: may be
     ``NULL``; see :doc:`storage`.
   - ``ctx``: user pointer forwarded to every I/O call (e.g. a driver handle
     or the chip-select of an external FRAM).

   **Memory layout** (see :ref:`storage-blocks`):

   - ``mem_size``: total size of the event memory, in bytes.
   - ``block_size``: size of a block. Must divide ``mem_size``; at least 2
     blocks.
   - ``write_unit``: smallest programmable unit, in bytes.

   **Port hooks:**

   - ``lock()`` / ``unlock()``: critical section. May be ``NULL`` on
     single-threaded systems without interrupts calling libtrace.
   - ``timestamp()``: returns the current time in the application's unit
     (ticks, seconds, mission elapsed time).

   **DTC table:** a const array; each entry holds the :term:`DTC` id, the
   :term:`debounce` type (``LTR_DEBOUNCE_COUNTER`` or ``LTR_DEBOUNCE_TIME``)
   and the threshold.

   **Freeze frame table:** a fixed list of ``{ptr, size}`` pairs, shared by
   every DTC for now. The total size is capped by ``LTR_FREEZE_FRAME_MAX``.

   **Full policy:** ``full_policy``, ``LTR_OVERWRITE_OLDEST`` or
   ``LTR_KEEP_FIRST``; see :ref:`storage-full-policy`.

.. c:type:: ltr_record_t

   One :term:`DTC record` as returned by :c:func:`ltr_dump` and
   :c:func:`ltr_last`: sequence number, DTC id, timestamp, occurrence count
   and freeze frame. See :doc:`packet`.

Functions
=========

.. c:function:: int ltr_init(ltr_t *lt, const ltr_config_t *cfg)

   Configures an instance and recovers its event memory after a reboot.

   - Validates the configuration (layout, table sizes, required pointers).
   - Scans the event memory to restore the head and skip corrupted records;
     see :doc:`storage`.
   - Resets the RAM queue and the :term:`DTC status` of every entry.

.. c:function:: void ltr_capture(ltr_t *lt, uint16_t dtc_id, ltr_result_t result)

   Reports one check result, ``LTR_FAILED`` or ``LTR_PASSED``. Safe to call
   from an interrupt, constant time, and never accesses the event memory.

   - Updates the DTC's :term:`debounce` state.
   - When the DTC first becomes confirmed, copies the :term:`freeze frame`
     (under the lock, so multi-byte variables are not read mid-change) and
     places a DTC record in the RAM queue.
   - **Spam protection:** while the DTC stays confirmed, further failures only
     increase the occurrence counter in RAM. A new record is queued only on the
     next inactive → active transition.
   - When the queue is full, the record is dropped and an overflow counter is
     increased. It never waits.

.. c:function:: int ltr_process(ltr_t *lt)

   Called from a task or the main loop. The only function that writes to the
   event memory.

   - Moves queued records into the event memory, following the block and
     padding rules in :doc:`storage`.
   - When the event memory is full, follows ``full_policy``.
   - When a DTC heals (goes back to passed), writes an update record with the
     final occurrence count.

.. c:function:: int ltr_dump(ltr_t *lt, int (*cb)(void *ctx, const ltr_record_t *rec), void *ctx)

   Reads every stored DTC record, oldest to newest, for sending to ground or
   for review.

   - Calls ``cb`` once per record, reading the event memory one record at a
     time (constant memory use).
   - If the callback returns non-zero, the dump stops (e.g. radio link busy).
   - Covers only what is already stored. Call :c:func:`ltr_process` first to
     include records still in the queue.

.. c:function:: int ltr_last(ltr_t *lt, ltr_record_t *out)

   Copies the most recent stored DTC record. Constant time, because the head
   was restored at init. Returns ``LTR_EMPTY`` when nothing is stored.

.. c:function:: int ltr_clear(ltr_t *lt)

   Clears the event memory (erasing blocks, or invalidating records when
   ``erase`` is ``NULL``) and resets every DTC status. Call it after a dump has
   been received and confirmed on the ground.

.. c:function:: int ltr_dtc_status(const ltr_t *lt, uint16_t dtc_id, ltr_dtc_status_t *out)

   *(Optional.)* Returns a DTC's current active and confirmed flags and its
   occurrence count from RAM, without accessing the event memory.
